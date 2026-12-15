/***************************************************************************
 *
 * Copyright 2015-2023 BES.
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
#include "string.h"
#include "cmsis.h"
#include "hal_trace.h"
#include "dma_polling_algo.h"
#include "dma_polling_howling.h"
#include "dma_polling_srv.h"
#include "dma_polling_stream.h"
#include "amb_howling_detection.h"
#include "dma_polling_config.h"
#include "anc_assist.h"
#include "app_anc_utils.h"
#include "app_anc_assist.h"
#include "app_anc.h"


#define HEAP_BUFF_SIZE (12 * 1024)
#include "ext_heap.h"
static uint8_t amb_howling_ext_heap[HEAP_BUFF_SIZE];

#define ALGO_NAME        howling
#define IS_ALGO_SELECTED (DMA_POLLING_CHECK(DMA_POLLING_SELECTED(ALGO_NAME)) == 1)

static uint32_t g_ch_num;
static uint32_t g_bytes;

#define _PCM_T int32_t
static float *g_dma_polling_ff_mic_buf[MAX_FF_CHANNEL_NUM]       = {NULL};
static float *g_dma_polling_fb_mic_buf[MAX_FB_CHANNEL_NUM]       = {NULL};
static float *g_dma_polling_talk_mic_buf[MAX_TALK_CHANNEL_NUM]     = {NULL};
static float *g_dma_polling_ref_mic_buf[MAX_REF_CHANNEL_NUM]      = {NULL};

#define DMA_POLLING_BUF_LEN     (240)
#define _CHANNEL_NUM            (MAX_FF_CHANNEL_NUM + MAX_FB_CHANNEL_NUM + MAX_TALK_CHANNEL_NUM + MAX_REF_CHANNEL_NUM)

static float dma_polling_capture_buf[_CHANNEL_NUM][DMA_POLLING_BUF_LEN];

#ifdef DMA_POLLING_AUDIO_DUMP
static int16_t dma_polling_dump_buf[DMA_POLLING_BUF_LEN * _CHANNEL_NUM];
#endif

#define HOWLING_SAMPLE_RATE    (16000)
#define HOWLING_FRAME_LEN      (80)
#define _SAMPLE_BITS           (24)
#define ALGO_CHANNEL_NUM    _CHANNEL_NUM

int32_t app_howling_detect_close(void);
int32_t app_howling_detect_open(void);

static bool g_is_opened_flag = false;

static AmbHowlingState *amb_howling_st = NULL;
static AmbHowlingRes amb_howling_res;

static AmbHowlingConfig amb_howling_cfg = {
    .bypass = 0,
    .debug_en = 0,

    .ff_howling_cfg = {
        .hybrid_anc = true,
        .ind0 = 11,
        .ind1 = 60,
        .delta_ff_fb = 100000.0f,
        .detect_time = 2,
        .time_thd = 250,
        .power_thd = 2e4f,
        .min_energy_thd = 2e5f,

        .none_gain = 1.0f,
        .stage1_gain = 0.5f,
        .stage2_gain = 0.25f,
        .stage3_gain = 0.0001f,
    },
    .fb_howling_cfg = {
        .hybrid_anc = true,
        .ind0 = 11,
        .ind1 = 60,
        .delta_ff_fb = 100000.0f,
        .detect_time = 2,
        .time_thd = 250,
        .power_thd = 1e3f,
        .min_energy_thd = 2e5f,

        .none_gain = 1.0f,
        .stage1_gain = 0.5f,
        .stage2_gain = 0.25f,
        .stage3_gain = 0.0001f,
    },
};

int32_t app_howling_detect_process(float **ff_mic, float **fb_mic, float **talk_mic, float **ref, uint32_t frame_len)
{
    // TRACE(0,"[%s] frame len: %d",__func__, frame_len);
    ASSERT(amb_howling_st != NULL, "[%s] amb_howling_st is NULL", __func__);

    int32_t buffer_request = 0;
#ifdef AMB_HOWLING_MCPS
    stream_mcps_run_pre(g_stream_mcps_name);
#endif

     amb_howling_res = howling_detection_process(amb_howling_st, ff_mic, HOWLING_MAX_FF_CHANNEL_NUM, fb_mic, HOWLING_MAX_FB_CHANNEL_NUM,
                                talk_mic, HOWLING_MAX_TALK_CHANNEL_NUM, ref, HOWLING_MAX_REF_CHANNEL_NUM, frame_len);

    if ((amb_howling_res.ff_gain_changed[0] == AMB_HOWLING_STATUS_CHANGED) ||
        (amb_howling_res.fb_gain_changed[0] == AMB_HOWLING_STATUS_CHANGED)) {
#ifdef ANC_IIR_LINEAR_SMOOTH_MODE
        if ((amb_howling_res.hybrid_howling_status[0] == AMB_HOWLING_STATUS_NORMAL) || (amb_howling_res.hybrid_howling_status[0] == AMB_HOWLING_STATUS_INVALID)){
            anc_ramp_set_time(ANC_SMOOTH_SWITCH_GAIN_MS);
        } else {
            anc_ramp_set_time(2);
        }
#endif
        app_anc_set_gain_f32(ANC_GAIN_USER_AMB, ANC_TALKTHRU, amb_howling_res.ff_gain[0], amb_howling_res.ff_gain[0]);
        app_anc_set_gain_f32(ANC_GAIN_USER_AMB, ANC_FEEDBACK, amb_howling_res.fb_gain[0], amb_howling_res.fb_gain[0]);
    }

    if (amb_howling_algo_check_ll_request(&amb_howling_res)) {
        amb_howling_detection_reset_ll_request();
        buffer_request = 5;
    } else {
        amb_howling_status_t howling_ff_single_res = amb_howling_get_ff_single_detect_res();
        amb_howling_status_t howling_fb_single_res = amb_howling_get_fb_single_detect_res();
        if (((howling_ff_single_res == AMB_HOWLING_STATUS_NORMAL) && (howling_fb_single_res == AMB_HOWLING_STATUS_NORMAL)) || (amb_howling_res.hybrid_howling_status[0] == AMB_HOWLING_STATUS_HOWLING_STAGE3)) {
            buffer_request = 15;
        }
    }

#ifdef AMB_HOWLING_MCPS
    stream_mcps_run_post(g_stream_mcps_name);
#endif

    return buffer_request;
}

#ifdef DMA_POLLING_ON_DSP
int32_t dma_polling_howling_open(void)
{
    struct dma_polling_cmd *cmd = (struct dma_polling_cmd *)dma_polling_cmd_get_current();
    if (cmd == NULL)
        return -1;

    uint32_t ff_indx = cmd->mic_index[MIC_FF_L];
    uint32_t talk_indx = cmd->mic_index[MIC_TALK_L];
    uint32_t fb_indx = cmd->mic_index[MIC_FB_L];
    uint32_t ref_indx = cmd->mic_index[MIC_REF_L];

    g_ch_num = cmd->channel_num;
    g_bytes = cmd->sample_bytes;

    TRACE(0, "[%s] ch:%d byte:%d", __func__, g_ch_num, g_bytes);

    if (ff_indx < MIC_QTY) {
        for (uint8_t i = 0; i < MAX_FF_CHANNEL_NUM; i++) {
            g_dma_polling_ff_mic_buf[i] = dma_polling_capture_buf[ff_indx + i];
        }
    }
    if (fb_indx < MIC_QTY) {
        for (uint8_t i = 0; i < MAX_FB_CHANNEL_NUM; i++) {
            g_dma_polling_fb_mic_buf[i] = dma_polling_capture_buf[fb_indx + i];
        }
    }
    if (talk_indx < MIC_QTY) {
        for (uint8_t i = 0; i < MAX_TALK_CHANNEL_NUM; i++) {
            g_dma_polling_talk_mic_buf[i] = dma_polling_capture_buf[talk_indx + i];
        }
    }
    if (ref_indx < MIC_QTY) {
        for (uint8_t i = 0; i < MAX_REF_CHANNEL_NUM; i++) {
            g_dma_polling_ref_mic_buf[i] = dma_polling_capture_buf[ref_indx + i];
        }
    }

    app_howling_detect_open();
    return 0;
}

int32_t dma_polling_howling_close(void)
{
    app_howling_detect_close();
    return 0;
}

static int32_t dma_polling_howling_cmd_handler(void *cfg, uint32_t len)
{

    return 0;
}

static int32_t dma_polling_howling_process(void *buf, uint32_t len)
{
    if (g_bytes == 0 || g_ch_num == 0)
        return 0;

    uint32_t frame_len = len / g_bytes / g_ch_num;

    // TRACE(0, "%s len:%d frame:%d, ch_num:%d", __func__, len, frame_len, g_ch_num);

    ASSERT(frame_len <= DMA_POLLING_BUF_LEN, "[%s] len :%d is wrong", __func__, frame_len);

    _PCM_T *pcm_buf = (_PCM_T *)buf;

    static int32_t buffer_request_last_ms = 15;

    for (int i = 0; i < frame_len; ++i) {
        for (int j = 0; j < g_ch_num; ++j) {
            dma_polling_capture_buf[j][i] = pcm_buf[j + i * g_ch_num];
        }
    }

    if ((frame_len != DMA_POLLING_BUF_LEN) && (frame_len != 80) && (frame_len != 120) && (frame_len != 160)) {
        TRACE(0, "[warning] len:%d", frame_len);
        return 0;
    }

#ifdef DMA_POLLING_AUDIO_DUMP
    for (int i = 0; i < frame_len; ++i) {
        dma_polling_dump_buf[i] = (int16_t)((int32_t)g_dma_polling_ff_mic_buf[0][i] >> 8);
    }

    data_dump_run(0, "tx", dma_polling_dump_buf, frame_len * 2);
#endif

    int32_t buffer_request_ms = app_howling_detect_process(g_dma_polling_ff_mic_buf, g_dma_polling_fb_mic_buf, g_dma_polling_ff_mic_buf, g_dma_polling_ref_mic_buf, frame_len);
    if ((buffer_request_ms != 0) && (buffer_request_ms != buffer_request_last_ms)) {
        dma_polling_srv_set_irq_ms(buffer_request_ms, g_ch_num, HOWLING_SAMPLE_RATE, g_bytes);
        buffer_request_last_ms = buffer_request_ms;
    }

    return 0;
}

static void dma_polling_howling_init(bool init)
{
    if (init) {
        dma_polling_howling_open();
    } else {
        dma_polling_howling_close();
    }
}

static const struct dma_polling_algo DMA_POLLING_CONCAT(ALGO_NAME, _algo) = {
    .name = DMA_POLLING_STRINGIFY(ALGO_NAME),
    .irq_period_ms = 0,
    .init = dma_polling_howling_init,
    .cfg  = dma_polling_howling_cmd_handler,
    .proc = dma_polling_howling_process,
};

DMA_POLLING_ALGO_REGISTER(ALGO_NAME, en)
{
    TRACE(0, "[%s]", __func__);

    if (en) {
        dma_polling_algo_register(&DMA_POLLING_CONCAT(ALGO_NAME, _algo));
        dma_polling_algo_select(DMA_POLLING_STRINGIFY(ALGO_NAME));
    }

    return 0;
}
#else
DMA_POLLING_ALGO_REGISTER(ALGO_NAME, en)
{
    TRACE(0, "[%s]", __func__);

    (void)en;

    return 0;
}
#endif

#ifdef DMA_POLLING_ON_APP
int32_t app_dma_polling_howling_open(void)
{
    TRACE(0, "[%s]", __func__);

#if IS_ALGO_SELECTED
    app_dma_polling_capture_stream_on(true);
#else
    TRACE(0, "[%s] no define the algo", __func__);
#endif

    return 0;
}

int32_t app_dma_polling_howling_close(void)
{
    TRACE(0, "[%s]", __func__);

#if IS_ALGO_SELECTED
    app_dma_polling_capture_stream_on(false);
#else
    TRACE(0, "[%s] no define the algo", __func__);
#endif

    return 0;
}
#endif

int32_t app_howling_detect_open(void)
{
    TRACE(0,"[%s]...", __func__);
    TRACE(0,"%s", amb_howling_detection_version ());

    ext_heap_init(amb_howling_ext_heap);

    amb_howling_st = amb_howling_create(HOWLING_SAMPLE_RATE, _SAMPLE_BITS, g_ch_num, HOWLING_FRAME_LEN, &amb_howling_cfg, &ext_allocator);
    ASSERT(amb_howling_st != NULL, "[%s] amb_howling_st is NULL", __func__);
    g_is_opened_flag = true;

#ifdef AMB_HOWLING_MCPS
    stream_mcps_start(g_stream_mcps_name, HOWLING_FRAME_LEN / (HOWLING_SAMPLE_RATE  / 1000), 3000);
#endif

    return 0;
}

int32_t app_howling_detect_close(void)
{
    TRACE(0,"[%s]...", __func__);

    if (amb_howling_st != NULL) {
        amb_howling_destroy(amb_howling_st);
        amb_howling_st = NULL;
    }
    g_is_opened_flag = false;

    ext_heap_deinit();
#ifdef AMB_HOWLING_MCPS
    stream_mcps_stop(g_stream_mcps_name);
#endif

    return 0;
}

int32_t app_howling_reset(void)
{
    TRACE(0,"[%s]...", __func__);
    if (amb_howling_st) {
        amb_howling_destroy(amb_howling_st);
        amb_howling_st = NULL;
        ext_heap_deinit();
        amb_howling_st = amb_howling_create(HOWLING_SAMPLE_RATE, _SAMPLE_BITS, ALGO_CHANNEL_NUM, HOWLING_FRAME_LEN, &amb_howling_cfg, &ext_allocator);
        ASSERT(amb_howling_st != NULL, "[%s] amb_howling_st is NULL", __func__);

        g_is_opened_flag = true;
    }

    return 0;
}

