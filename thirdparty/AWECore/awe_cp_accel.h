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
#ifndef __AWE_CP_ACCEL_H__
#define __AWE_CP_ACCEL_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct _AWEInstance;

enum AWE_CP_ACCEL_STATE_T {
    AWE_CP_ACCEL_CLOSED = 0,
    AWE_CP_ACCEL_IDLE,
    AWE_CP_ACCEL_RUNNING,
};

enum AWE_CP_ACCEL_RESULT_T {
    AWE_CP_ACCEL_OK = 0,
    AWE_CP_ACCEL_E_PARAM = -1,
    AWE_CP_ACCEL_E_OPEN = -2,
    AWE_CP_ACCEL_E_TIMEOUT = -3,
    AWE_CP_ACCEL_E_BUSY = -4,
    AWE_CP_ACCEL_E_SEND = -5,
    AWE_CP_ACCEL_E_CLOSED = -6,
};

struct awe_cp_accel_stats {
    enum AWE_CP_ACCEL_STATE_T state;
    uint32_t ap_layout_mask;
    uint32_t cp_layout_mask;
    uint32_t cp_running_mask;
    uint32_t dispatch_count;
    uint32_t complete_count;
    uint32_t overrun_count;
    uint32_t send_error_count;
    uint32_t pump_error_count;
    uint32_t deferred_limit_count;
    uint32_t deferred_count;
    uint32_t max_cp_ticks;
};

int awe_cp_accel_open(struct _AWEInstance *instance,
                      uint32_t ap_layout_mask,
                      uint32_t cp_layout_mask);
void awe_cp_accel_close(void);
int awe_cp_accel_dispatch(uint32_t ready_mask);
void awe_cp_accel_note_overrun_if_running(void);
int awe_cp_accel_is_running(void);
void awe_cp_accel_get_stats(struct awe_cp_accel_stats *stats);

#ifdef __cplusplus
}
#endif

#endif
