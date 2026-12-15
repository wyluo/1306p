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

#include "app_speaker_bis_selfscan.h"

#if defined(BIS_SELFSCAN_ENABLED)

#include <string.h>

#include "cmsis_os2.h"
#include "hal_trace.h"

#include "app_bis_selfscan.h"

#ifndef TRACE
#define TRACE(attr, str, ...)               TR_INFO(attr, str, ##__VA_ARGS__)
#endif

static void app_speaker_bis_selfscan_scan_state_callback(bool started)
{
    TRACE(0, "BIS self-scan state changed: %s", started ? "started" : "stopped");
}

static void app_speaker_bis_selfscan_scan_result_callback(uint8_t src_lid,
    const struct app_bis_src_scan_result *result)
{
    const uint8_t expected_broadcast_id[3] = {0x01, 0x02, 0x03};

    TRACE(0, "BIS self-scan result received, src_lid: %d", src_lid);

    if (result != NULL &&
        memcmp(result->broadcast_id, expected_broadcast_id, sizeof(expected_broadcast_id)) == 0)
    {
        app_bis_selfscan_enable_scan(false);
        int ret = app_bis_selfscan_select_sync_source(src_lid, NULL);
        TRACE(0, "Broadcast ID matches start sync source %d", ret);
    }
    else
    {
        TRACE(0, "Broadcast ID does not match expected value, ignoring result");
    }
}

static void app_speaker_bis_selfscan_sync_state_callback( const ble_bdaddr_t *src_addr,
    uint8_t adv_sid,uint16_t sync_hdl,enum selfscan_sync_state sync_state,uint16_t error)
{
    (void)src_addr;
    (void)adv_sid;

    TRACE(0, "BIS self-scan sync_hdl: 0x%04x, sync state: %d, error: %d",
          sync_hdl, sync_state, error);
}

static void app_speaker_bis_selfscan_bcast_code_req_callback(uint8_t src_lid)
{
    TRACE(0, "BIS self-scan broadcast code request for src_lid: %d", src_lid);
}

static void app_speaker_bis_selfscan_stream_state_callback(
    const ble_bdaddr_t *src_addr,uint8_t adv_sid,uint16_t sync_hdl,bool started)
{
    (void)src_addr;
    (void)adv_sid;
    (void)sync_hdl;

    TRACE(0, "BIS self-scan stream state: %s",
          started ? "started" : "stopped");

    if (started)
    {
        app_bis_selfscan_enable_scan(false);
    }
    else
    {
        osDelay(1000);
        app_bis_selfscan_enable_scan(true);
    }
}

void app_speaker_bis_selfscan_init(void)
{
    app_bis_selfscan_evt_cb_t callbacks = {};

    callbacks.cb_scan_state = app_speaker_bis_selfscan_scan_state_callback;
    callbacks.cb_scan_result = app_speaker_bis_selfscan_scan_result_callback;
    callbacks.cb_sync_state = app_speaker_bis_selfscan_sync_state_callback;
    callbacks.cb_bcast_code_req = app_speaker_bis_selfscan_bcast_code_req_callback;
    callbacks.cb_stream_state = app_speaker_bis_selfscan_stream_state_callback;

    int ret = app_bis_selfscan_init(NULL, NULL);
    if (ret != 0)
    {
        TRACE(0, "speaker: BIS self-scan init failed %d", ret);
        return;
    }

    ret = app_bis_selfscan_register_evt_cb(&callbacks);
    TRACE(0, "speaker: BIS self-scan register callback ret %d", ret);
}

#endif
