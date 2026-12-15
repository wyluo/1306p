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

#if BLE_AUDIO_ENABLED

#include "hm_adapt_thread_send.h"
#include "hm_lib_msg.h"
#include "hm_adapt_svc_base.h"

#include "hal_trace.h"

#include "bt_lea_types.h"
#include "bta_ble_api.h"
#include "bts_lea_api.h"


hm_adapt_le_svc_info_t g_hm_adapt_le_svc_info[BLE_CONNECTION_MAX];

static void hm_adapt_lea_connection_state_cb(uint8_t con_lid, bt_lea_conn_state_t state)
{
    switch (state.acl_state)
    {
    case BT_LEA_ACL_ATTR_BOND:
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CONNECTED, con_lid);
    }
    break;
    case BT_LEA_ACL_DISCONNECTED:
    {
        bool is_mcp_connected = HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_MCP);
        bool is_vcp_connected = HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_VCP);
        bool is_ccp_connected = HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_CCP);
        bool is_lea_ctrl_connected = is_mcp_connected && is_vcp_connected;

        g_hm_adapt_le_svc_info[con_lid].svc_bfs = 0;

        if (is_mcp_connected)
        {
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_MEDIA_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, 0));
        }

        if (is_lea_ctrl_connected)
        {
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CONTROL_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, 0));
        }

        if (is_ccp_connected)
        {
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CALL_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, 0));
        }

        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, state.err_code));
    }
    break;
    default:
        break;
    }
}

static void hm_adapt_lea_adv_state_changed_cb(bt_lea_adv_state_t state, bt_lea_adv_type_t type)
{
    if (type == BT_LEA_ADV_RECONNECT)
    {
        switch (state)
        {
        case BT_LEA_ADV_START:
        {
            HM_ADAPT_SEND_MESSAGE_0(HM_LIB_MSG_LEA_ENTRY_RECONNECTING);
        }
        break;
        case BT_LEA_ADV_STOP:
        {
            HM_ADAPT_SEND_MESSAGE_0(HM_LIB_MSG_LEA_EXIT_RECONNECTING);
        }
        break;
        case BT_LEA_ADV_FAILED:
        {
        }
        break;
        }
    }
}

static void hm_adapt_lea_mcp_mcc_set_cfg_cmp_cb(uint8_t con_lid)
{
    if (HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_MCP))
    {
        return;
    }

    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_MCP, HM_ADAPT_SVC_STATE_CONNECTED);
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_MEDIA_CONNECTED, con_lid);

    if (HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_VCP))
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CONTROL_CONNECTED, con_lid);
    }
}

static void hm_adapt_lea_media_svc_changed_cb(uint8_t con_lid)
{
    if (HM_ADAPT_LE_SVC_IS_DISCONNECTED(con_lid, HM_ADAPT_SVC_TYPE_MCP))
    {
        return;
    }

    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_MCP, HM_ADAPT_SVC_STATE_DISCONNECTED);
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_MEDIA_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, 0));

    if (HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_VCP))
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CONTROL_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, 0));
    }
}

static void hm_adapt_lea_media_state_changed_cb(uint8_t con_lid, uint8_t media_state)
{
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_MEDIA_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, media_state));
}

static void hm_adapt_lea_volume_changed_cb(uint8_t con_lid, uint8_t volume)
{
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CONTROL_VOLUME_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, volume));
}

static void hm_adapt_lea_vcs_cccd_written_cb(uint8_t con_lid, bool ntf_enable)
{
    uint8_t new_state = ntf_enable ? HM_ADAPT_SVC_STATE_CONNECTED : HM_ADAPT_SVC_STATE_DISCONNECTED;

    if (HM_ADAPT_LE_SVC_STATE_GET(con_lid, HM_ADAPT_SVC_TYPE_VCP) == new_state)
    {
        return;
    }

    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_VCP, new_state);

    if (HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_MCP))
    {
        HM_ADAPT_SEND_MESSAGE_1(ntf_enable ? HM_LIB_MSG_LEA_CONTROL_CONNECTED : HM_LIB_MSG_LEA_CONTROL_DISCONNECTED, con_lid);
    }
}

static void hm_adapt_lea_call_svc_changed_cb(uint8_t con_lid)
{
    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_CCP, HM_ADAPT_SVC_STATE_DISCONNECTED);
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CALL_DISCONNECTED, con_lid);
}

static void hm_adapt_lea_call_state_changed_cb(uint8_t con_lid, uint8_t call_state)
{
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CALL_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, call_state));
}

static void hm_adapt_lea_ccp_tbc_set_cfg_cmp_cb(uint8_t con_lid)
{
    if (HM_ADAPT_LE_SVC_IS_CONNECTED(con_lid, HM_ADAPT_SVC_TYPE_CCP))
    {
        return;
    }

    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_CCP, HM_ADAPT_SVC_STATE_CONNECTED);
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CALL_CONNECTED, con_lid);
}

static void hm_adapt_lea_event_handler(const bt_lea_evt_packet_t *p_evt_pkt)
{
    bt_lea_evt_header_t *p_evt_header = (bt_lea_evt_header_t *)p_evt_pkt;

    TRACE(0, "[%s] event: %d", __func__, p_evt_header->type);

    switch (p_evt_header->type)
    {
    case BT_LEA_EVT_MOB_CONNECTION_STATE:
    {
        hm_adapt_lea_connection_state_cb(p_evt_pkt->lea_mob_connection_state.conidx, p_evt_pkt->lea_mob_connection_state.state);
    }
    break;
    case BT_LEA_EVT_ADV_STATE:
    {
        hm_adapt_lea_adv_state_changed_cb(p_evt_pkt->lea_adv_state_changed.adv_state, p_evt_pkt->lea_adv_state_changed.adv_type);
    }
    break;
    case BT_LEA_EVT_MCP_MCC_SET_CFG_CMP_IND:
    {
        hm_adapt_lea_mcp_mcc_set_cfg_cmp_cb(p_evt_pkt->lea_mcp_mcc_set_cfg_cmp_ind.con_lid);
    }
    break;
    case BT_LEA_EVT_MCP_MCC_CHAR_VALUE:
    {
        if (p_evt_pkt->lea_mcp_mcc_char_value.char_type == 12)
        {
            hm_adapt_lea_media_state_changed_cb(p_evt_pkt->lea_mcp_mcc_char_value.con_lid, *p_evt_pkt->lea_mcp_mcc_char_value.val);
        }
    }
    break;
    case BT_LEA_EVT_VOL_CHANGED:
    {
        hm_adapt_lea_volume_changed_cb(p_evt_pkt->lea_vol_changed.con_lid, p_evt_pkt->lea_vol_changed.volume);
    }
    break;
    case BT_LEA_EVT_CALL_STATE_CHANGE:
    {
        hm_adapt_lea_call_state_changed_cb(p_evt_pkt->lea_call_state_change.con_lid,
            ((bts_lea_ccp_single_call_info_t *)p_evt_pkt->lea_call_state_change.param)->state);
    }
    break;
    case BT_LEA_EVT_CALL_SVC_CHANGED_IND:
    {
        hm_adapt_lea_call_svc_changed_cb(p_evt_pkt->lea_call_svc_changed_ind.con_lid);
    }
    break;
    case BT_LEA_EVT_VCP_VCS_CCCD_WRITTEN_IND:
    {
        hm_adapt_lea_vcs_cccd_written_cb(p_evt_pkt->lea_vcp_vcs_cccd_written_ind.con_lid, p_evt_pkt->lea_vcp_vcs_cccd_written_ind.ntf_enable);
    }
    break;
    case BT_LEA_EVT_MCP_MCC_SVC_CHANGED_IND:
    {
        hm_adapt_lea_media_svc_changed_cb(p_evt_pkt->lea_mcp_mcc_svc_changed_ind.con_lid);
    }
    break;
    case BT_LEA_EVT_CCP_TBC_SET_CFG_CMP_IND:
    {
        hm_adapt_lea_ccp_tbc_set_cfg_cmp_cb(p_evt_pkt->lea_ccp_tbc_set_cfg_cmp_ind.con_lid);
    }
    break;
    default:
    {
    }
    break;
    }
}
#endif // * BLE_AUDIO_ENABLED

int hm_adapt_le_setup(void)
{
#if BLE_AUDIO_ENABLED
    bta_lea_register_event_callback(hm_adapt_lea_event_handler);
#endif
    return 0;
}

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
