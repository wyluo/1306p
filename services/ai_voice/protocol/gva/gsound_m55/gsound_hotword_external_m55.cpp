/***************************************************************************
 *
 * Copyright 2020-2030 BES.
 * All rights reserved. All unpublished rights reserved.
 *
 * No part of this work may be used or reproduced in any form or by any
 * means, or stored in a database or retrieval system, without prior written
 * permission of BES.
 *
 * Use of this work is governed by a license granted by BES.
 * This work contains confidential and proprietary information of
 * BES. which is protected by copyright, trade secret,
 * trademark and other intellectual property rights.
 *
 ****************************************************************************/
#include <string.h>
#include "cmsis.h"
#include "cmsis_os.h"
#include "hal_trace.h"
#include "hal_timer.h"
#include "hal_sysfreq.h"
#include "app_dsp_m55_ai.h"
#include "gsound_hotword_external_m55.h"
#include "gsound_custom_hotword_common.h"
#include "gsound_custom_hotword_external.h"
#include "gsound_custom_audio.h"
#include "voice_sbc.h"
#include "hotword_dsp_multi_bank_api.h"
#include "cqueue.h"
#include "app_utils.h"
#ifdef BISTO_DUMP_AUDIO
#include "audio_dump.h"
#endif

const uint8_t EMBEDED_MODEL_FILE [HOTWORD_MODEL_MAX_SIZE] = {
#include "res/gs_hw/en_all.txt" //!< must correspond to specific model ID, @see EN_HOTWORD_MODEL_ID
};
#define M55_DEFAULT_MODEL_ID     "200Q"
#define M55_MODEL_START_ADDR     (EMBEDED_MODEL_FILE)
#define DEFAULT_MODEL_NUM        (2)

M55_GSOUND_HW_CONTEXT_T m55_gsound_hw_context;
M55_GSOUND_AUDIO_CONTEXT_T m55_gsound_audio_context;

static uint32_t m55_model_file_sync_len = 0;
static uint8_t *m55_share_mem_buf = NULL;
static uint8_t loadModelId[GSOUND_HOTWORD_MODEL_ID_BYTES] = {0};
static uint8_t m55PcmDataCacheBuf[M55_PCM_DATA_CACHE_BUFFER_SIZE] = {0,};
//static uint8_t sbcDataCacheBuf[HOTWORD_SBC_DATA_CACHE_BUF_MAX_LEN] = {0,};

static uint8_t __attribute__((aligned(4))) hwModelData[GSOUND_MAX_HOTWORD_MODEL_DATA_BUFFER_SIZE] = {0,};
static uint8_t __attribute__((aligned(4))) hwModelText[GSOUND_MAX_HOTWORD_MODEL_TEXT_BUFFER_SIZE] = {0,};

osMutexDef(hotwordDataCacheMutex);

typedef struct
{
    char modelId[GSOUND_HOTWORD_MODEL_ID_BYTES];
    int bankCnt;
    uint8_t dataIdx;
    uint32_t dataSize;
    uint8_t textIdx;
    uint32_t textSize;
    GSoundHotwordMmapType bankType;
    void *bankAddr[MEMORY_BANK_CNT];
#ifdef GSOUND_HOTWORD_EXTERNAL_M55
    uint32_t hotwordVersion;
#endif
} MODEL_INFO_T;

/// used to mark the output SBC frame length
uint32_t outputSbcFrameLen = 0;

/// used to mark if someone is handling @see outputSbcFrameLen
bool outputSbcFrameLenHandling = false;

double frameCntPerMs = 0.0;

static uint32_t _read_uint32_big_endian_and_increment(const uint8_t **read_ptr)
{
    uint8_t i = 0;
    uint32_t ret = 0;
    for (i = 0; i < 4; i++)
    {
        ret |= **read_ptr << (8 * (3 - i));
        (*read_ptr)++;
    }
    return ret;
}

static void _read_model_file(void *modelAddr, MODEL_INFO_T *info)
{
    ASSERT(modelAddr, "invalid model address");
    ASSERT(info, "invalid info pointer");

    uint32_t readValue;
    GSoundHotwordMmapType mType;
    const uint8_t *pRead = (const uint8_t *)modelAddr;

    // model file header version check
    readValue = _read_uint32_big_endian_and_increment(&pRead);
    GLOG_D("model header version:%d", readValue);
    ASSERT(MODEL_HEADER_VERSION == readValue,
           "model file header version parse error");

    // model file library version check
    readValue = _read_uint32_big_endian_and_increment(&pRead);
    GLOG_D("hotword version:%d", readValue);

    ASSERT(((uint32_t)GoogleHotwordVersion()) == readValue,
           "model file library version parse error");

    // length of architecture string length
    readValue = _read_uint32_big_endian_and_increment(&pRead);
    GLOG_D("arch len%d", readValue);
    GLOG_D("arch string:");
    DUMP8("0x%02x ", pRead, readValue);
    ASSERT((readValue == strlen(PLATEFORM_ARCHITECTURE) &&
            memcmp(pRead, PLATEFORM_ARCHITECTURE, readValue) == 0),
           "arch info parse error");
    pRead += ARCHITECTURE_LENGTH;

    // memory bank num check
    info->bankCnt = (uint8_t)_read_uint32_big_endian_and_increment(&pRead);
    ASSERT(MEMORY_BANK_CNT >= info->bankCnt,
           "model file bank cnt parse error");
    GLOG_D("bankCnt:%x", info->bankCnt);

    for (uint8_t i = 0; i < info->bankCnt; i++)
    {
        // memory bank type
        mType = (GSoundHotwordMmapType)_read_uint32_big_endian_and_increment(&pRead);
        GLOG_D("mtype %d", mType);

        // memory bank offset
        readValue = _read_uint32_big_endian_and_increment(&pRead);
        info->bankAddr[i] = (void *)(((uint8_t *)modelAddr) + readValue);
        GLOG_D("memBank address: %p", info->bankAddr[i]);

        // memory bank length
        readValue = _read_uint32_big_endian_and_increment(&pRead);

        switch (mType)
        {
        case GSOUND_HOTWORD_MMAP_TEXT:
            // For TEXT section don't copy to RAM
            info->textIdx = i;
            info->textSize = readValue;
            ASSERT(GSOUND_MAX_HOTWORD_MODEL_TEXT_BUFFER_SIZE >= info->textSize,
                   "model file text bank length error");
            break;
        case GSOUND_HOTWORD_MMAP_DATA:
            info->dataIdx = i;
            info->dataSize = readValue;
            ASSERT(GSOUND_MAX_HOTWORD_MODEL_DATA_BUFFER_SIZE >= info->dataSize,
                   "model file data bank length error");
            break;
        case GSOUND_HOTWORD_MMAP_BSS:
            // Not supported yet. Need to allocate scratch space
            ASSERT(0, "BSS not implemented");
            break;
        default:
            ASSERT(0, "Bad hw mmap");
        }
    }
}

void m55_gsound_hotword_external_store_interface(const GSoundHotwordInterface *handlers)
{
    //m55_gsound_hw_context.hotwordInterface = handlers;
}

void m55_gsound_hotword_external_detect_kws_process(uint8_t * rawDataBuf,uint32_t rawDataLen)
{
    static uint32_t hotwordIdleCycle = 0;
    //// detecet hotword
    // local detection
    if (HW_DETECT_STATUS_ONGOING == m55_gsound_hw_context.hotwordDetectStatus)
    {
        if (m55_gsound_hw_context.mHandle)
        {
            // hotword local detected
            // NOTE: should use raw PCM data according to BISTO team
#ifdef BISTO_DUMP_AUDIO
            audio_dump_add_channel_data(0, (void *)rawDataBuf, rawDataLen / VOICE_SBC_SIZE_PER_SAMPLE);
            audio_dump_run();
#endif
            if (GoogleHotwordDspMultiBankProcess((const void *)rawDataBuf,
                                                 rawDataLen / VOICE_SBC_SIZE_PER_SAMPLE,
                                                 &m55_gsound_hw_context.preambleMs,
                                                 m55_gsound_hw_context.mHandle))
            {
                GLOG_I("external hotword detected, preableMs:%d", m55_gsound_hw_context.preambleMs);

                // update the hotword detect status
                m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_START_UPSTREAM;
                hotwordIdleCycle = 0;
                app_dsp_m55_ai_send_msg(DSP_M55_AI_USER_GSOUND,
                                        DSP_M55_AI_GSOUND_CMD_HW_DETECTED,
                                        &m55_gsound_hw_context.preambleMs,
                                        sizeof(m55_gsound_hw_context.preambleMs));
            }
            else
            {
                hotwordIdleCycle++;
            }
        }
        else
        {
            GLOG_W("glib memory handle is null");
        }
    }
}

void m55_gsound_hotword_external_notify_glib_data_avaliable(uint8_t *encodedDataBuf,
                                                 uint32_t encodedDataLen)
{
    if (HW_DETECT_STATUS_UPSTREAMING == m55_gsound_hw_context.hotwordDetectStatus)
    {
        if (m55_gsound_hw_context.isEmptyLastTime)
        {
            // update the cache buffer status
            m55_gsound_hw_context.isEmptyLastTime = false;

            m55_gsound_hw_context.newAvailableDataLen = encodedDataLen;
            uint32_t encoded_len = encodedDataLen;
            app_dsp_m55_ai_send_msg(DSP_M55_AI_USER_GSOUND, DSP_M55_AI_GSOUND_CMD_HW_NEW_DATA_AVAILABLE, &encoded_len, sizeof(encoded_len));
        }
    }
}

void m55_gsound_hotword_external_process_data(uint8_t *rawDataBuf,
                                              uint32_t rawDataLen)
{
    if (HW_DETECT_STATUS_IDLE != m55_gsound_hw_context.hotwordDetectStatus)
    {
        m55_gsound_hotword_external_detect_kws_process(rawDataBuf,rawDataLen);
    }
}

void m55_gsound_handle_mic_data(uint8_t *inputBuf, uint32_t inputLen)
{
    if ((NULL != inputBuf) && (0 != inputLen))
    {
        m55_gsound_audio_context.inputDataBuf = inputBuf;
        m55_gsound_audio_context.inputDataLen = inputLen;

        m55_gsound_hotword_external_process_data(inputBuf, inputLen);
    }
    else
    {
        m55_gsound_audio_context.encodeDataLen = 0;
        GLOG_W("INVALID input param, inputBuf:%p, inputLen:%d",
               inputBuf,
               inputLen);
    }

    return;
}

void dsp_m55_gsound_init(void)
{
    memset(&m55_gsound_hw_context, 0, sizeof(m55_gsound_hw_context));

    if (m55_gsound_hw_context.hotwordDataCacheMutexId == NULL)
    {
        m55_gsound_hw_context.hotwordDataCacheMutexId = osMutexCreate((osMutex(hotwordDataCacheMutex)));
    }

    InitCQueue(&(m55_gsound_hw_context.hotwordDataCacheQueue),
               M55_PCM_DATA_CACHE_BUFFER_SIZE,
               m55PcmDataCacheBuf);

    m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_IDLE;
    m55_gsound_hw_context.hotwordBufStatus = HW_BUF_STATUS_IDLE;
    m55_gsound_hw_context.isEmptyLastTime = true;
    memcpy(m55_gsound_hw_context.activeModelId, M55_DEFAULT_MODEL_ID, GSOUND_HOTWORD_MODEL_ID_BYTES);
    memcpy(loadModelId, INVALID_MODEL_ID, GSOUND_HOTWORD_MODEL_ID_BYTES);
    memset(hwModelData, 0, GSOUND_MAX_HOTWORD_MODEL_DATA_BUFFER_SIZE);
    memset(hwModelText, 0, GSOUND_MAX_HOTWORD_MODEL_TEXT_BUFFER_SIZE);
    m55_gsound_hw_context.hotwordModelData = hwModelData;
    m55_gsound_hw_context.hotwordModelText = hwModelText;
#ifdef BISTO_DUMP_AUDIO
    audio_dump_init(M55_PCM_DATA_FRAME_SIZE / 2, 2, 1);
#endif

    if (DEFAULT_MODEL_NUM > 1)
    {
        m55_share_mem_buf = (uint8_t *)aon_mbx_heap_calloc(GSOUND_SHARE_MEM_SIZE, sizeof(uint8_t));
        ASSERT(m55_share_mem_buf != NULL, "m55_share_mem_buf malloc failed!!");
        memset(m55_share_mem_buf, 0, GSOUND_SHARE_MEM_SIZE * sizeof(uint8_t));
        GLOG_I("%s size:%d", __func__, GSOUND_SHARE_MEM_SIZE);
    }
}

void dsp_m55_gsound_sync_mcu_init(void)
{
    app_dsp_m55_ai_send_msg(DSP_M55_AI_USER_GSOUND,
                            DSP_M55_AI_GSOUND_CMD_INIT, &m55_share_mem_buf, sizeof(uint32_t));
}

void dsp_m55_gsound_open_mic(uint8_t sbc_bitpool)
{
    GLOG_I("%s sbc_bitpool:%d isStream ?:%d", __func__, sbc_bitpool, m55_gsound_audio_context.micDtatStreaming);

    if (m55_gsound_audio_context.micDtatStreaming)
    {
        GLOG_I("mic data already streaming");
    }
    else
    {
        memset(m55PcmDataCacheBuf, 0, M55_PCM_DATA_CACHE_BUFFER_SIZE);

        m55_gsound_audio_context.micDtatStreaming = true;
        app_sysfreq_req(APP_SYSFREQ_USER_AI_VOICE, APP_SYSFREQ_12M);
    }
}

void dsp_m55_gsound_close_mic()
{
    m55_gsound_audio_context.micDtatStreaming = false;
    app_sysfreq_req(APP_SYSFREQ_USER_AI_VOICE, APP_SYSFREQ_32K);
}

void dsp_m55_gsound_audio_interface_init(GSoundAudioInterface *handler)
{
    m55_gsound_audio_context.handler = handler;
}

void dsp_m55_gsound_audio_store_audio_in_settings(const void *config)
{
    memcpy((void *)&m55_gsound_audio_context.libSettings, (void *)config, sizeof(GSoundTargetAudioInSettings));
    GLOG_D("received audio in settings");
    GLOG_D("bitpool:%d", m55_gsound_audio_context.libSettings.sbc_bitpool);
    GLOG_D("enable_sidetone:%d", m55_gsound_audio_context.libSettings.enable_sidetone);
    GLOG_D("raw_samples_required:%d", m55_gsound_audio_context.libSettings.raw_samples_required);
    GLOG_D("include_sbc_headers:%d", m55_gsound_audio_context.libSettings.include_sbc_headers);
}

void dsp_m55_gsound_hw_start_detection(void *config)
{
    GSoundTargetAudioInSettings *audio_config = (GSoundTargetAudioInSettings *)config;

    ASSERT(audio_config, "%s, invalid parameters", __func__);

    ResetCQueue(&(m55_gsound_hw_context.hotwordDataCacheQueue));
    if (m55_gsound_hw_context.mHandle)
    {
        GoogleHotwordDspMultiBankReset(m55_gsound_hw_context.mHandle);

        // set hotword status to DETECT_ONGOING
        // start hotword detection progress
        m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_ONGOING;

        // open mic and start capture stream
        dsp_m55_gsound_open_mic(audio_config->sbc_bitpool);

        // store audio_config
        dsp_m55_gsound_audio_store_audio_in_settings(audio_config);
    }
}

void dsp_m55_gsound_handle_mic_data(uint8_t *micData, uint16_t len)
{
    app_dsp_m55_ai_send_rsp(DSP_M55_AI_USER_GSOUND, DSP_M55_AI_GSOUND_CMD_MIC_DATA, NULL, 0);
    if (m55_gsound_audio_context.micDtatStreaming)
    {
        ASSERT(micData, "%s invalid parameters for mic data", __func__);

        osMutexWait(m55_gsound_hw_context.hotwordDataCacheMutexId, osWaitForever);
        uint32_t availableLen = AvailableOfCQueue(&(m55_gsound_hw_context.hotwordDataCacheQueue));

        // throw the earliest cached data, if the queue is not enough
        if (availableLen < len)
        {
            GLOG_I("arrive %d will remove %d bytes", len, len - availableLen);
            DeCQueue(&(m55_gsound_hw_context.hotwordDataCacheQueue), NULL, len - availableLen);
        }

        EnCQueue(&(m55_gsound_hw_context.hotwordDataCacheQueue), micData, len);
        osMutexRelease(m55_gsound_hw_context.hotwordDataCacheMutexId);

        if (M55_PCM_DATA_CACHE_BUFFER_SIZE - availableLen + len >= M55_PCM_DATA_FRAME_SIZE)
        {
            AIV_MESSAGE_BLOCK msg = {
                .op = AIV_OP_HANDLE_DATA,
            };
            m55_ai_mailbox_put(&msg);
        }
    }
}

void dsp_m55_gsound_hw_start_stream(void)
{
    m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_UPSTREAMING;
}

int dsp_m55_gsound_hw_stop_stream(void)
{
    int ret = 0;

    GLOG_I("current hotword detection status:%d", m55_gsound_hw_context.hotwordDetectStatus);

    if (HW_DETECT_STATUS_UPSTREAMING == m55_gsound_hw_context.hotwordDetectStatus)
    {
        // enable the local mic data processing again
        m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_ONGOING;
    }
    return ret;
}

void dsp_m55_gsound_hw_stop_detection(void)
{
    m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_IDLE;
}

void dsp_m55_gsound_load_model(uint8_t *modelId)
{
    /// active default model
    MODEL_INFO_T defaultModel = {0};
    _read_model_file((void *)M55_MODEL_START_ADDR, &defaultModel);
    // update the local saved active model info
    memcpy(m55_gsound_hw_context.activeModelId, modelId, GSOUND_HOTWORD_MODEL_ID_BYTES);
    static void *memBank[MEMORY_BANK_CNT];

    memcpy((uint8_t *)m55_gsound_hw_context.hotwordModelData,
            (uint8_t *)defaultModel.bankAddr[defaultModel.dataIdx], defaultModel.dataSize);
    memcpy((uint8_t *)m55_gsound_hw_context.hotwordModelText,
            (uint8_t *)defaultModel.bankAddr[defaultModel.textIdx], defaultModel.textSize);

    memBank[defaultModel.dataIdx] = (void *)m55_gsound_hw_context.hotwordModelData;
    memBank[defaultModel.textIdx] = (void *)m55_gsound_hw_context.hotwordModelText;
    m55_gsound_hw_context.mHandle = GoogleHotwordDspMultiBankInit((void **)memBank, defaultModel.bankCnt);
    GLOG_I("m55_gsound_hw_context.mHandle is:%p dataSize:%d textSize:%d", m55_gsound_hw_context.mHandle,
    defaultModel.dataSize, defaultModel.textSize);
    ASSERT(m55_gsound_hw_context.mHandle, "libgsound init error");
}

void dsp_m55_gsound_hw_model_activate(MODEL_INFO_T *info)
{
    GSOUND_MODEL_REQ_T req;
    if (memcmp(info->modelId, INVALID_MODEL_ID, GSOUND_HOTWORD_MODEL_ID_BYTES) == 0)
    {
        m55_gsound_hw_context.hotwordDetectStatus = HW_DETECT_STATUS_IDLE;
        req.needUpdateMdl = false;
        GLOG_I("%s is invalid", __func__);
    }
    else if ((!memcmp(m55_gsound_hw_context.activeModelId, INVALID_MODEL_ID, GSOUND_HOTWORD_MODEL_ID_BYTES) &&
             !memcmp(info->modelId, M55_DEFAULT_MODEL_ID, GSOUND_HOTWORD_MODEL_ID_BYTES)) ||
             !memcmp(info->modelId, m55_gsound_hw_context.activeModelId, GSOUND_HOTWORD_MODEL_ID_BYTES))
    {
        dsp_m55_gsound_load_model((uint8_t *)(info->modelId));
        req.needUpdateMdl = false;
        GLOG_I("%s is correct model", __func__);
    }
    else /// model have changed, need load from bth
    {
        m55_model_file_sync_len = 0;
        req.needUpdateMdl = true;
        memcpy(req.modelId, info->modelId, GSOUND_HOTWORD_MODEL_ID_BYTES);
        memcpy(loadModelId, info->modelId, GSOUND_HOTWORD_MODEL_ID_BYTES);
        GLOG_I("%s need load model from bth", __func__);
    }
    app_dsp_m55_ai_send_msg(DSP_M55_AI_USER_GSOUND,
                            DSP_M55_AI_GSOUND_CMD_MODEL_FILE_REQ,
                            (uint8_t *)&req, sizeof(GSOUND_MODEL_REQ_T));
}

void dsp_m55_gsound_sync_model_file(GSOUND_SYNC_MODEL_INFO_T *modelInfo)
{
    if (m55_model_file_sync_len + modelInfo->len <= HOTWORD_MODEL_MAX_SIZE)
    {
        memcpy((void *)(M55_MODEL_START_ADDR + m55_model_file_sync_len),
               (void *)modelInfo->startAddr, modelInfo->len);
        m55_model_file_sync_len += modelInfo->len;
        if (m55_model_file_sync_len == HOTWORD_MODEL_MAX_SIZE)
        {
            dsp_m55_gsound_load_model(loadModelId);
        }
    }
    else
    {
        GLOG_I("m55 model file mem is not enough!!");
    }

    app_dsp_m55_ai_send_rsp(DSP_M55_AI_USER_GSOUND,
                            DSP_M55_AI_GSOUND_CMD_SYNC_MODEL_FILE, NULL, 0);
}

double dsp_m55_gsound_audio_get_sbc_frame_cnt_per_ms(void)
{
    return frameCntPerMs;
}

void dsp_m55_gsound_process(uint16_t cmd, uint8_t* ptr, uint16_t len)
{
    if (cmd != DSP_M55_AI_GSOUND_CMD_MIC_DATA)
    {
        GLOG_I("%s cmd:%d len:%d", __func__, cmd, len);
    }

    switch(cmd)
    {
        case DSP_M55_AI_GSOUND_CMD_OPEN_MIC:
        {
            ASSERT(ptr, "%s invalid parameters for open mic", __func__);
            dsp_m55_gsound_open_mic(ptr[0]);
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_CLOSE_MIC:
        {
            dsp_m55_gsound_close_mic();
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_MIC_DATA:
        {
            dsp_m55_gsound_handle_mic_data(ptr, len);
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_HW_START_DETECTION:
        {
            ASSERT(ptr, "%s invalid parameters for hw start detection", __func__);
            dsp_m55_gsound_hw_start_detection(ptr);
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_HW_START_STREAM:
        {
            dsp_m55_gsound_hw_start_stream();
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_HW_STOP_STREAM:
        {
            dsp_m55_gsound_hw_stop_stream();
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_HW_STOP_DETECTION:
        {
            dsp_m55_gsound_hw_stop_detection();
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_HW_MODEL_ACTIVATE:
        {
            ASSERT(ptr, "%s invalid parameters for hw model activate", __func__);
            dsp_m55_gsound_hw_model_activate((MODEL_INFO_T*)ptr);
        }
        break;
        case DSP_M55_AI_GSOUND_CMD_SYNC_MODEL_FILE:
        {
            dsp_m55_gsound_sync_model_file((GSOUND_SYNC_MODEL_INFO_T *)ptr);
        }
        break;
        default:
            break;
    }
}