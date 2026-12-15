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
#include "app_mcpp_algo.h"
#include "plat_types.h"
#include "hal_trace.h"
#include "string.h"
#include "hal_timer.h"
#include "speech_cfg.h"
#include "stream_mcps.h"
#include "app_utils.h"

static APP_MCPP_STREAM_PCM_INFO_T g_capture_cfg = {0};
static APP_MCPP_STREAM_PCM_INFO_T g_playback_cfg = {0};

#if defined(CALC_MIPS_CNT_THD_MS)
MCPP_DATA_LOC const static char g_cap_mcps_name[] = "CALL_TX";
MCPP_DATA_LOC const static char g_play_mcps_name[] = "CALL_RX";
#endif

#define SPEECH_HEAP_BUF_SIZE          (1024 * 50)

SpeechNs4State *ns4_st = NULL;
Ec2FloatState *ec2float_st = NULL;

// #define SPEECH_TX_NS
// #define SPEECH_TX_AEC

/***************************common***************************/
static uint8_t g_call_inited = 0;
static uint8_t *g_call_heap_buffer = NULL;

static void off_bth_syspool_speech_callback(void)
{
    TRACE(0, "[%s]", __func__);
    g_call_heap_buffer = NULL;
}

static void algo_process_call_init(void)
{
    off_bth_syspool_init(SYSPOOL_USER_SPEECH, off_bth_syspool_speech_callback);
    if (g_call_heap_buffer == NULL) {
        off_bth_syspool_get_buff(&g_call_heap_buffer, SPEECH_HEAP_BUF_SIZE);
    }
    speech_heap_init(g_call_heap_buffer, SPEECH_HEAP_BUF_SIZE);
}

static void algo_process_call_deinit(void)
{
    uint32_t total = 0, used = 0, max_used = 0;
    speech_memory_info(&total, &used, &max_used);
    TRACE(4, "[%s] total=%d, used=%d, max_used=%d.", __func__, total, used, max_used);
    // ASSERT(used == 0, "[%s] used != 0", __func__);
    off_bth_syspool_deinit(SYSPOOL_USER_SPEECH);
}

/***************************capture***************************/

int32_t algo_process_call_capture_open(APP_MCPP_STREAM_PCM_INFO_T *cfg)
{
    g_capture_cfg = *cfg;
    TRACE(4, "[%s] sample_rate=%d, frame_len=%d, mic_num=%d, mode=%d", __func__, \
                                        g_capture_cfg.in.sample_rate, \
                                        g_capture_cfg.in.algo_frame_len, \
                                        g_capture_cfg.in.channel_num, \
                                        g_capture_cfg.params[SCO_MODE]);

#ifdef RTOS
    app_sysfreq_req(APP_SYSFREQ_USER_SPEECH_ALGO, APP_SYSFREQ_104M);
#else
    hal_sysfreq_req(HAL_SYSFREQ_USER_APP_5, HAL_CMU_FREQ_104M);
#endif

    if (g_call_inited == 0) {
        algo_process_call_init();
    }
    g_call_inited += 1;
#ifdef SPEECH_TX_NS
    const SpeechNs4Config ns4_cfg = {
        /*.bypass =*/ 0,
        /*.mode =*/ -18,
    };
#endif

#ifdef SPEECH_TX_AEC
    const Ec2FloatConfig config = {
        /*.bypass =*/ 0,
        /*.hpf_enabled =*/ 0,
        /*.af_enabled =*/ 1,
        /*.adprop_enabled =*/ 0,
        /*.varistep_enabled =*/ 0,
        /*.nlp_enabled =*/ 1,
        /*.clip_enabled =*/ 0,
        /*.stsupp_enabled =*/ 0,
        /*.hfsupp_enabled =*/ 0,
        /*.constrain_enabled =*/ 0,
        /*.ns_enabled =*/ 0,
        /*.cng_enabled =*/ 0,
        /*.blocks =*/ 6,
        /*.delay =*/ 0,
        /*.gamma =*/ 0.9,
        /*.echo_band_start =*/ 300,
        /*.echo_band_end =*/ 1800,
        /*.min_ovrd =*/ 2,
        /*.target_supp =*/ -40,
        /*.highfre_band_start =*/ 4000,
        /*.highfre_supp   =   */ 8.f,
        /*.noise_supp =*/ -15,
        /*.cng_type =*/ 1,
        /*.cng_level =*/ -60,
        /*.clip_threshold =*/ -20.f,
        /*.banks =*/ 64,
    };
#endif

    POSSIBLY_UNUSED int fs = g_capture_cfg.in.sample_rate;
    POSSIBLY_UNUSED int frame_size = g_capture_cfg.in.algo_frame_len;

    MCPP_TRACE(1,"Gary test!!");
#ifdef SPEECH_TX_NS
    ns4_st = speech_ns4_create(fs, frame_size, &ns4_cfg);
#endif
#ifdef SPEECH_TX_AEC
    ec2float_st = ec2float_create(fs, frame_size, 0, &config);
#endif

#if defined(CALC_MIPS_CNT_THD_MS)
    float frame_ms = (float)(g_capture_cfg.in.algo_frame_len * 1000) / g_capture_cfg.in.sample_rate;
    stream_mcps_start(g_cap_mcps_name, SYSFREQ_VALUE_FOR_CALC_MCPS, frame_ms, CALC_MIPS_CNT_THD_MS);
    TRACE(4, "[%s] sample rate=%d, frams us=%d, cnt_ms=%d", __func__,
                        g_capture_cfg.in.sample_rate, (int)(frame_ms * 1000), CALC_MIPS_CNT_THD_MS);
#endif
    return 0;
}

int32_t algo_process_call_capture_close(void)
{
    TRACE(1, "[%s]: release tx speech algo memory start", __func__);

    // Add capture algo close func

#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_stop(g_cap_mcps_name);
#endif

    g_call_inited -= 1;
    if (g_call_inited == 0) {
        algo_process_call_deinit();
    }

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_capture_set_cfg(uint8_t *cfg, uint32_t len)
{
    ASSERT(cfg != NULL, "[%s] cfg is NULL", __func__);

    // Set your algo config or tuning algo config

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_capture_ctl(uint32_t ctl, uint8_t *ptr, uint32_t ptr_len)
{
    ASSERT(ptr != NULL, "[%s] ptr is NULL", __func__);

    // Ctrl your algo params or return algo params

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_capture_process(uint8_t *in, uint8_t *out, uint32_t frame_len)
{
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_pre(g_cap_mcps_name);
#endif

    if (g_capture_cfg.in.sample_bytes == sizeof(int16_t)){
        int16_t *pcm_in = (int16_t *)in;
        int16_t *pcm_out = (int16_t *)out;
#if 1
        POSSIBLY_UNUSED int16_t *pcm_buf = pcm_in;
        POSSIBLY_UNUSED int16_t *ref_buf = &pcm_in[frame_len];

#ifdef SPEECH_TX_AEC
        ec2float_process(ec2float_st, pcm_buf, ref_buf, frame_len, pcm_buf);
#endif
#ifdef SPEECH_TX_NS
        speech_ns4_process(ns4_st, pcm_buf, frame_len);
#endif

        for(uint32_t i = 0; i < frame_len; i++) {
            pcm_out[i] = pcm_buf[i];
        }
#else
        uint16_t channel_num = 0;
        for (uint32_t i = 0; i < frame_len; i++) {
            pcm_out[i] = pcm_in[channel_num * frame_len + i];
        }
#endif
    } else if (g_capture_cfg.in.sample_bytes == sizeof(int32_t)){
        int32_t *pcm_in = (int32_t *)in;
        int32_t *pcm_out = (int32_t *)out;
#if 0
        // Add your 24bit algo process
#else
        uint16_t channel_num = 0;
        for (uint32_t i = 0; i < frame_len; i++) {
            pcm_out[i] = pcm_in[channel_num * frame_len + i];
        }
#endif
    }
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_post(g_cap_mcps_name);
#endif
    return 0;
}

/***************************playback***************************/

int32_t algo_process_call_playback_open(APP_MCPP_STREAM_PCM_INFO_T *cfg)
{
    g_playback_cfg = *cfg;
    TRACE(4, "[%s] sample_rate=%d, frame_len=%d, mic_num=%d", __func__, \
                                        g_playback_cfg.in.sample_rate, \
                                        g_playback_cfg.in.algo_frame_len, \
                                        g_playback_cfg.in.channel_num);

    POSSIBLY_UNUSED int fs = g_playback_cfg.in.sample_rate;
    POSSIBLY_UNUSED int frame_size = g_playback_cfg.in.algo_frame_len;

    if (g_call_inited == 0) {
        algo_process_call_init();
    }
    g_call_inited += 1;

    // Add playback algo open func

#if defined(CALC_MIPS_CNT_THD_MS)
    float frame_ms = (float)(g_playback_cfg.in.algo_frame_len * 1000) / g_playback_cfg.in.sample_rate;
    stream_mcps_start(g_play_mcps_name, SYSFREQ_VALUE_FOR_CALC_MCPS, frame_ms, CALC_MIPS_CNT_THD_MS);
    TRACE(4, "[%s] sample rate=%d, frams us=%d, cnt_ms=%d", __func__,
                        g_playback_cfg.in.sample_rate, (int)(frame_ms * 1000), CALC_MIPS_CNT_THD_MS);
#endif
    return 0;
}

int32_t algo_process_call_playback_close(void)
{
    TRACE(1, "[%s]: release rx speech algo memory start", __func__);

    // Add playback algo close func
    TRACE(1, "[%s]: release rx speech algo memory end", __func__);
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_stop(g_play_mcps_name);
#endif

    g_call_inited -= 1;
    if (g_call_inited == 0) {
        algo_process_call_deinit();
    }

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_playback_set_cfg(uint8_t *cfg, uint32_t len)
{
    ASSERT(cfg != NULL, "[%s] cfg is NULL", __func__);

    // Set your algo config or tuning algo config

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_playback_ctl(uint32_t ctl, uint8_t *ptr, uint32_t ptr_len)
{
    ASSERT(ptr != NULL, "[%s] cfg is NULL", __func__);

    // Ctrl your algo params or return algo params

    return 0;
}

MCPP_TEXT_LOC
int32_t algo_process_call_playback_process(uint8_t *in, uint8_t *out, uint32_t frame_len)
{
#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_pre(g_play_mcps_name);
#endif

    if (g_playback_cfg.in.sample_bytes == sizeof(int16_t)){
        int16_t *pcm_in = (int16_t *)in;
        int16_t *pcm_out = (int16_t *)out;
#if 0
        // Add your 16bit algo process
#else
        for (uint32_t i = 0; i < frame_len; i++) {
            pcm_out[i] = pcm_in[i];
        }
#endif
    } else if (g_playback_cfg.in.sample_bytes == sizeof(int32_t)){
        int32_t *pcm_in = (int32_t *)in;
        int32_t *pcm_out = (int32_t *)out;
#if 0
        // Add your 24bit algo process
#else
        for (uint32_t i = 0; i < frame_len; i++) {
            pcm_out[i] = pcm_in[i];
        }
#endif
    }

#if defined(CALC_MIPS_CNT_THD_MS)
    stream_mcps_run_post(g_play_mcps_name);
#endif
    return 0;
}

MCPP_DATA_LOC
const algo_process_stream_t algo_process_call_capture = {
    .open    = algo_process_call_capture_open,
    .close   = algo_process_call_capture_close,
    .set_cfg = algo_process_call_capture_set_cfg,
    .ctl     = algo_process_call_capture_ctl,
    .process = algo_process_call_capture_process,
};

MCPP_DATA_LOC
const algo_process_stream_t algo_process_call_playback = {
    .open    = algo_process_call_playback_open,
    .close   = algo_process_call_playback_close,
    .set_cfg = algo_process_call_playback_set_cfg,
    .ctl     = algo_process_call_playback_ctl,
    .process = algo_process_call_playback_process,
};

APP_MCPP_ALGO_REGISTER("Call_Capture", algo_process_call_capture)
APP_MCPP_ALGO_REGISTER("Call_Playback", algo_process_call_playback)
