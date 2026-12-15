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
#ifdef CUSTOMER_ADAPTER_HM_SUPPORT

#ifdef BIS_SELFSCAN_ENABLED
#include "hm_adapt_thread_send.h"
#include "hm_lib_msg.h"

#include "hal_trace.h"

#include "app_bis_selfscan.h"


static void hm_adapt_bc_scan_state_cb(bool started)
{
    if (started)
    {
        HM_ADAPT_SEND_MESSAGE_0(HM_LIB_MSG_AURACAST_ENTRY_SCAN);
    }
    else
    {
        // * no actual error code will be reported from the lower layer
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_EXIT_SCAN, 0);
    }
}

static void hm_adapt_scan_result_cb(uint8_t src_lid, const struct app_bis_src_scan_result *p_result)
{

}

static void hm_adapt_bc_sync_state_cb(const ble_bdaddr_t *p_src_addr, uint8_t adv_sid,
                                       enum selfscan_sync_state sync_state, uint16_t error)
{
    uint8_t src_lid = appp_bis_selfscan_get_src_lid_by_addr_info(p_src_addr, adv_sid);

    if (src_lid == APP_BIS_SELFSCAN_INVALID_SRC_LID)
    {
        TRACE(0, "%s scan result cache removed", __func__);
        return;
    }

    switch (sync_state)
    {
    case APP_BIS_SELFSCAN_SYNC_RUNNING:
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_ENTRY_SYNC, src_lid);
    }
    break;
    case APP_BIS_SELFSCAN_SYNC_SUCCESS:
    case APP_BIS_SELFSCAN_SYNC_FAILED:
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_EXIT_SYNC, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(src_lid, error));
    }
    break;
    }
}

static void hm_adapt_bc_bcast_code_req_cb(uint8_t src_lid)
{

}

static void hm_adapt_bc_stream_state_cb(bool started)
{
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE, started ? HM_LIB_AURACAST_STREAM_STATE_START : HM_LIB_AURACAST_STREAM_STATE_STOP);
}

#endif // BIS_SELFSCAN_ENABLED

int hm_adapt_bc_setup(void)
{
#ifdef BIS_SELFSCAN_ENABLED
    const app_bis_selfscan_evt_cb_t bis_selfscan_callbacks = {
        .cb_scan_state = hm_adapt_bc_scan_state_cb,
        .cb_scan_result = hm_adapt_scan_result_cb,
        .cb_sync_state = hm_adapt_bc_sync_state_cb,
        .cb_bcast_code_req = hm_adapt_bc_bcast_code_req_cb,
        .cb_stream_state = hm_adapt_bc_stream_state_cb,
    };
    app_bis_selfscan_register_evt_cb(&bis_selfscan_callbacks);
#endif // BIS_SELFSCAN_ENABLED
    return 0;
}

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
