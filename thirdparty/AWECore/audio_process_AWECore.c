/***************************************************************************
 *
 * Copyright 2015-2026 BES.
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
#include "AWECore.h"
#include "AWEInstance.h"
#include "StandardDefs.h"
#include "Errors.h"
#include "AWECoreUtils.h"
#include "awe_pump_utils.h"
#include "awe_user.h"
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
#include "awe_cp_accel.h"
#endif
#include "kfifo.h"
#include "stream_mcps.h"
#include "audio_process_AWECore.h"
#include "app_utils.h"
#include "hal_cmd.h"
#include "heap_api.h"

#if defined(AWE_LOAD_DUALCORE_TEST_PROJECT)
#include "DualCoreBiquad_ModuleListInst0.h"
#include "DualCoreBiquad_HeapSizeInst0.h"
#include "DualCoreBiquad_InitAWB.h"
#elif defined(AWE_LOAD_CUSTOM_PROJECT)
#include "ModuleList.h"
extern const unsigned int Core0_InitCommands[];
extern unsigned int Core0_InitCommands_Len;
#else
#include "ModuleList.h"
extern const unsigned int AWBCmds[];
extern unsigned int AWBCmds_Len;
#endif

static const unsigned int *awe_get_default_awb(unsigned int *len)
{
#if defined(AWE_LOAD_DUALCORE_TEST_PROJECT)
    *len = DualCoreBiquad_Len;
    return DualCoreBiquad;
#elif defined(AWE_LOAD_CUSTOM_PROJECT)
    *len = Core0_InitCommands_Len;
    return Core0_InitCommands;
#else
    *len = AWBCmds_Len;
    return AWBCmds;
#endif
}

#if defined(AWE_LOCK_SYSFREQ_208M)
#define AWE_MCPS_SYSFREQ     208
#else
#define AWE_MCPS_SYSFREQ     0
#endif

// #define CALC_MIPS_CNT_THD_MS        (3000)

#ifndef AUDIO_WAVER_USE_STATIC_MEM
#define AUDIO_WAVER_USE_STATIC_MEM  0  // Default to dynamic memory
#endif

#define AWE_AP_LAYOUT_MASK (1u << 0)
#define AWE_CP_LAYOUT_MASK (1u << 1)

AWEInstance g_AWEInstance = {0};
static IOPinDescriptor aweInputPin;
static IOPinDescriptor aweOutputPin;

const void* g_module_descriptor_table[] = { LISTOFCLASSOBJECTS};
static bool g_awe_status = false;

static enum AUD_SAMPRATE_T g_sample_rate;
static uint32_t g_ch_num;
static uint32_t g_sample_bytes;
static uint32_t g_frame_bytes;
static uint32_t g_block_bytes;
static SampleType g_sample_type;

#if !defined(AWE_LOAD_DUALCORE_TEST_PROJECT)
#define MASTER_HEAP_SIZE   (5120)
#define FASTB_HEAP_SIZE    (256)
#define SLOW_HEAP_SIZE     (1024)
#define SHARED_HEAP_SIZE   (256)
#endif

#if AUDIO_WAVER_USE_STATIC_MEM
UINT32 g_FastHeapA[MASTER_HEAP_SIZE];
UINT32 g_FastHeapB[FASTB_HEAP_SIZE];
UINT32 g_SlowHeap[SLOW_HEAP_SIZE];
UINT32 g_SharedHeap[SHARED_HEAP_SIZE];
#else
UINT32 *g_FastHeapA = NULL;
UINT32 *g_FastHeapB = NULL;
UINT32 *g_SlowHeap = NULL;
UINT32 *g_SharedHeap = NULL;
#endif

#define PACKET_BUFFER_SIZE 264
UINT32 AWE_Packet_Buffer[PACKET_BUFFER_SIZE];
UINT32 AWE_Packet_Buffer_Reply[PACKET_BUFFER_SIZE];

static uint8_t inFifoBuf[AWE_MAX_FIFO_SIZE];
static uint8_t outFifoBuf[AWE_MAX_FIFO_SIZE];

static struct kfifo inFifo;
static struct kfifo outFifo;

static int32_t blockLR[AWE_BLOCK_SIZE * AWE_MAX_CH_NUM];
static int32_t zeroBlock[AWE_BLOCK_SIZE * AWE_MAX_CH_NUM] = {0};

#define AWE_SUMMARY_INTERVAL_SEC     5u

static uint32_t g_awe_sample_accum;
static uint32_t g_awe_pump_count;
static uint32_t g_last_summary_pump_count;
static uint32_t g_summary_sample_threshold;

#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
static uint32_t g_awe_no_ap_pump_count;
static bool g_no_ap_pump_first_printed;
static uint32_t g_last_summary_no_ap_pump_count;
static struct awe_cp_accel_stats g_last_summary_stats;
#endif

static void awe_summary_reset(void)
{
    g_awe_sample_accum = 0;
    g_awe_pump_count = 0;
    g_last_summary_pump_count = 0;
    g_summary_sample_threshold = AWE_SUMMARY_INTERVAL_SEC * (uint32_t)g_sample_rate;
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    g_awe_no_ap_pump_count = 0;
    g_no_ap_pump_first_printed = false;
    g_last_summary_no_ap_pump_count = 0;
    memset(&g_last_summary_stats, 0, sizeof(g_last_summary_stats));
#endif
}

static void awe_summary_report(void)
{
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    struct awe_cp_accel_stats cur;

    awe_cp_accel_get_stats(&cur);

    TRACE(0, "[AWE_SUMMARY] d=%u c=%u over=%u send=%u pump=%u",
          cur.dispatch_count - g_last_summary_stats.dispatch_count,
          cur.complete_count - g_last_summary_stats.complete_count,
          cur.overrun_count - g_last_summary_stats.overrun_count,
          cur.send_error_count - g_last_summary_stats.send_error_count,
          cur.pump_error_count - g_last_summary_stats.pump_error_count);
    TRACE(0, "[AWE_SUMMARY] defer=%u no_ap=%u max_ticks=%u",
          cur.deferred_limit_count - g_last_summary_stats.deferred_limit_count,
          g_awe_no_ap_pump_count - g_last_summary_no_ap_pump_count,
          cur.max_cp_ticks);

    g_last_summary_stats = cur;
    g_last_summary_no_ap_pump_count = g_awe_no_ap_pump_count;
#else
    TRACE(0, "[AWE_SUMMARY] pump=%u",
          g_awe_pump_count - g_last_summary_pump_count);
    g_last_summary_pump_count = g_awe_pump_count;
#endif
}


void awe_reset_dynamic_buffer(void)
{
#if !AUDIO_WAVER_USE_STATIC_MEM
    g_FastHeapA = NULL;
    g_FastHeapB = NULL;
    g_SlowHeap = NULL;
    g_SharedHeap = NULL;
    TRACE(1, "[AWE] Dynamic memory reset, will reallocate on next open");
#endif
}

// Function to allocate static memory
static int32_t awe_allocate_static_memory(void)
{
#if AUDIO_WAVER_USE_STATIC_MEM
    // Static memory is already allocated at compile time
    return 0;
#else
    // If dynamic memory is already allocated, reuse it
    if (g_FastHeapA != NULL) {
        TRACE(1, "[AWE] Reusing existing dynamic memory");
        return 0;
    }

    uint32_t total_size = (MASTER_HEAP_SIZE + FASTB_HEAP_SIZE + SLOW_HEAP_SIZE + SHARED_HEAP_SIZE) * sizeof(UINT32);

    if (!syspool_get_buff((uint8_t**)&g_FastHeapA, total_size)) {
        TRACE(0, "[AWE] Failed to allocate dynamic memory for heaps");
        return -1;
    }

    g_FastHeapB = g_FastHeapA + MASTER_HEAP_SIZE;
    g_SlowHeap = g_FastHeapB + FASTB_HEAP_SIZE;
    g_SharedHeap = g_SlowHeap + SLOW_HEAP_SIZE;

    TRACE(1, "[AWE] Dynamic memory allocated: FastHeapA=%p, FastHeapB=%p, SlowHeap=%p, SharedHeap=%p",
          g_FastHeapA, g_FastHeapB, g_SlowHeap, g_SharedHeap);
    return 0;
#endif
}

///-----------------------------------------------------------------------------
/// METHOD:  INT32 usrCallbackAudioStart(AWEInstance *pAWE)
/// PURPOSE: Start audio processing callback
///-----------------------------------------------------------------------------
INT32 usrCallbackAudioStart(AWEInstance *pAWE)
{
    // Target specific configurations, if any, before starting the layout pump.
    // Like enabling audio IO interrupts etc.

    return 0;

}   // End usrCallbackAudioStart

///-----------------------------------------------------------------------------
/// METHOD:  INT32 usrCallbackAudioStop(AWEInstance *pAWE)
/// PURPOSE: Stop audio processing callback
///-----------------------------------------------------------------------------
INT32 usrCallbackAudioStop(AWEInstance *pAWE)
{
    // Target specific configurations, if any, before destroying the layout.

    return 0;

}   // End usrCallbackAudioStop

static SampleType awe_bits_to_sample_type(enum AUD_BITS_T bits)
{
    switch (bits) {
    case AUD_BITS_16:
        return Sample16bit;
    case AUD_BITS_24:
        return Sample24bit_low;
    case AUD_BITS_32:
        return Sample32bit;
    default:
        return Sample24bit_low;
    }
}

static uint32_t awe_bits_to_sample_bytes(enum AUD_BITS_T bits)
{
    switch (bits) {
    case AUD_BITS_16:
        return 2;
    case AUD_BITS_24:
    case AUD_BITS_32:
        return 4;
    default:
        return 4;
    }
}

int awe_open(const struct awe_config *cfg)
{
    if (g_awe_status) {
        TRACE(0, "[AWE] Already open");
        return -9;
    }

    if (cfg == NULL || cfg->ch_num == 0 || cfg->ch_num > AWE_MAX_CH_NUM ||
        cfg->sample_rate == 0 ||
        (cfg->sample_bits != AUD_BITS_16 &&
         cfg->sample_bits != AUD_BITS_24 &&
         cfg->sample_bits != AUD_BITS_32)) {
        TRACE(0, "[AWE] Invalid config (rate=%u ch=%u bits=%d)", cfg ? cfg->sample_rate : 0,
              cfg ? cfg->ch_num : 0, cfg ? (int)cfg->sample_bits : -1);
        return -1;
    }

    if (awe_allocate_static_memory() != 0) {
        TRACE(0, "[AWE] Memory allocation failed");
        return -6;
    }

    g_sample_rate  = cfg->sample_rate;
    g_ch_num       = cfg->ch_num;
    g_sample_bytes = awe_bits_to_sample_bytes(cfg->sample_bits);
    g_frame_bytes  = g_ch_num * g_sample_bytes;
    g_block_bytes  = AWE_BLOCK_SIZE * g_frame_bytes;
    g_sample_type  = awe_bits_to_sample_type(cfg->sample_bits);

    memset(&g_AWEInstance, 0, sizeof(AWEInstance));

    g_AWEInstance.numProcessingInstances = 1;
    g_AWEInstance.pInputPin = &aweInputPin;
    g_AWEInstance.pOutputPin = &aweOutputPin;

    g_AWEInstance.pPacketBuffer = AWE_Packet_Buffer;
    g_AWEInstance.pReplyBuffer = AWE_Packet_Buffer_Reply;

    g_AWEInstance.packetBufferSize = PACKET_BUFFER_SIZE;

    g_AWEInstance.pModuleDescriptorTable = g_module_descriptor_table;

    UINT32 module_descriptor_table_size = sizeof(g_module_descriptor_table) / sizeof(g_module_descriptor_table[0]);
    g_AWEInstance.numModules = module_descriptor_table_size;

#if defined(AWE_LOAD_DUALCORE_TEST_PROJECT) || \
    defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    g_AWEInstance.numThreads = 2;
#else
    g_AWEInstance.numThreads = 1;
#endif

    g_AWEInstance.sampleRate = (UINT32)cfg->sample_rate;

    g_AWEInstance.fundamentalBlockSize = AWE_BLOCK_SIZE;

#if defined(AWE_LOCK_SYSFREQ_208M)
    g_AWEInstance.coreSpeed = 208000000.0f;
    g_AWEInstance.profileSpeed = 208000000.0f;
#endif

    g_AWEInstance.pFlashFileSystem = 0;

    g_AWEInstance.fastHeapASize = MASTER_HEAP_SIZE;
    g_AWEInstance.fastHeapBSize = FASTB_HEAP_SIZE;
    g_AWEInstance.slowHeapSize = SLOW_HEAP_SIZE;
    g_AWEInstance.sharedHeapSize = SHARED_HEAP_SIZE;

    g_AWEInstance.pFastHeapA = g_FastHeapA;
    g_AWEInstance.pFastHeapB = g_FastHeapB;
    g_AWEInstance.pSlowHeap = g_SlowHeap;
    g_AWEInstance.pSharedHeap = g_SharedHeap;

    g_AWEInstance.pName = "demo_code";
    g_AWEInstance.userVersion = (UINT32) 251230;

    g_AWEInstance.cbAudioStart = &usrCallbackAudioStart;
    g_AWEInstance.cbAudioStop = &usrCallbackAudioStop;

    kfifo_init(&inFifo,  inFifoBuf,  AWE_MAX_FIFO_SIZE);
    kfifo_init(&outFifo, outFifoBuf, AWE_MAX_FIFO_SIZE);

    kfifo_put(&outFifo, (uint8_t *)zeroBlock, g_block_bytes);

    AWE_ASSERT(kfifo_len(&outFifo) == g_block_bytes, "Error fill outFifo!");

    int ret_in = awe_initPin(&aweInputPin, g_ch_num, "inpin");
    if (ret_in != 0) {
        TRACE(0, "Error inputPin,ret_in=%d", ret_in);
        return -3;
    }

    int ret_out = awe_initPin(&aweOutputPin, g_ch_num, "outpin");
    if (ret_out != 0) {
        TRACE(0, "Error outputPin,ret_out=%d", ret_out);
        return -4;
    }

    int ret_init = awe_init(&g_AWEInstance);
    if (ret_init != 0) {
        TRACE(0, "Error init,ret_init=%d", ret_init);
        return -5;
    }

    aweuser_init();
    awe_setProfilingOptions(&g_AWEInstance,
                            AWE_ACCURATE_PROFILING_BIT_MASK,
                            AWE_ENABLE_ACCURATE_PROFILING);

    UINT32 pos = 0;
    const unsigned int *awb = cfg->awb_array;
    unsigned int awb_len = cfg->awb_len;
    if (awb == NULL) {
        awb = awe_get_default_awb(&awb_len);
    }
    INT32 ret = awe_loadAWBfromArray(&g_AWEInstance, awb, awb_len, &pos);
    TRACE(0, "AWB load ret=%d, pos=%u", ret, pos);
    if (ret != 0)
    {
        TRACE(0, "awe_loadAWBfromArray failed, ret=%d", ret);
        return -7;
    }

    {
        UINT32 layout_block_size = 0;
        UINT32 layout_in_ch = 0;
        UINT32 layout_out_ch = 0;
        INT32 block_ret = awe_layoutGetInputBlockSize(
            &g_AWEInstance, 0, &layout_block_size);
        awe_layoutGetChannelCount(&g_AWEInstance, 0,
                                  &layout_in_ch, &layout_out_ch);

        if (block_ret == 0 && layout_block_size != AWE_BLOCK_SIZE) {
            TRACE(0, "[AWE] BLOCK_MISMATCH fw=%u layout=%u",
                  AWE_BLOCK_SIZE, layout_block_size);
            return -10;
        }
        if (block_ret != 0) {
            TRACE(0, "[AWE] get layout block failed, ret=%d", block_ret);
        }
        if (layout_in_ch != 0 && cfg->ch_num != layout_in_ch) {
            TRACE(0, "[AWE] CH_MISMATCH cfg=%u layout=%u out=%u",
                  cfg->ch_num, layout_in_ch, layout_out_ch);
            return -11;
        }
    }

#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    awe_fwSetLayoutCoreAffinity(&g_AWEInstance, 0, 0);
    awe_fwSetLayoutCoreAffinity(&g_AWEInstance, 1, 1);

    int cp_ret = awe_cp_accel_open(&g_AWEInstance,
                                   AWE_AP_LAYOUT_MASK,
                                   AWE_CP_LAYOUT_MASK);
    if (cp_ret != AWE_CP_ACCEL_OK) {
        TRACE(0, "awe_cp_accel_open failed, ret=%d", cp_ret);
        return -8;
    }
#endif

    awe_summary_reset();

    TRACE(5,"[%s] block=%d bytes=%d fifo=%d", __func__, AWE_BLOCK_SIZE, g_block_bytes, AWE_MAX_FIFO_SIZE);

#if defined(CALC_MIPS_CNT_THD_MS)
    float frame_ms = (float)(cfg->frame_size * 1000) / (float)cfg->sample_rate;
    stream_mcps_start("AWECore", AWE_MCPS_SYSFREQ, frame_ms, CALC_MIPS_CNT_THD_MS);
    TRACE(4, "[%s] sample rate=%d, frams ms=%.2f, cnt_ms=%d", __func__,
                        cfg->sample_rate, (double)frame_ms, CALC_MIPS_CNT_THD_MS);
#endif

#if defined(AWE_LOCK_SYSFREQ_208M)
    app_sysfreq_req(APP_SYSFREQ_USER_AWE, APP_SYSFREQ_208M);
#endif
    g_awe_status = true;

    return 0;
}

static INT32 awe_process_ready_layouts(void)
{
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    int cp_was_running = awe_cp_accel_is_running();
    INT32 ready_mask = awe_audioGetPumpMask(&g_AWEInstance);
    uint32_t cp_ready_mask;
    bool ap_pumped = false;

    if (ready_mask < 0) {
        return ready_mask;
    }

    cp_ready_mask = (uint32_t)ready_mask & AWE_CP_LAYOUT_MASK;
    if (((uint32_t)ready_mask & AWE_AP_LAYOUT_MASK) != 0u) {
        INT32 ret = awe_pump_layout_mask(&g_AWEInstance,
                                         AWE_AP_LAYOUT_MASK);
        if (ret < 0) {
            return ret;
        }
        ap_pumped = true;

        ready_mask = awe_audioGetPumpMask(&g_AWEInstance);
        if (ready_mask < 0) {
            return ready_mask;
        }
        cp_ready_mask |= (uint32_t)ready_mask & AWE_CP_LAYOUT_MASK;
    }

    if (cp_ready_mask != 0u) {
        int ret = awe_cp_accel_dispatch(cp_ready_mask);
        if (ret != AWE_CP_ACCEL_OK && ret != AWE_CP_ACCEL_E_BUSY) {
            TRACE(0, "awe_cp_accel_dispatch failed, ret=%d", ret);
        }
    } else if (ap_pumped && cp_was_running) {
        awe_cp_accel_note_overrun_if_running();
    }

    if (!ap_pumped) {
        uint32_t count = ++g_awe_no_ap_pump_count;

        if (!g_no_ap_pump_first_printed) {
            g_no_ap_pump_first_printed = true;
            struct awe_cp_accel_stats stats;

            awe_cp_accel_get_stats(&stats);
            TRACE(0, "[AWE_SCHED] NO_AP_PUMP n=%u ready=0x%x state=%u run=0x%x d=%u c=%u over=%u",
                  count, (uint32_t)ready_mask, stats.state,
                  stats.cp_running_mask, stats.dispatch_count,
                  stats.complete_count, stats.overrun_count);
        }
    }

    return 0;
#else
    return awe_pump_all_ready(&g_AWEInstance);
#endif
}

int awe_process(uint8_t *buf, uint32_t len)
{
    if (!g_awe_status)
        return -3;
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_pre("AWECore");
#endif

    uint32_t pump_cnt = 0;
    uint32_t in_off = 0, out_off = 0;
    uint32_t iter_cnt = 0;
    uint32_t max_iter = 2 * (len / g_frame_bytes) + 4;

    AWE_ASSERT((len % g_frame_bytes) == 0, "Error len!");

    while (out_off < len) {
        if (++iter_cnt > max_iter) {
            TRACE(0, "[AWE] process loop stuck: in_off=%u out_off=%u len=%u block=%u",
                  in_off, out_off, len, g_block_bytes);
            break;
        }
        if (in_off < len) {
            uint32_t need = g_block_bytes - kfifo_len(&inFifo);
            uint32_t fill = (len - in_off < need) ? (len - in_off) : need;
            kfifo_put(&inFifo, buf + in_off, fill);
            in_off += fill;
        }

        if (kfifo_len(&inFifo) >= g_block_bytes) {
            kfifo_get(&inFifo, (uint8_t *)blockLR, g_block_bytes);

            uint8_t *sample_base = (uint8_t *)blockLR;
            for (uint32_t i = 0; i < g_ch_num; i++) {
                awe_audioImportSamples(&g_AWEInstance, sample_base + i * g_sample_bytes,
                                       g_ch_num, i, g_sample_type);
            }

            INT32 ret = awe_process_ready_layouts();
            if (ret < 0 && ret != E_NO_LAYOUTS && ret != E_AUDIO_NOT_STARTED) {
                TRACE(0, "awe_process_ready_layouts failed, ret=%d", ret);
            }

            for (uint32_t i = 0; i < g_ch_num; i++) {
                awe_audioExportSamples(&g_AWEInstance, sample_base + i * g_sample_bytes,
                                       g_ch_num, i, g_sample_type);
            }

            kfifo_put(&outFifo, (uint8_t *)blockLR, g_block_bytes);
            pump_cnt++;
            g_awe_pump_count++;
        }

        uint32_t window = in_off - out_off;
        uint32_t avail  = kfifo_len(&outFifo);
        uint32_t drain  = (len - out_off < avail) ? (len - out_off) : avail;
        if (window < drain)
            drain = window;
        kfifo_get(&outFifo, buf + out_off, drain);
        out_off += drain;
    }

    AWE_ASSERT(out_off == len, "Error, Outfifo underflow!");

    g_awe_sample_accum += len / g_frame_bytes;
    if (g_awe_sample_accum >= g_summary_sample_threshold) {
        g_awe_sample_accum -= g_summary_sample_threshold;
        awe_summary_report();
    }

    AWE_DEBUG(0, "[%s] len=%u pump=%u in=%u out=%u", __func__, len, pump_cnt, kfifo_len(&inFifo), kfifo_len(&outFifo));

#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_post("AWECore");
#endif

    return 0;
}

void awe_close(void)
{
    if (!g_awe_status) {
        return;
    }

    g_awe_status = false;
#if defined(AWE_LOCK_SYSFREQ_208M)
    app_sysfreq_req(APP_SYSFREQ_USER_AWE, APP_SYSFREQ_32K);
#endif
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE)
    awe_cp_accel_close();
#endif
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_stop("AWECore");
#endif
}

uint32_t awe_get_frame_bytes(void)
{
    return g_frame_bytes;
}

uint32_t awe_get_block_bytes(void)
{
    return g_block_bytes;
}

#ifdef HAL_CMD_FOR_AWE
extern int hal_cmd_set_tx_buf(void *buf, uint32_t len);
void awe_tuning_instance(const uint8_t *buf, uint32_t len)
{
    if (!g_awe_status)
        return;
    INT32 status;
    uint32_t i;

    for (i = 0; i < len; i++)
    {
        status = tuningDecodeByteUART(AWE_Packet_Buffer, buf[i]);

        if (status == COMPLETE_NEW_PACKET)
        {
            AWE_DEBUG(0, "[AWE] RX complete packet");
            // DUMP8("%02x ", (uint8_t *)AWE_Packet_Buffer, 32);

            int ret = awe_packetProcess(&g_AWEInstance);
            if (ret != 0) {
                TRACE(0, "[AWE] packetProcess ret = %d", ret);
            }

            static UINT8 awe_tx_buf[264 * 4];
            uint32_t awe_tx_len = 0;
            UINT8 ch;

            while (1)
            {
                status = tuningEncodeByteUART(AWE_Packet_Buffer_Reply, &ch);
                awe_tx_buf[awe_tx_len++] = ch;

                if (status == COMPLETE_NEW_PACKET)
                {
                    break;
                }
            }

            // DUMP8("%02x ", awe_tx_buf, awe_tx_len);

            hal_cmd_set_tx_buf(awe_tx_buf, awe_tx_len);
        }
        else if (status == COMPLETE_REPEATED_PACKET)
        {
            TRACE(0, "[AWE] repeated packet, resend reply");
        }
        else if (status < 0)
        {
            TRACE(0, "[AWE] bad packet (%d)", status);
        }
    }
}

static bool awe_cmd_match(const uint8_t *buf, uint32_t len)
{
    if (buf == NULL || len < 1) {
        return false;
    }
    return (buf[0] == 0x02);
}

static int awe_cmd_handler(uint8_t *buf, uint32_t len)
{
    awe_tuning_instance(buf, len);
    return 0;
}

static void awe_cmd_init(void)
{
    hal_cmd_register_router(awe_cmd_match, awe_cmd_handler);
}
#endif

/* somewhere in init code */
void awe_core_init(void)
{
#ifdef HAL_CMD_FOR_AWE
    awe_cmd_init();
#endif
}
