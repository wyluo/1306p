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
#if defined(AWE_DUAL_CORE_LAYOUT_ENABLE) || defined(AWE_CP_ACCEL_HOST_TEST)
#if defined(AWE_CP_ACCEL_HOST_TEST)
#include "tests/fakes/awe_cp_accel_test_port.h"
#else
#include "AWECore.h"
#include "AWEInstance.h"
#include "cmsis.h"
#include "cp_accel.h"
#include "hal_timer.h"
#include "hal_trace.h"
#include "norflash_api.h"
#include "awe_user.h"
#endif

#include "awe_cp_accel.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>

#define AWE_CP_INIT_TIMEOUT_MS       200u
#define AWE_CP_INIT_POLL_US          100u
#define AWE_CP_DEFERRED_CALL_LIMIT   10u
#define AWE_CP_BUSY_RELOG_MS         500u

struct awe_cp_accel_control {
    volatile enum AWE_CP_ACCEL_STATE_T state;
    volatile uint32_t ap_layout_mask;
    volatile uint32_t cp_layout_mask;
    volatile uint32_t deferred_limit_count;
    volatile uint32_t cp_running_mask;
    volatile uint32_t dispatch_count;
    volatile uint32_t complete_count;
    volatile uint32_t overrun_count;
    volatile uint32_t send_error_count;
    volatile uint32_t pump_error_count;
    volatile uint32_t deferred_count;
    volatile uint32_t max_cp_ticks;
    volatile uint32_t dispatch_start_ticks;
    volatile bool busy_first_printed;
    volatile uint32_t busy_last_log_ticks;
    volatile bool cp_late_first_printed;
};

static AWEInstance *volatile g_awe_cp_instance;
static bool g_awe_cp_task_open;
static volatile bool g_aweuser_inited;
static uint32_t g_last_pump_error_log_count;
static uint32_t g_last_deferred_limit_log_count;
static struct awe_cp_accel_control g_awe_cp_control = {
    .state = AWE_CP_ACCEL_CLOSED,
};

/* Called from AP context only. Print every new occurrence immediately. */
static void awe_cp_accel_report_cp_errors(void)
{
    uint32_t count = g_awe_cp_control.pump_error_count;

    if (count != g_last_pump_error_log_count) {
        g_last_pump_error_log_count = count;
        TRACE(0, "[AWE_CP] PUMP_ERR n=%u d=%u c=%u", count,
              g_awe_cp_control.dispatch_count,
              g_awe_cp_control.complete_count);
    }

    count = g_awe_cp_control.deferred_limit_count;
    if (count != g_last_deferred_limit_log_count) {
        g_last_deferred_limit_log_count = count;
        TRACE(0, "[AWE_CP] DEFER_LIMIT n=%u d=%u c=%u", count,
              g_awe_cp_control.dispatch_count,
              g_awe_cp_control.complete_count);
    }
}

static CP_TEXT_SRAM_LOC unsigned int awe_cp_accel_main(uint8_t event)
{
    uint32_t start_ticks;
    uint32_t elapsed_ticks;
    uint32_t mask;
    enum AWE_CP_ACCEL_STATE_T state;
    AWEInstance *instance;

    if (event != CP_EVENT_AWE_PROCESSING) {
        return 0;
    }

#if !defined(AWE_CP_ACCEL_HOST_TEST)
    if (!g_aweuser_inited) {
        aweuser_init();
        g_aweuser_inited = true;
    }
#endif

    state = g_awe_cp_control.state;
    __DMB();
    instance = g_awe_cp_instance;
    __DMB();
    if (state != AWE_CP_ACCEL_RUNNING || instance == NULL) {
        return 0;
    }

    mask = g_awe_cp_control.cp_running_mask &
           g_awe_cp_control.cp_layout_mask;
    start_ticks = hal_sys_timer_get();

    for (uint32_t layout = 0; layout < 32u; layout++) {
        INT32 ret;

        if ((mask & (1u << layout)) == 0u) {
            continue;
        }

        ret = awe_audioPump(instance, layout);
        if (ret < 0) {
            g_awe_cp_control.pump_error_count++;
        } else if (ret > 0) {
            g_awe_cp_control.deferred_count++;
            for (uint32_t i = 0; i < AWE_CP_DEFERRED_CALL_LIMIT; i++) {
                ret = awe_deferredSetCall(instance);
                if (ret <= 0) {
                    break;
                }
            }
            if (ret > 0) {
                g_awe_cp_control.deferred_limit_count++;
            } else if (ret < 0) {
                g_awe_cp_control.pump_error_count++;
            }
        }
    }

    elapsed_ticks = hal_sys_timer_get() - start_ticks;
    if (elapsed_ticks > g_awe_cp_control.max_cp_ticks) {
        g_awe_cp_control.max_cp_ticks = elapsed_ticks;
    }

    g_awe_cp_control.complete_count++;
    g_awe_cp_control.cp_running_mask = 0;
    __DMB();
    g_awe_cp_control.state = AWE_CP_ACCEL_IDLE;
    __DMB();

    return 0;
}

static const struct cp_task_desc g_awe_cp_task_desc = {
    .cp_accel_state = CP_ACCEL_STATE_CLOSED,
    .cp_work_main = awe_cp_accel_main,
    .cp_evt_hdlr = NULL,
    .mcu_evt_hdlr = NULL,
    .mcu_sys_ctrl_hdlr = NULL,
};

static bool awe_cp_accel_masks_valid(const AWEInstance *instance,
                                     uint32_t ap_layout_mask,
                                     uint32_t cp_layout_mask)
{
    uint32_t valid_mask;

    if (instance == NULL || instance->numThreads == 0u ||
        instance->numThreads >= 32u || ap_layout_mask == 0u ||
        cp_layout_mask == 0u ||
        (ap_layout_mask & cp_layout_mask) != 0u) {
        return false;
    }

    valid_mask = (1u << instance->numThreads) - 1u;
    return ((ap_layout_mask | cp_layout_mask) & ~valid_mask) == 0u;
}

int awe_cp_accel_open(AWEInstance *instance,
                      uint32_t ap_layout_mask,
                      uint32_t cp_layout_mask)
{
    uint32_t start_ticks;
    int ret;

    __DMB();
    if (g_awe_cp_task_open) {
        return AWE_CP_ACCEL_E_OPEN;
    }

    if (!awe_cp_accel_masks_valid(instance, ap_layout_mask,
                                  cp_layout_mask)) {
        return AWE_CP_ACCEL_E_PARAM;
    }

    memset((void *)&g_awe_cp_control, 0, sizeof(g_awe_cp_control));
    g_last_pump_error_log_count = 0;
    g_last_deferred_limit_log_count = 0;
    g_awe_cp_control.state = AWE_CP_ACCEL_CLOSED;
    g_awe_cp_control.ap_layout_mask = ap_layout_mask;
    g_awe_cp_control.cp_layout_mask = cp_layout_mask;
    g_awe_cp_instance = instance;
    g_awe_cp_task_open = false;
    __DMB();

#if defined(AWE_CP_ACCEL_HOST_TEST)
    norflash_api_flush_disable(NORFLASH_API_USER_CP, 0, false);
#else
    norflash_api_flush_disable(NORFLASH_API_USER_CP,
                               (uint32_t)cp_accel_init_done, false);
#endif
    ret = cp_accel_open(CP_TASK_AWE, &g_awe_cp_task_desc);
    if (ret != 0) {
        norflash_api_flush_enable(NORFLASH_API_USER_CP);
        g_awe_cp_instance = NULL;
        return AWE_CP_ACCEL_E_OPEN;
    }
    g_awe_cp_task_open = true;

    start_ticks = hal_sys_timer_get();
    while (!cp_accel_init_done()) {
        if ((hal_sys_timer_get() - start_ticks) >=
            MS_TO_TICKS(AWE_CP_INIT_TIMEOUT_MS)) {
            cp_accel_close(CP_TASK_AWE);
            norflash_api_flush_enable(NORFLASH_API_USER_CP);
            g_awe_cp_task_open = false;
            g_awe_cp_instance = NULL;
            return AWE_CP_ACCEL_E_TIMEOUT;
        }
        hal_sys_timer_delay_us(AWE_CP_INIT_POLL_US);
    }
    norflash_api_flush_enable(NORFLASH_API_USER_CP);

    g_awe_cp_control.state = AWE_CP_ACCEL_IDLE;
    __DMB();
    return AWE_CP_ACCEL_OK;
}

void awe_cp_accel_close(void)
{
    if (g_awe_cp_task_open) {
        uint32_t wait_start = hal_sys_timer_get();
        enum AWE_CP_ACCEL_STATE_T st;

        /* Wait for CP to leave RUNNING so it cannot deref a torn-down
         * instance during close. */
        do {
            st = g_awe_cp_control.state;
            __DMB();
            if (st != AWE_CP_ACCEL_RUNNING || g_awe_cp_instance == NULL) {
                break;
            }
            hal_sys_timer_delay_us(AWE_CP_INIT_POLL_US);
        } while ((hal_sys_timer_get() - wait_start) <
                 MS_TO_TICKS(AWE_CP_INIT_TIMEOUT_MS));

        cp_accel_close(CP_TASK_AWE);
    }

    g_awe_cp_task_open = false;
    g_awe_cp_instance = NULL;
    g_awe_cp_control.cp_running_mask = 0;
    __DMB();
    g_awe_cp_control.state = AWE_CP_ACCEL_CLOSED;
    __DMB();
    g_aweuser_inited = false;
}

int awe_cp_accel_dispatch(uint32_t ready_mask)
{
    uint32_t mask;
    enum AWE_CP_ACCEL_STATE_T state;
    int ret;

    awe_cp_accel_report_cp_errors();

    state = g_awe_cp_control.state;
    __DMB();
    if (state == AWE_CP_ACCEL_CLOSED) {
        return AWE_CP_ACCEL_E_CLOSED;
    }
    if (state != AWE_CP_ACCEL_IDLE) {
        g_awe_cp_control.overrun_count++;
        uint32_t now = hal_sys_timer_get();
        uint32_t age_us = TICKS_TO_US(now - g_awe_cp_control.dispatch_start_ticks);
        bool do_log = !g_awe_cp_control.busy_first_printed ||
                      TICKS_TO_US(now - g_awe_cp_control.busy_last_log_ticks) >
                          AWE_CP_BUSY_RELOG_MS * 1000;
        if (do_log) {
            g_awe_cp_control.busy_first_printed = true;
            g_awe_cp_control.busy_last_log_ticks = now;
            TRACE(0, "[AWE_CP] BUSY n=%u age_us=%u run=0x%x d=%u c=%u",
                  g_awe_cp_control.overrun_count, age_us,
                  g_awe_cp_control.cp_running_mask,
                  g_awe_cp_control.dispatch_count,
                  g_awe_cp_control.complete_count);
        }
        return AWE_CP_ACCEL_E_BUSY;
    }

    mask = ready_mask & g_awe_cp_control.cp_layout_mask;
    if (mask == 0u) {
        return AWE_CP_ACCEL_E_PARAM;
    }

    g_awe_cp_control.cp_running_mask = mask;
    g_awe_cp_control.dispatch_count++;
    g_awe_cp_control.dispatch_start_ticks = hal_sys_timer_get();
    __DMB();
    g_awe_cp_control.state = AWE_CP_ACCEL_RUNNING;
    __DMB();

    ret = cp_accel_send_event_mcu2cp(
        CP_BUILD_ID(CP_TASK_AWE, CP_EVENT_AWE_PROCESSING));
    if (ret != 0) {
        g_awe_cp_control.send_error_count++;

        TRACE(0, "[AWE_CP] SEND_FAIL n=%u ret=%d d=%u c=%u",
              g_awe_cp_control.send_error_count,
              ret, g_awe_cp_control.dispatch_count,
              g_awe_cp_control.complete_count);
        g_awe_cp_control.cp_running_mask = 0;
        __DMB();
        g_awe_cp_control.state = AWE_CP_ACCEL_IDLE;
        __DMB();
        return AWE_CP_ACCEL_E_SEND;
    }

    return AWE_CP_ACCEL_OK;
}

void awe_cp_accel_note_overrun_if_running(void)
{
    enum AWE_CP_ACCEL_STATE_T state = g_awe_cp_control.state;

    __DMB();
    if (state == AWE_CP_ACCEL_RUNNING) {
        g_awe_cp_control.overrun_count++;
        if (!g_awe_cp_control.cp_late_first_printed) {
            g_awe_cp_control.cp_late_first_printed = true;
            TRACE(0, "[AWE_CP] CP_LATE n=%u age_us=%u run=0x%x d=%u c=%u",
                  g_awe_cp_control.overrun_count,
                  TICKS_TO_US(hal_sys_timer_get() -
                              g_awe_cp_control.dispatch_start_ticks),
                  g_awe_cp_control.cp_running_mask,
                  g_awe_cp_control.dispatch_count,
                  g_awe_cp_control.complete_count);
        }
    }
}

int awe_cp_accel_is_running(void)
{
    enum AWE_CP_ACCEL_STATE_T state = g_awe_cp_control.state;

    __DMB();
    return state == AWE_CP_ACCEL_RUNNING;
}

void awe_cp_accel_get_stats(struct awe_cp_accel_stats *stats)
{
    enum AWE_CP_ACCEL_STATE_T state;

    if (stats == NULL) {
        return;
    }

    state = g_awe_cp_control.state;
    __DMB();
    stats->state = state;
    stats->ap_layout_mask = g_awe_cp_control.ap_layout_mask;
    stats->cp_layout_mask = g_awe_cp_control.cp_layout_mask;
    stats->cp_running_mask = g_awe_cp_control.cp_running_mask;
    stats->dispatch_count = g_awe_cp_control.dispatch_count;
    stats->complete_count = g_awe_cp_control.complete_count;
    stats->deferred_limit_count = g_awe_cp_control.deferred_limit_count;
    stats->overrun_count = g_awe_cp_control.overrun_count;
    stats->send_error_count = g_awe_cp_control.send_error_count;
    stats->pump_error_count = g_awe_cp_control.pump_error_count;
    stats->deferred_count = g_awe_cp_control.deferred_count;
    stats->max_cp_ticks = g_awe_cp_control.max_cp_ticks;
    __DMB();
}

#endif
