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

#include "hm_adapt_thread_send.h"
#include "hm_lib_msg.h"
#include "hm_adapt_svc_base.h"

#include "hal_trace.h"

#include "bt_types.h"
#include "bta_bt_api.h"
#include "bt_a2dp_types.h"
#include "app_bt_stream.h"


hm_adapt_bt_svc_info_t g_hm_adapt_bt_svc_info[BT_DEVICE_NUM];

static void hm_adapt_bt_acl_connection_state_cb(const bt_bdaddr_t *address, bt_connection_state_t state, uint8_t error_code)
{
    //
}

static void hm_adapt_a2dp_connection_state_changed_cb(const bt_bdaddr_t *address, bt_a2dp_conn_state_t state, uint8_t error_code)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);
    bool is_hfp_disconnected = HM_ADAPT_BT_SVC_IS_DISCONNECTED(device_id, HM_ADAPT_SVC_TYPE_HFP);

    switch (state)
    {
    case BT_A2DP_CONN_STATE_DISCONNECTED:
    {
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_A2DP, HM_ADAPT_SVC_STATE_DISCONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_MEDIA_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, error_code));
        if (is_hfp_disconnected)
        {
            // * bt disconnected only if a2dp disconnected and hfp disconnected
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, error_code));
        }
    }
    break;
    case BT_A2DP_CONN_STATE_CONNECTED:
    {
        if (is_hfp_disconnected)
        {
            // * only send once - a2dp connected or hfp connected
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONNECTED, device_id);
        }
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_A2DP, HM_ADAPT_SVC_STATE_CONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_MEDIA_CONNECTED, device_id);
    }
    break;
    }
}

static void hm_adapt_a2dp_audio_state_cb(const bt_bdaddr_t *address, bt_a2dp_audio_state_t state, uint8_t error_code)
{
    //
}

static void hm_adapt_bt_player_status_cb(bt_bdaddr_t *addr, enum APP_BT_PLAYER_T player_status)
{
    switch (player_status)
    {
    case APP_BT_A2DP_PLAYER_START:
        break;
    case APP_BT_A2DP_PLAYER_STOP:
        break;
    case APP_BT_SCO_PLAYER_START:
        break;
    case APP_BT_SCO_PLAYER_STOP:
        break;
    default:
        break;
    }
}

static void hm_adapt_hf_connection_state_cb(const bt_bdaddr_t *address, bt_hfp_conn_state_t state, uint8_t error_code)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);
    bool is_a2dp_disconnected = HM_ADAPT_BT_SVC_IS_DISCONNECTED(device_id, HM_ADAPT_SVC_TYPE_A2DP);

    switch (state)
    {
    case BT_HFP_CONN_STATE_DISCONNECTED:
    {
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_HFP, HM_ADAPT_SVC_STATE_DISCONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CALL_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, error_code));
        if (is_a2dp_disconnected)
        {
            // * bt disconnected only if a2dp disconnected and hfp disconnected
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, error_code));
        }
    }
    break;
    case BT_HFP_CONN_STATE_CONNECTED:
    {
        if (is_a2dp_disconnected)
        {
            // * only send once - a2dp connected or hfp connected
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONNECTED, device_id);
        }
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_HFP, HM_ADAPT_SVC_STATE_CONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CALL_CONNECTED, device_id);
    }
    break;
    }
}

static void hm_adapt_hf_audio_status_cb(const bt_bdaddr_t *address, bt_hfp_audio_state_t state, bt_hfp_audio_codec_t codec, uint8_t error_code)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);

    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CALL_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, (state == BT_HFP_AUDIO_STATE_CONNECTED) ? HM_LIB_BT_CALL_STATE_SUSPEND_STREAMING : HM_LIB_BT_CALL_STATE_START_STREAMING));
}

static void hm_adapt_avrcp_connection_state_cb(const bt_bdaddr_t *address, bt_avrcp_conn_state_t state, uint8_t error_code)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);

    switch (state)
    {
    case BT_AVRCP_CONN_STATE_DISCONNECTED:
    {
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_AVRCP, HM_ADAPT_SVC_STATE_DISCONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONTROL_DISCONNECTED, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, error_code));
    }
    break;
    case BT_AVRCP_CONN_STATE_CONNECTED:
    {
        HM_ADAPT_BT_SVC_STATE_SET(device_id, HM_ADAPT_SVC_TYPE_AVRCP, HM_ADAPT_SVC_STATE_CONNECTED);
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONTROL_CONNECTED, device_id);
    }
    break;
    }
}

static void hm_adapt_avrcp_play_status_cb(const bt_bdaddr_t *address, uint32_t song_length, uint32_t song_position, bt_avrcp_playback_status_t status)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);

    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONTROL_PLAYBACK_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, (uint8_t)status));
}

static void hm_adapt_avrcp_recv_set_absolute_volume_cb(const bt_bdaddr_t *address, uint8_t volume)
{
    uint8_t device_id = bta_get_device_id_by_addr(address);

    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONTROL_VOLUME_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(device_id, volume));
}

int hm_adapt_bt_setup(void)
{
    static bt_callbacks_t bt_callbacks =
    {
        .acl_connection_state_cb = hm_adapt_bt_acl_connection_state_cb,
    };
    bta_bt_register_callbacks(BT_CB_USER_CUSTOMER, &bt_callbacks);

    static bt_a2dp_sink_callbacks_t a2dp_sink_callbacks =
    {
        .connection_state_cb = hm_adapt_a2dp_connection_state_changed_cb,
        .audio_state_cb = hm_adapt_a2dp_audio_state_cb,
    };
    bta_a2dp_register_callbacks(BT_A2DP_SINK_CB_USER_CUSTOMER, &a2dp_sink_callbacks);

    static bt_hfp_hf_callbacks_t hf_callbacks =
    {
        .connection_state_cb = hm_adapt_hf_connection_state_cb,
        .audio_status_cb = hm_adapt_hf_audio_status_cb,
    };
    bta_hf_register_callbacks(BT_HFP_HF_CB_USER_CUSTOMER, &hf_callbacks);

    static bt_avrcp_callbacks_t avrcp_callbacks =
    {
        .connection_state_cb = hm_adapt_avrcp_connection_state_cb,
        .recv_play_status_cb = hm_adapt_avrcp_play_status_cb,
        .set_absolute_volume_cb = hm_adapt_avrcp_recv_set_absolute_volume_cb,
    };
    bta_avrcp_register_callbacks(BT_AVRCP_CB_USER_CUSTOMER, &avrcp_callbacks);

    app_bt_audio_stream_changed_callback_register(hm_adapt_bt_player_status_cb);

    return 0;
}

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
