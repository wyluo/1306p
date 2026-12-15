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
#include "app_speaker.h"
#include "app_speaker_cmd.h"
#include "app_speaker_bis_selfscan.h"
#include "app_speaker_btgatt.h"

#include "cmsis_os2.h"

#include "apps.h"
#include "hal_codec.h"
#include "hal_trace.h"
#include "hal_bootmode.h"

#include "bta_bt_api.h"
#include "earbud_ux_api.h"
#include "sep_codec_config.h"
#include "bta_normal_ux_api.h"
#include "bta_gatt_api.h"
#include "bta_bt_api.h"
#include "app_bt.h"
#include "usb_audio_app.h"
#include "app_bt_media_manager.h"
#include "app_audio_active_device_manager.h"
#include "app_audio.h"
#include "app_audio_control.h"
#if defined (BLE_HOST_SUPPORT) || defined (__GATT_OVER_BR_EDR__)
#ifdef CFG_APP_DATAPATH_SERVER
#include "app_datapaths.h"
#endif
#endif

#ifdef BLE_HOST_SUPPORT
#include "app_ble_mgr.h"
#include "app_ble_ota.h"
#include "nvrecord_ble.h"
#include "app_ble_tota.h"
#include "app_ble_dis.h"
#include "app_ble_swift.h"
#endif
#include "app_tota.h"

#ifdef GFPS_ENABLED
#include "gfps.h"
#endif

#ifdef __AI_VOICE__
#include "ai_spp.h"
#endif
#include "nvrecord_appmode.h"

extern "C"
{
    void nv_record_ble_delete_all_entry(void);
}

#ifndef TRACE
#define TRACE(attr, str, ...)               TR_INFO(attr, str, ##__VA_ARGS__)
#endif

#define APP_APPEARANCE_VALUE_SPEAKER    (0x0840)

static bta_input_audio_type g_audio_type = BTA_AUDIO_TYPE_UNKONW;
#if defined(BLE_AUDIO_ENABLED)
static bta_input_audio_type g_bis_audio_type = BTA_AUDIO_TYPE_UNKONW;
#endif
static app_speaker_attributes_t g_speaker_attributes;
static osTimerId_t g_pairing_mode_timer;

static bt_bdaddr_t g_a2dp_addr = {0};
static void fill_am_attributes(bt_am_attributes_t *attributes)
{
    POSSIBLY_UNUSED uint32_t default_vol = hal_codec_get_default_dac_volume_index();

#ifdef BT_A2DP_SUPPORT
    attributes->a2dp_default_abs_volume = bta_bt_get_convert_volume(BT_VOLUME_MAP_LOCAL_CONVERT_A2DP, default_vol);
#endif

#ifdef BT_HFP_SUPPORT
    attributes->hfp_default_volume = bta_bt_get_convert_volume(BT_VOLUME_MAP_LOCAL_CONVERT_HFP, default_vol);
#endif

    attributes->a2dp_force_use_the_codec = BT_A2DP_CODEC_TYPE_INVALID;

    attributes->a2dp_force_use_prev_codec = false;

    attributes->hid_capture_non_invade_mode = false;

    attributes->music_preempt_play_mode = false;

    attributes->call_preempt_play_mode = false;

    attributes->dont_auto_play_bg_a2dp = false;

    attributes->second_sco_handle_mode = IBRT_REJECT_SECOND_SCO;

    attributes->a2dp_prompt_delay_ms = 0;

    attributes->bg_a2dp_action = MUTE_BG_A2DP;

    attributes->keep_only_one_stream_close_connected_a2dp = false;

    attributes->pause_a2dp_when_call_exist = false;

    attributes->reconn_sco_if_fast_disc_after_call_active_for_iphone_auto_mode = false;

    attributes->reject_sco_req_within_a_certain_time_after_it_be_preempted = true;

    attributes->host_reject_unexcept_sco_packet = true;

    attributes->second_sco_bg_action = IBRT_ACTION_ROUTE_SCO_TO_PHONE;

    attributes->allow_duck_ringtone = true;

    attributes->virtual_call_handle = VIRTUAL_HANDLE_NORMAL_WAY;

    attributes->create_sco_for_call_active_device = true;

    attributes->pc_second_sco_discon_acl = true;

    attributes->second_sco_handle_mode = IBRT_ACCEPT_SECOND_SCO;

    attributes->dont_resume_music_when_preempted_by_another_music = false;

#if defined(SASS_ENABLED)
    attributes->call_preempt_play_mode = false;

    attributes->second_sco_handle_mode = IBRT_REJECT_SECOND_SCO;
#else
    attributes->call_preempt_play_mode = true;

    attributes->second_sco_bg_action = IBRT_ACTION_ROUTE_SCO_TO_PHONE;

    attributes->second_sco_handle_mode = IBRT_HOST_DECIDE_SECONED_SCO;
#endif
    attributes->prompt_tone_cant_preempt_music = false;

    attributes->resume_pc_sco_by_dis_then_conn_hfp = false;

    attributes->bt_update_active_device_when_incoming_call = false;

    attributes->a2dp_start_select_set_prefer_rate = false;
}

static void fill_ux_attributes(bta_ux_attributes_t *attributes)
{
    attributes->enter_pairing_on_empty_record = true;
    attributes->enter_pairing_on_reconnect_mobile_failed = false;
    attributes->reconnect_mobile_max_times = 32;
    attributes->paring_with_disc_mob_num = BTA_PAIRING_DISC_ONE_MOB;
    attributes->reconnect_mobile_wait_response_timeout = 5000;
    attributes->lea_reconnect_adv_duration_on_link_loss = 60000;
}

WEAK void app_speaker_init_hook(bt_am_attributes_t *am_attributes, bta_ux_attributes_t *ux_attributes, app_speaker_attributes_t *speaker_attributes)
{

}

static void bt_acl_connection_state_handler(const bt_bdaddr_t *addr, bt_connection_state_t state, uint8_t error_code)
{
    POSSIBLY_UNUSED uint8_t device_id = bta_get_device_id_by_addr(addr);

    switch (state)
    {
        case BT_CONN_STATE_DISCONNECTED:
#if defined(__GATT_OVER_BR_EDR__)
            app_speaker_btgatt_client_clear_retry_ctx_by_addr(addr);
#endif

#if defined(SNDP_VAD_ENABLE)
            app_sensor_hub_sndp_mcu_request_vad_stop();
#endif

#ifdef GFPS_ENABLED
            gfps_link_disconnect_handler(SET_BT_ID(device_id), addr, error_code);
#endif
        break;
        case BT_CONN_STATE_CONNECTED:
        break;
    }
}

static void bt_encrypt_changed_handler(const bt_bdaddr_t *addr, bool encrypted, uint8_t error_code)
{
    POSSIBLY_UNUSED uint8_t device_id = bta_get_device_id_by_addr(addr);

    if (encrypted && !error_code)
    {
#if defined(SNDP_VAD_ENABLE)
            app_sensor_hub_sndp_mcu_request_vad_start();
#endif

#ifdef GFPS_ENABLED
            gfps_link_connect_handler(SET_BT_ID(device_id), addr);
#endif

#ifdef FINDMY_ENABLED
            findmy_bt_connected_handler(addr);
#endif

#if defined(__GATT_OVER_BR_EDR__)
            app_speaker_btgatt_client_create_bearer(addr, true, "encrypted");
#endif
    }
}

static void disconnect_channels_when_basic_profiles_disconncted(const bt_bdaddr_t *addr)
{
    POSSIBLY_UNUSED uint8_t device_id = bta_get_device_id_by_addr(addr);

    if (!bta_a2dp_is_connected(addr) &&
        !bta_hf_is_connected(addr)
        )
    {
#ifdef __AI_VOICE__
        ai_spp_enumerate_disconnect_service((uint8_t *)addr, device_id);
#endif
#ifdef GFPS_ENABLED
        gfps_disconnect(SET_BT_ID(device_id));
#endif
#if defined(__GATT_OVER_BR_EDR__)
        if (bta_gatt_over_bredr_is_connected(addr))
        {
            bta_gatt_over_bredr_disconnect(addr);
        }
#endif
    }
}

static void a2dp_connection_state_changed_handler(const bt_bdaddr_t *addr, bt_a2dp_conn_state_t state, uint8_t error_code)
{
    switch (state)
    {
        case BT_A2DP_CONN_STATE_DISCONNECTED:
            disconnect_channels_when_basic_profiles_disconncted(addr);
        break;
        case BT_A2DP_CONN_STATE_CONNECTED:
#if defined(__GATT_OVER_BR_EDR__)
            app_speaker_btgatt_client_create_bearer(addr, true, "a2dp_connected");
#endif
        break;
    }
}

static void a2dp_audio_state_changed_handler(const bt_bdaddr_t *addr, bt_a2dp_audio_state_t state, uint8_t error_code)
{
    audio_focus_req_info_t* focus = app_audio_get_curr_audio_focus();
    TRACE(0, "Speaker: %02x a2dp state %d, focus %p", addr->address[0], state, focus);
    switch (state)
    {
        case BT_A2DP_AUDIO_STATE_CLOSED:
        break;
        case BT_A2DP_AUDIO_STATE_SUSPEND:
        break;
        case BT_A2DP_AUDIO_STATE_STARTED:
#if defined(BLE_AUDIO_ENABLED)
            if (focus)
            {
                app_bta_source_switch_audio_type(BTA_AUDIO_TYPE_A2DP);
            }
#endif
        break;
    }
}

static void hfp_connection_state_changed_handler(const bt_bdaddr_t *addr, bt_hfp_conn_state_t state, uint8_t error_code)
{
    switch (state)
    {
        case BT_HFP_CONN_STATE_DISCONNECTED:
            disconnect_channels_when_basic_profiles_disconncted(addr);
        break;
        case BT_HFP_CONN_STATE_CONNECTED:
#if defined(__GATT_OVER_BR_EDR__)
            app_speaker_btgatt_client_create_bearer(addr, true, "hfp_connected");
#endif
        break;
    }
}

static void hfp_audio_status_changed_handler(const bt_bdaddr_t *addr, bt_hfp_audio_state_t state, bt_hfp_audio_codec_t codec, uint8_t error_code)
{
    switch (state)
    {
        case BT_HFP_AUDIO_STATE_DISCONNECTED:
        break;
        case BT_HFP_AUDIO_STATE_CONNECTED:
        break;
    }
}

static void avrcp_connection_state_handler(const bt_bdaddr_t *address, bt_avrcp_conn_state_t state, uint8_t error_code)
{
    TRACE(3,"%s, addr %02x, state:%d", __func__, address->address[0], state);
}

static void avrcp_recv_play_status_rsp(const bt_bdaddr_t *address, uint32_t song_length, uint32_t song_position, bt_avrcp_playback_status_t status)
{
    TRACE(3,"%s, addr %02x, song_length:%d", __func__, address->address[0], song_length);
}

static void avrcp_recv_register_notification_rsp(const bt_bdaddr_t *address, bool changed, const bt_avrcp_notification_params_t *params)
{
    TRACE(3,"%s, addr %02x, changed:%d", __func__, address->address[0], changed);
}

static void avrcp_recv_set_absolute_volume(const bt_bdaddr_t *address, uint8_t volume)
{
    TRACE(3,"%s, addr %02x, volume:%d", __func__, address->address[0], volume);
}

static void bt_subsys_state_changed_handler(bta_subsys_state_t state)
{
    TRACE(0, "speaker: bt_subsys %d", state);

#if defined(__GATT_OVER_BR_EDR__)
    if (state == BTA_SUBSYS_DISABLED)
    {
        app_speaker_btgatt_client_clear_all_retry_ctx();
    }
#endif
}

static void pairing_mode_entered_handler()
{
#ifdef GFPS_ENABLED
        gfps_enter_fastpairing_mode();
#endif

#ifdef SWIFT_ENABLED
    app_swift_enter_pairing_mode();
#endif
}

static void pairing_mode_exited_handler()
{
#ifdef SWIFT_ENABLED
    app_swift_exit_pairing_mode();
#endif
}

static void pairing_mode_changed_handler(bool enabled)
{
    TRACE(0, "speaker: pairing_mode_changed %d", enabled);

    if (enabled && g_speaker_attributes.pairing_timeout_value)
    {
        osTimerStart(g_pairing_mode_timer, g_speaker_attributes.pairing_timeout_value);
    }
    else
    {
        osTimerStop(g_pairing_mode_timer);
    }

    if (enabled)
    {
        pairing_mode_entered_handler();
    }
    else
    {
        pairing_mode_exited_handler();
    }
}

static void pairing_mode_timeout(void *argument)
{
    bta_enable_pairing_mode(false);
}

static bool security_check_override_for_bt(const bt_bdaddr_t *addr)
{
    TRACE(0, "speaker: security_check bt");

    // Return true here if you don't care about security check.
    return false;
}

static bool security_check_override_for_le(const ble_bdaddr_t *addr)
{
    TRACE(0, "speaker: security_check le");

    return false;
}

#define PAGE_COUNT_WHEN_OPEN    2
#define PAGE_COUNT_WHEN_WEAR_UP 1

#define ADV_DURATION_WHEN_OPEN  20000
#define ADV_DURATION_WHEN_WEAR_UP 1000

bool app_bta_allow_request_focus_cb(void)
{
    if (g_bis_audio_type == BTA_AUDIO_TYPE_UNKONW || g_bis_audio_type == BTA_AUDIO_TYPE_A2DP)
    {
        TRACE(0, "Speaker: allow request focus");
        return true;
    }
    else
    {
        TRACE(0, "Speaker: not allow request focus");

        bta_avrcp_send_pause(&g_a2dp_addr);
        return false;
    }
}

void app_bta_init(void)
{
    g_speaker_attributes.pairing_timeout_value = 120000;
    g_speaker_attributes.open_reconnect_mobile_max_times = PAGE_COUNT_WHEN_OPEN;
    bt_am_attributes_t am_attributes = {};
    fill_am_attributes(&am_attributes);
    bta_ux_attributes_t ux_attributes = {};
    fill_ux_attributes(&ux_attributes);
    app_speaker_init_hook(&am_attributes, &ux_attributes, &g_speaker_attributes);

    g_pairing_mode_timer = osTimerNew(pairing_mode_timeout, osTimerOnce, NULL, NULL);

    static bt_callbacks_t bt_callbacks =
    {
        .acl_connection_state_cb = bt_acl_connection_state_handler,
        .encrypt_changed_cb = bt_encrypt_changed_handler,
    };
    bta_bt_register_callbacks(BT_CB_USER_APP, &bt_callbacks);
#if defined(__GATT_OVER_BR_EDR__)
    app_speaker_btgatt_client_init();
#endif

    static bt_a2dp_sink_callbacks_t a2dp_sink_callbacks =
    {
        .connection_state_cb = a2dp_connection_state_changed_handler,
        .audio_state_cb = a2dp_audio_state_changed_handler,
    };
    bta_a2dp_register_callbacks(BT_A2DP_SINK_CB_USER_APP, &a2dp_sink_callbacks);

    static bt_hfp_hf_callbacks_t hfp_hf_callbacks =
    {
        .connection_state_cb = hfp_connection_state_changed_handler,
        .audio_status_cb = hfp_audio_status_changed_handler,
    };
    bta_hf_register_callbacks(BT_HFP_HF_CB_USER_APP, &hfp_hf_callbacks);

    static bt_avrcp_callbacks_t avrcp_callbacks =
    {
        .connection_state_cb = avrcp_connection_state_handler,
        .recv_play_status_cb = avrcp_recv_play_status_rsp,
        .set_absolute_volume_cb = avrcp_recv_set_absolute_volume,
        .notification_rsp_cb = avrcp_recv_register_notification_rsp,
    };
    bta_avrcp_register_callbacks(BT_AVRCP_CB_USER_DEPRECATED, &avrcp_callbacks);

    const bta_ui_state_changed_t ui_state_changed =
    {
        .bt_subsys_state_changed = bt_subsys_state_changed_handler,
        .pairing_mode_changed = pairing_mode_changed_handler,
    };
    bta_register_ui_state_changed_hook(BTA_UX_USER_APP, &ui_state_changed);

    const bta_security_check_override_callbacks_t security_check_override_callbacks =
    {
        .connection_request = security_check_override_for_bt,
        .bt_pairing = security_check_override_for_bt,
        .le_smp_pairing = security_check_override_for_le,
    };
    bta_register_security_check_override_callback(BTA_UX_USER_APP, &security_check_override_callbacks);

    app_audio_register_allow_request_focus_cb(app_bta_allow_request_focus_cb);

    bta_normal_init(&am_attributes, &ux_attributes);

    // Call this to disable preemption if not required.
    // bta_config_preempt(false);

    app_bta_earbuds_deprecated_init();

    app_speaker_cmd_init();

#ifdef BLE_HOST_SUPPORT
    app_ble_mgr_init(APP_APPEARANCE_VALUE_SPEAKER);
#endif /* BLE_HOST_SUPPORT*/

#if defined (BLE_HOST_SUPPORT) || defined (__GATT_OVER_BR_EDR__)

#ifdef CFG_APP_DATAPATH_SERVER
    app_datapaths_init();
#endif /* CFG_APP_DATAPATH_SERVER */

#if (defined(BES_OTA) || defined(BES_OTA_BASIC)) && !defined(OTA_OVER_TOTA_ENABLED) && !defined(NUTTX_BLE_OTA)
    app_ble_ota_init();
#endif

#if defined (BLE_TOTA_ENABLED)
    app_ble_tota_init();
    app_tota_init();
#endif

#if defined (BLE_DIP_ENABLE)
    app_ble_dis_init();
#endif

#if defined (BIS_SELFSCAN_ENABLED)
    //app_ble_init_bis_selfscan_callbacks();
    app_speaker_bis_selfscan_init();
#endif

#endif /* BLE_HOST_SUPPORT || __GATT_OVER_BR_EDR__ */

    bta_sep_codec_config_init();
}

bool app_bta_bootmode_handler(void)
{
    uint32_t boot_mode = hal_sw_bootmode_get();
    if (boot_mode & HAL_SW_BOOTMODE_CUSTOM_OP1_AFTER_REBOOT)
    {
        hal_sw_bootmode_clear(HAL_SW_BOOTMODE_CUSTOM_OP1_AFTER_REBOOT);
        return false;
    }
    else if (boot_mode & HAL_SW_BOOTMODE_CUSTOM_OP2_AFTER_REBOOT)
    {
        hal_sw_bootmode_clear(HAL_SW_BOOTMODE_CUSTOM_OP2_AFTER_REBOOT);
        return false;
    }
#ifndef __USB_COMM__
    else if (boot_mode & HAL_SW_BOOTMODE_TEST_NORMAL_MODE)
    {
        hal_sw_bootmode_clear(HAL_SW_BOOTMODE_TEST_NORMAL_MODE);
        return false;
    }
#endif
    else
    {
        return true;
    }
}

void app_bta_box_event_entry(app_speaker_box_event_t event)
{
    switch (event)
    {
        case APP_SPEAKER_OPEN:
            bta_ux_open(bta_get_device_num_max(), g_speaker_attributes.open_reconnect_mobile_max_times, 0, ADV_DURATION_WHEN_OPEN);
        break;
        case APP_SPEAKER_CLOSE:
            bta_ux_close();
        break;
    }
}

void app_bta_lea_mode_switch(bool enable)
{
    uint8_t new_mode = 0;

    if (enable == false)
    {
        if (nv_record_appmode_get() == NV_APP_LEA_DISABLE_MODE)
        {
            return;
        }

        new_mode = NV_APP_LEA_DISABLE_MODE;
    }
    else
    {
        if (nv_record_appmode_get() == NV_APP_SPEAKER)
        {
            return;
        }

        new_mode = NV_APP_SPEAKER;
    }

    // Switch lea features
    bta_lea_switch(enable);
    // Remove all bt pairing records
    nv_record_ddbrec_clear();
    // Remove all ble pairing records
    nv_record_ble_delete_all_entry();
    // Switch app mode, and reboot is necessary for lea switch
    app_switch_mode(new_mode, true);
}
#if defined(BLE_AUDIO_ENABLED)
static void app_bta_bis_stream_state_cb(bool state, uint8_t role)
{
    TRACE(0, "LEA BIS stream state changed: state=%d, role=%d", state, role);
}

static void app_bta_bis_param_set_cb(bta_bis_cfg_param_t *param)
{
    param->broadcast_id[0] = 0x01;
    param->broadcast_id[1] = 0x02;
    param->broadcast_id[2] = 0x03;

    param->encrypt_enable = 0;
    memset(param->encrypt_key, 0, sizeof(param->encrypt_key));

    param->adv_mfrs_data_len = 0;
    param->adv_mfrs_data = NULL;

    param->sync_policy = 0;
    param->company_id = 0x02B0;
    param->bcast_name = "LEA_BIS_Source";

    TRACE(0, "LEA BIS parameters configured successfully");
}

static void app_bta_bis_src_set_audio_type(bta_input_audio_type audio_type)
{
    bta_lea_bis_src_set_audio_type(audio_type);
    g_bis_audio_type = audio_type;
}

void app_bta_bis_source_open(void)
{
    bta_bis_cfg_param_t cfg_param = {0};

    cfg_param.bt_svc_bis_stream_state_cb = app_bta_bis_stream_state_cb;
    cfg_param.bt_svc_bis_param_set_cb = app_bta_bis_param_set_cb;

    bta_lea_bis_src_open(&cfg_param);
}

void app_bta_bis_source_close(void)
{
    bta_lea_bis_src_close();
}
static void app_bta_set_a2dp_stream_state(bool on)
{
    uint8_t device_id = app_audio_adm_get_bt_active_device();
    audio_focus_req_info_t* focus = app_audio_get_curr_audio_focus();
    if (focus == NULL || device_id == BT_DEVICE_INVALID_ID)
    {
        TRACE(0, "Speaker a2dp in playing status %p %d", focus, device_id);
        return;
    }

    // Audio_device_t audio_device;
    // audio_device.audio_device.device_id = device_id;
    // audio_device.audio_device.device_type = AUDIO_TYPE_BT;
    // audio_device.aud_id = MAX_RECORD_NUM;
    bta_get_addr_by_device_id(device_id, &g_a2dp_addr);

    if (on)
    {
        // bta_avrcp_send_play(&g_a2dp_addr);
        app_audio_notify_focus_changed(focus, AUDIOFOCUS_GAIN);
        // audio_player_play(AUDIO_STREAM_MUSIC, &audio_device);
    }
    else
    {
        app_audio_notify_focus_changed(focus, AUDIOFOCUS_LOSS_TRANSIENT);
        bta_avrcp_send_pause(&g_a2dp_addr);
        // audio_player_playback_stop(AUDIO_STREAM_MUSIC, &audio_device);
    }

    TRACE(0, "Speaker bis set A2DP device %d %d", device_id, on);
}

static void app_bta_set_lea_stream_state(bool on)
{
    uint8_t con_lid = app_audio_adm_get_le_audio_active_device();
    audio_focus_req_info_t* focus = app_audio_get_curr_audio_focus();
    if (focus == NULL || con_lid == BT_DEVICE_INVALID_ID)
    {
        TRACE(0, "Speaker no active focus/device %p %d", focus, con_lid);
        return;
    }

    if (focus->device_info.audio_type != AUDIO_TYPE_LE_AUDIO)
    {
        TRACE(0, "Speaker no le audio focus!");
        return;
    }

    if (on)
    {
        app_audio_notify_focus_changed(focus, AUDIOFOCUS_GAIN);
        // app_audio_control_media_play();
    }
    else
    {
        app_audio_notify_focus_changed(focus, AUDIOFOCUS_LOSS_TRANSIENT);
        app_audio_control_media_pause();
    }

    TRACE(0, "Speaker set LEA device %d %d", con_lid, on);
}

void app_bta_source_switch_audio_type(bta_input_audio_type audio_type)
{
    if (g_audio_type == audio_type)
    {
        TRACE(0, "Speaker same to current audio type %d", g_audio_type);
        return;
    }

    switch (audio_type)
    {
        case BTA_AUDIO_TYPE_LINEIN:
            app_bta_set_a2dp_stream_state(false);
            app_bta_set_lea_stream_state(false);
            usb_audio_disallow_codec_playback(NULL);
        break;
        case BTA_AUDIO_TYPE_USB:
            app_bta_set_a2dp_stream_state(false);
            app_bta_set_lea_stream_state(false);
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_STOP, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
        break;
        case BTA_AUDIO_TYPE_A2DP:
            app_bta_set_lea_stream_state(false);
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_STOP, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
            usb_audio_disallow_codec_playback(NULL);
        break;
        case BTA_AUDIO_TYPE_LEA_UC:
            app_bta_set_a2dp_stream_state(false);
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_STOP, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
            usb_audio_disallow_codec_playback(NULL);
        break;
        default:
        break;
    }

    TRACE(0, "Speaker switch audio_type form %d to %d", g_audio_type, audio_type);
    g_audio_type = audio_type;
    osDelay(200);
    switch (audio_type)
    {
        case BTA_AUDIO_TYPE_LINEIN:
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_START, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
        break;
        case BTA_AUDIO_TYPE_USB:
            usb_audio_allow_codec_playback();
        break;
        case BTA_AUDIO_TYPE_A2DP:
            app_bta_set_a2dp_stream_state(true);
            bta_avrcp_send_play(&g_a2dp_addr);
        break;
        case BTA_AUDIO_TYPE_LEA_UC:
            app_bta_set_lea_stream_state(true);
        break;
        default:
            TRACE(0, "Speaker not support switch audio_type:%d", audio_type);
        break;
    }
}

void app_bta_bis_source_switch_audio_type(bta_input_audio_type audio_type)
{
    if (g_bis_audio_type == audio_type)
    {
        TRACE(0, "Speaker bis same to current audio type %d", g_bis_audio_type);
        return;
    }

    switch (audio_type)
    {
        case BTA_AUDIO_TYPE_LINEIN:
            app_bta_set_a2dp_stream_state(false);
            usb_audio_disallow_codec_playback(NULL);
        break;
        case BTA_AUDIO_TYPE_USB:
            app_bta_set_a2dp_stream_state(false);
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_STOP, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
        break;
        case BTA_AUDIO_TYPE_A2DP:
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_STOP, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
            usb_audio_disallow_codec_playback(NULL);
        break;
        default:
        break;
    }

    app_bta_bis_source_close();

    TRACE(0, "Speaker bis switch audio_type form %d to %d", g_bis_audio_type, audio_type);
    app_bta_bis_src_set_audio_type(audio_type);
    osDelay(500);
    app_bta_bis_source_open();
    switch (audio_type)
    {
        case BTA_AUDIO_TYPE_LINEIN:
#ifdef AUDIO_LINEIN
            app_audio_manager_sendrequest(APP_BT_STREAM_MANAGER_START, BT_STREAM_LINEIN, BT_DEVICE_ID_1, 0);
#endif
        break;
        case BTA_AUDIO_TYPE_USB:
            usb_audio_allow_codec_playback();
        break;
        case BTA_AUDIO_TYPE_A2DP:
            app_bta_set_a2dp_stream_state(true);
            bta_avrcp_send_play(&g_a2dp_addr);
        break;
        default:
            TRACE(0, "Speaker bis not support switch audio_type:%d", audio_type);
        break;
    }
}

#endif
