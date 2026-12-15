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
#if defined(AUDIO_ALGO_CP_ACCEL)

#include "audio_process_cfg.h"
#include "audio_process_cp.h"

#if !(AUDIO_ALGO_CP_POST_ENABLED)

bool audio_process_cp_is_enabled(void)
{
    return false;
}

#else

#include "cp_accel.h"

#include <string.h>

#include "hal_timer.h"
#include "hal_trace.h"
#include "norflash_api.h"

#ifndef AUDIO_PROCESS_CP_IS_ALIGNED
#define AUDIO_PROCESS_CP_IS_ALIGNED(ptr) \
    ((((uintptr_t)(ptr)) & (sizeof(uint32_t) - 1)) == 0)
#endif

#define AUDIO_PROCESS_CP_WAIT_TIMEOUT_US    (10)
#define AUDIO_PROCESS_CP_WAIT_WARN_CNT      (100000)
#define AUDIO_PROCESS_CP_WAIT_MAX_CNT       (300000)

enum CP_AUDIO_PROCESS_STATE_T {
    CP_AUDIO_PROCESS_STATE_NONE = 0,
    CP_AUDIO_PROCESS_STATE_IDLE,
    CP_AUDIO_PROCESS_STATE_WORKING,
};

#define AUDIO_PROCESS_CHANNEL_NUM_MONO      1U
#define AUDIO_PROCESS_CHANNEL_NUM_STEREO    2U

static volatile enum CP_AUDIO_PROCESS_STATE_T g_audio_cp_state = CP_AUDIO_PROCESS_STATE_NONE;
static uint8_t *g_audio_cp_in_buf;
static uint8_t *g_audio_cp_out_buf;
static uint32_t g_audio_cp_buf_len_max;
static uint32_t g_audio_cp_in_len;
static uint32_t g_audio_cp_out_len;
static int g_audio_cp_require_cnt;
static int g_audio_cp_run_cnt;
static uint32_t g_audio_cp_ch;
static uint32_t g_audio_cp_sample_bits;
static uint32_t g_audio_cp_sample_bytes;

#ifndef AUDIO_PROCESS_CP_HB_INTERVAL_FRAMES
#define AUDIO_PROCESS_CP_HB_INTERVAL_FRAMES     (200)
#endif

#if (AUDIO_PROCESS_CP_BUF_MODE == AUDIO_PROCESS_CP_BUF_MODE_STATIC)
static AUDIO_PROCESS_BSS_LOC uint32_t
    g_audio_cp_in_static_buf[AUDIO_PROCESS_CP_STATIC_BUF_BYTES_MAX / sizeof(uint32_t)];
static AUDIO_PROCESS_BSS_LOC uint32_t
    g_audio_cp_out_static_buf[AUDIO_PROCESS_CP_STATIC_BUF_BYTES_MAX / sizeof(uint32_t)];
#endif

static int audio_process_cp_buf_setup(uint32_t req_len)
{
#if (AUDIO_PROCESS_CP_BUF_MODE == AUDIO_PROCESS_CP_BUF_MODE_HEAP)
    uint8_t *new_in_buf = NULL;
    uint8_t *new_out_buf = NULL;
#endif

    AUDIO_PROCESS_CP_DEBUG_TRACE(1, "buf_setup req=%u cur=%u mode=%u",
                                 req_len, g_audio_cp_buf_len_max,
                                 AUDIO_PROCESS_CP_BUF_MODE);
    ASSERT(req_len > 0, "cp buf_setup req_len=0");

#if (AUDIO_PROCESS_CP_BUF_MODE == AUDIO_PROCESS_CP_BUF_MODE_STATIC)
    ASSERT(req_len <= AUDIO_PROCESS_CP_FRAME_LEN_MAX,
           "cp buf req_len(%u) > max(%u)", req_len, AUDIO_PROCESS_CP_FRAME_LEN_MAX);

    g_audio_cp_in_buf = (uint8_t *)g_audio_cp_in_static_buf;
    g_audio_cp_out_buf = (uint8_t *)g_audio_cp_out_static_buf;
    g_audio_cp_buf_len_max = sizeof(g_audio_cp_in_static_buf);
    memset(g_audio_cp_in_buf, 0, g_audio_cp_buf_len_max);
    memset(g_audio_cp_out_buf, 0, g_audio_cp_buf_len_max);
#elif (AUDIO_PROCESS_CP_BUF_MODE == AUDIO_PROCESS_CP_BUF_MODE_HEAP)
    if (g_audio_cp_buf_len_max >= req_len && g_audio_cp_in_buf && g_audio_cp_out_buf) {
        memset(g_audio_cp_in_buf, 0, g_audio_cp_buf_len_max);
        memset(g_audio_cp_out_buf, 0, g_audio_cp_buf_len_max);
        return 0;
    }

    new_in_buf = (uint8_t *)audio_malloc(req_len);
    new_out_buf = (uint8_t *)audio_malloc(req_len);
    if (!new_in_buf || !new_out_buf) {
        if (new_in_buf) {
            audio_free(new_in_buf);
        }
        if (new_out_buf) {
            audio_free(new_out_buf);
        }
        ASSERT(0, "alloc cp buf failed len=%u", req_len);
    }

    ASSERT(AUDIO_PROCESS_CP_IS_ALIGNED(new_in_buf) &&
           AUDIO_PROCESS_CP_IS_ALIGNED(new_out_buf),
           "cp heap buf not aligned in=%p out=%p", new_in_buf, new_out_buf);

    memset(new_in_buf, 0, req_len);
    memset(new_out_buf, 0, req_len);

    if (g_audio_cp_in_buf) {
        audio_free(g_audio_cp_in_buf);
    }
    if (g_audio_cp_out_buf) {
        audio_free(g_audio_cp_out_buf);
    }

    g_audio_cp_in_buf = new_in_buf;
    g_audio_cp_out_buf = new_out_buf;
    g_audio_cp_buf_len_max = req_len;
#else
#error "Invalid AUDIO_PROCESS_CP_BUF_MODE"
#endif

    return 0;
}

static uint32_t audio_process_cp_get_stage_len(uint32_t frame_len, uint32_t sw_ch_num, uint32_t hw_ch_num)
{
    if (sw_ch_num == hw_ch_num) {
        return frame_len;
    }

    if (sw_ch_num == AUDIO_PROCESS_CHANNEL_NUM_MONO &&
        hw_ch_num == AUDIO_PROCESS_CHANNEL_NUM_STEREO) {
        ASSERT((frame_len % 2) == 0,
               "frame_len(%u) not even hw=%u sw=%u", frame_len, hw_ch_num, sw_ch_num);
        return frame_len / 2;
    }

    ASSERT(0, "invalid sw_ch=%u hw_ch=%u", sw_ch_num, hw_ch_num);

    return frame_len;
}

uint32_t audio_process_cp_get_buffer_size(uint32_t frame_len, uint32_t sw_ch_num, uint32_t hw_ch_num)
{
    return audio_process_cp_get_stage_len(frame_len, sw_ch_num, hw_ch_num);
}

uint32_t audio_process_cp_get_mem_size(uint32_t frame_len, uint32_t sw_ch_num, uint32_t hw_ch_num)
{
    return audio_process_cp_get_buffer_size(frame_len, sw_ch_num, hw_ch_num) * 2;
}

static void audio_process_cp_buf_release(void)
{
#if (AUDIO_PROCESS_CP_BUF_MODE == AUDIO_PROCESS_CP_BUF_MODE_HEAP)
    if (g_audio_cp_in_buf) {
        audio_free(g_audio_cp_in_buf);
    }
    if (g_audio_cp_out_buf) {
        audio_free(g_audio_cp_out_buf);
    }
#endif

    g_audio_cp_in_buf = NULL;
    g_audio_cp_out_buf = NULL;
    g_audio_cp_buf_len_max = 0;
}

bool audio_process_cp_is_enabled(void)
{
    return (g_audio_cp_state != CP_AUDIO_PROCESS_STATE_NONE);
}

uint32_t audio_process_cp_get_frame_index(void)
{
    return (uint32_t)g_audio_cp_require_cnt;
}

int audio_process_cp_process(uint8_t *buf, uint32_t *len)
{
    uint32_t wait_cnt = 0;
    uint32_t in_len = *len;

    while (g_audio_cp_state == CP_AUDIO_PROCESS_STATE_WORKING) {
        hal_sys_timer_delay_us(AUDIO_PROCESS_CP_WAIT_TIMEOUT_US);

        if (++wait_cnt > AUDIO_PROCESS_CP_WAIT_MAX_CNT) {
            ASSERT(0, "audio cp hung state=%d req=%d run=%d in=%u out=%u",
                   g_audio_cp_state, g_audio_cp_require_cnt, g_audio_cp_run_cnt,
                   g_audio_cp_in_len, g_audio_cp_out_len);
        }
        if (wait_cnt == AUDIO_PROCESS_CP_WAIT_WARN_CNT) {
            AUDIO_PROCESS_CP_TRACE(1, "cp busy wait %u us req=%d run=%d",
                                   wait_cnt * AUDIO_PROCESS_CP_WAIT_TIMEOUT_US,
                                   g_audio_cp_require_cnt, g_audio_cp_run_cnt);
        }
    }

    if (g_audio_cp_state == CP_AUDIO_PROCESS_STATE_IDLE) {
        if (in_len > g_audio_cp_buf_len_max) {
            AUDIO_PROCESS_CP_TRACE(1, "grow cp buf %u->%u", g_audio_cp_buf_len_max, in_len);
            audio_process_cp_buf_setup(in_len);
        }

        ASSERT(g_audio_cp_in_buf && g_audio_cp_out_buf, "cp buf invalid cap=%u", g_audio_cp_buf_len_max);

        memcpy(g_audio_cp_in_buf, buf, in_len);

        if (g_audio_cp_out_len) {
            memcpy(buf, g_audio_cp_out_buf, g_audio_cp_out_len);
        }
        *len = g_audio_cp_out_len;

        g_audio_cp_in_len = in_len;

        g_audio_cp_require_cnt++;
        AUDIO_PROCESS_CP_DEBUG_TRACE(3, "ap_to_cp submit in=%u(%ufrm x%uch b%u) req=%d",
                                     in_len, in_len / g_audio_cp_sample_bytes / g_audio_cp_ch,
                                     g_audio_cp_ch, g_audio_cp_sample_bits,
                                     g_audio_cp_require_cnt);
        if ((g_audio_cp_require_cnt % AUDIO_PROCESS_CP_HB_INTERVAL_FRAMES) == 0) {
            AUDIO_PROCESS_CP_TRACE(1, "hb ap_to_cp req=%d run=%d backlog=%d in=%u(%ufrm x%uch b%u)",
                                   g_audio_cp_require_cnt, g_audio_cp_run_cnt,
                                   g_audio_cp_require_cnt - g_audio_cp_run_cnt, in_len,
                                   in_len / g_audio_cp_sample_bytes / g_audio_cp_ch,
                                   g_audio_cp_ch, g_audio_cp_sample_bits);
        }
        g_audio_cp_state = CP_AUDIO_PROCESS_STATE_WORKING;
        cp_accel_send_event_mcu2cp(CP_BUILD_ID(CP_TASK_A2DP_AUDIO_PROCESS, CP_EVENT_A2DP_AUDIO_PROCESSING));
    } else {
        AUDIO_PROCESS_CP_TRACE(1, "ERROR: state=%d", g_audio_cp_state);
    }

    return 0;
}

AUDIO_PROCESS_CP_CODE_LOC
static unsigned int audio_process_cp_main(uint8_t event)
{
    uint32_t input_len = g_audio_cp_in_len;

    (void)event;

    AUDIO_PROCESS_CP_DEBUG_TRACE(2, "cp_from_ap recv run=%d in=%u(%ufrm x%uch b%u) req=%d",
                                g_audio_cp_run_cnt, g_audio_cp_in_len,
                                g_audio_cp_in_len / g_audio_cp_sample_bytes / g_audio_cp_ch,
                                g_audio_cp_ch, g_audio_cp_sample_bits,
                                g_audio_cp_require_cnt);
    audio_process_cp_algo(g_audio_cp_in_buf, &g_audio_cp_in_len);

    ASSERT(g_audio_cp_in_len == input_len,
           "cp stage changes len in=%u out=%u", input_len, g_audio_cp_in_len);
    ASSERT(g_audio_cp_in_len <= g_audio_cp_buf_len_max,
           "output len(%u) > cp buf cap(%u)", g_audio_cp_in_len, g_audio_cp_buf_len_max);

    memcpy(g_audio_cp_out_buf, g_audio_cp_in_buf, g_audio_cp_in_len);
    g_audio_cp_out_len = g_audio_cp_in_len;

    g_audio_cp_run_cnt++;
    if ((g_audio_cp_run_cnt % AUDIO_PROCESS_CP_HB_INTERVAL_FRAMES) == 0) {
        AUDIO_PROCESS_CP_TRACE(1, "hb cp run=%d req=%d backlog=%d in=%u(%ufrm x%uch b%u) -> out=%u(%ufrm x%uch b%u)",
                               g_audio_cp_run_cnt, g_audio_cp_require_cnt,
                               g_audio_cp_require_cnt - g_audio_cp_run_cnt,
                               input_len,
                               input_len / g_audio_cp_sample_bytes / g_audio_cp_ch,
                               g_audio_cp_ch, g_audio_cp_sample_bits,
                               g_audio_cp_out_len,
                               g_audio_cp_out_len / g_audio_cp_sample_bytes / g_audio_cp_ch,
                               g_audio_cp_ch, g_audio_cp_sample_bits);
    }
    AUDIO_PROCESS_CP_DEBUG_TRACE(2, "cp_to_ap done run=%d out=%u req=%d",
                                 g_audio_cp_run_cnt,
                                 g_audio_cp_out_len, g_audio_cp_require_cnt);
    g_audio_cp_state = CP_AUDIO_PROCESS_STATE_IDLE;

    return 0;
}

static const struct cp_task_desc task_desc_audio_process = {
    .cp_accel_state = CP_ACCEL_STATE_CLOSED,
    .cp_work_main = audio_process_cp_main,
    .cp_evt_hdlr = NULL,
    .mcu_evt_hdlr = NULL,
    .mcu_sys_ctrl_hdlr = NULL,
};

int audio_process_cp_open(uint32_t sample_rate, uint32_t sample_bits,
                          uint32_t sw_ch_num, uint32_t hw_ch_num,
                          int32_t frame_size, void *eq_buf, uint32_t len)
{
    uint32_t cnt = 0;
    uint32_t stage_len;

    (void)sample_rate;
    (void)sample_bits;
    (void)frame_size;
    (void)eq_buf;

    stage_len = audio_process_cp_get_buffer_size(len, sw_ch_num, hw_ch_num);

    AUDIO_PROCESS_CP_TRACE(1, "open len=%u", len);
    AUDIO_PROCESS_CP_DEBUG_TRACE(2,
        "open rate=%u bits=%u sw=%u hw=%u frame=%d stage=%u",
        sample_rate, sample_bits, sw_ch_num, hw_ch_num,
        frame_size, stage_len);

    g_audio_cp_require_cnt = 0;
    g_audio_cp_run_cnt = 0;
    g_audio_cp_ch = sw_ch_num;
    g_audio_cp_sample_bits = sample_bits;
    g_audio_cp_sample_bytes = (sample_bits > 16) ? 4 : 2;

    norflash_api_flush_disable(NORFLASH_API_USER_CP, (uint32_t)cp_accel_init_done, false);
    cp_accel_open(CP_TASK_A2DP_AUDIO_PROCESS, &task_desc_audio_process);

    while (cp_accel_init_done() == false) {
        hal_sys_timer_delay_us(100);
        cnt++;
        if ((cnt % 10) == 0) {
            if (cnt >= 10 * 200) {
                ASSERT(0, "audio cp init timeout");
            } else {
                AUDIO_PROCESS_CP_TRACE(1, "wait cp init...%u ms", cnt / 10);
            }
        }
    }
    norflash_api_flush_enable(NORFLASH_API_USER_CP);

    audio_process_cp_buf_setup(stage_len);
    g_audio_cp_in_len = 0;
    g_audio_cp_out_len = 0;
    g_audio_cp_state = CP_AUDIO_PROCESS_STATE_IDLE;
    AUDIO_PROCESS_CP_TRACE(1, "cp ready mode=%u frame=%u stage=%u cap=%u mem=%u",
                           AUDIO_PROCESS_CP_BUF_MODE, len, stage_len, g_audio_cp_buf_len_max,
                           audio_process_cp_get_mem_size(len, sw_ch_num, hw_ch_num));

    return 0;
}

int audio_process_cp_close(void)
{
    AUDIO_PROCESS_CP_DEBUG_TRACE(2,
        "close req=%d run=%d cap=%u",
        g_audio_cp_require_cnt, g_audio_cp_run_cnt,
        g_audio_cp_buf_len_max);
    cp_accel_close(CP_TASK_A2DP_AUDIO_PROCESS);
    audio_process_cp_buf_release();
    g_audio_cp_in_len = 0;
    g_audio_cp_out_len = 0;
    g_audio_cp_state = CP_AUDIO_PROCESS_STATE_NONE;
    AUDIO_PROCESS_CP_TRACE(1, "cp closed");

    return 0;
}

#endif /* AUDIO_ALGO_CP_POST_ENABLED */

#endif /* AUDIO_ALGO_CP_ACCEL */
