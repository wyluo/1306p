/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#pragma once

#include "bt_common_define.h"

#ifdef __cplusplus
extern "C" {
#endif

#define UPDATE_ACTIVE_MODE_FOR_ALL_LINKS BT_DEVICE_NUM

typedef enum
{
    BT_ACTIVE_MODE_KEEP_USER_A2DP_STREAMING,    // always in active mode during a2dp streaming
    BT_ACTIVE_MODE_KEEP_USER_SCO_STREAMING,     // always in active mode during sco streaming
    BT_ACTIVE_MODE_KEEP_USER_CIS_STREAMING,     // always in active mode during cis streaming
    BT_ACTIVE_MODE_KEEP_USER_BIS_STREAMING,     // always in active mode during bis streaming
    BT_ACTIVE_MODE_KEEP_USER_AI_VOICE_STREAM,   // always in active mode during OTA
    BT_ACTIVE_MODE_KEEP_USER_OTA,               // stay in active mode for 15 seconds after role switch
    BT_ACTIVE_MODE_KEEP_USER_ROLE_SWITCH,       // stay in active mode during synchronous voice prompt playing
    BT_ACTIVE_MODE_KEEP_USER_SYNC_VOICE_PROMPT, // always in active mode during phone call
    BT_ACTIVE_MODE_KEEP_USER_SPP,               // stay in active mode for speed
} BT_ACTIVE_MODE_KEEP_USER_T;

void app_bt_active_mode_manager_init(void);

void app_bt_pm_coordinator_event_handler(const btif_event_t *event);

void app_bt_active_mode_reset(uint32_t device_id);

void app_bt_active_mode_set(BT_ACTIVE_MODE_KEEP_USER_T user, uint32_t device_id);
void app_bt_active_mode_clear(BT_ACTIVE_MODE_KEEP_USER_T user, uint32_t device_id);

void app_bt_pm_coordinator_exit_sniff(uint32_t device_id);
void app_bt_pm_coordinator_dump(uint32_t device_id);

void app_bt_set_keep_active_mode(bool set_keep, BT_ACTIVE_MODE_KEEP_USER_T user, uint32_t device_id);

#ifdef __cplusplus
}
#endif
