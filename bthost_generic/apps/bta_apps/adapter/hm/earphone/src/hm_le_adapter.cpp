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

#include "string.h"

#include "bes_hm_lib_adapter.h"
#include "bes_hm_adapt_svc_base.h"
#include "bes_hm_adapt_logger.h"
#include "bes_hm_adapt_ui.h"
#include "bes_hm_adapt_if.h"

#include "nvrecord_ble.h"
#include "gfps_ble.h"

#include "bt_lea_types.h"
#include "bta_ble_api.h"
#include "bta_normal_ux_api.h"

#if defined (ANCC_ENABLED)
#include "app_ble_ancc.h"
#endif /* ANCC_ENABLED */

#define HM_LE_STEREO_RECORDING_SRC_LOCATION_BF (0x00000003)

#define HM_LOG_LEVEL HM_LOG_LEVEL_DEBUG
#define HM_LOG_TAG "HM_LE"

// call_id range is 1-255 (0 is reserved per CCP spec); index 0 unused
#define HM_LEA_CALL_ID_MAX  2   // mirrors AOB_COMMON_CALL_MAX_NB_IDS

// Per-call slot stored internally
typedef struct {
    uint8_t call_id;     // CCP call index (1-255); 0 = unused
    uint8_t call_state;  // hm_lea_call_state_e
    char call_uri[32];
    char call_friendly_name[32];
} hm_lea_call_slot_t;

// Per-device call table
typedef struct {
    hm_lea_call_slot_t slots[HM_LEA_CALL_ID_MAX];
    uint8_t            valid;
} hm_lea_call_table_t;

#define SMART_TX_COMPANY_ID (0x0094)

#define CODEC_FORMAT_mSBC   (0x05)
#define CODEC_FORMAT_LC3    (0x06)

hm_adapt_le_svc_info_t g_hm_adapt_le_svc_info[BLE_CONNECTION_MAX];

static hm_lea_call_table_t g_lea_call_table[BLE_CONNECTION_MAX];
static uint8_t local_rsi_val[6] = {0};
static bool smart_tx_connected[BLE_CONNECTION_MAX] = {0};
static uint16_t connhdl_idx_map[BLE_CONNECTION_MAX] = {0};

extern void hm_adapt_auracast_deleg_event_handler(const bt_lea_evt_packet_t *evt);

int hm_adapt_ble_set_device_config(const bt_ble_dev_cfg_t *p_cfg)
{
    return bta_ble_set_device_config(p_cfg);
}

static hm_lea_call_table_t *hm_adapt_get_table_by_con_lid(uint8_t con_lid)
{
    if (con_lid >= BLE_CONNECTION_MAX) {
        return NULL;
    }
    return &g_lea_call_table[con_lid];
}

// Find a slot by call_id; returns NULL if not found
static hm_lea_call_slot_t *hm_adapt_find_slot(hm_lea_call_table_t *tbl, uint8_t call_id)
{
    for (int i = 0; i < HM_LEA_CALL_ID_MAX; i++) {
        if (tbl->slots[i].call_id == call_id) {
            return &tbl->slots[i];
        }
    }
    return NULL;
}

static hm_lea_call_slot_t *hm_adapt_get_call_by_ids(uint8_t con_lid, uint8_t call_id)
{
    hm_lea_call_table_t *table = hm_adapt_get_table_by_con_lid(con_lid);

    if (table == NULL)
    {
        return NULL;
    }

    return hm_adapt_find_slot(table, call_id);
}

// Find a free slot (call_id == 0)
static hm_lea_call_slot_t *hm_adapt_alloc_slot(hm_lea_call_table_t *tbl)
{
    for (int i = 0; i < HM_LEA_CALL_ID_MAX; i++) {
        if (tbl->slots[i].call_id == 0) {
            return &tbl->slots[i];
        }
    }
    return NULL;
}

static uint8_t hm_adapt_addr_to_con_lid(const ble_bdaddr_t *addr)
{
    uint16_t connhdl = bta_ble_get_conhdl_by_addr(addr);

    if (connhdl == BT_INVALID_HANDLE)
    {
        return BT_INVALID_DEVICE_ID;
    }

    for (uint8_t con_lid = 0; con_lid < BLE_CONNECTION_MAX; con_lid++)
    {
        if (connhdl_idx_map[con_lid] == connhdl)
        {
            return con_lid;
        }
    }

    return BT_INVALID_DEVICE_ID;
}

static void hm_adapt_on_ble_connected(uint8_t conidx, uint16_t connhdl)
{
    connhdl_idx_map[conidx] = connhdl;
}

static void hm_adapt_on_ble_disconnected(uint8_t conidx)
{
    connhdl_idx_map[conidx] = BT_INVALID_HANDLE;
    smart_tx_connected[conidx] = false;
}

static void hm_adapt_lea_call_state_init(void)
{
    memset(g_lea_call_table, 0, sizeof(g_lea_call_table));

    uint8_t con_lid = 0;
    uint8_t call_idx = 0;

    for (con_lid = 0; con_lid < BLE_CONNECTION_MAX; con_lid++)
    {
        hm_lea_call_table_t *tbl = hm_adapt_get_table_by_con_lid(con_lid);

        for (call_idx = 0; call_idx < HM_LEA_CALL_ID_MAX; call_idx++)
        {
            tbl->slots[call_idx].call_state = HM_LEA_CALL_STATE_IDLE;
        }
    }
}

static void hm_adapt_lea_call_update(uint8_t con_lid, uint8_t call_id, uint8_t call_state)
{
    hm_lea_call_table_t *tbl = hm_adapt_get_table_by_con_lid(con_lid);
    if (!tbl) {
        return;
    }

    tbl->valid = 1;

    if (call_state == HM_LEA_CALL_STATE_IDLE) {
        // Remove the slot when call goes idle
        hm_lea_call_slot_t *slot = hm_adapt_find_slot(tbl, call_id);
        if (slot) {
            memset(slot, 0, sizeof(hm_lea_call_slot_t));
            slot->call_state = HM_LEA_CALL_STATE_IDLE;
        }
        return;
    }

    hm_lea_call_slot_t *slot = hm_adapt_find_slot(tbl, call_id);
    if (!slot) {
        slot = hm_adapt_alloc_slot(tbl);
    }
    if (slot) {
        slot->call_id    = call_id;
        slot->call_state = call_state;
    }
}

static void hm_adapt_lea_call_value_update(uint8_t con_lid, uint8_t call_id, bool is_uri, const uint8_t *val, uint16_t len)
{
    hm_lea_call_table_t *tbl = hm_adapt_get_table_by_con_lid(con_lid);
    if (!tbl) {
        return;
    }

    if (len == 0 || val == NULL) {
        return;
    }

    tbl->valid = 1;

    hm_lea_call_slot_t *slot = hm_adapt_find_slot(tbl, call_id);
    if (!slot) {
        slot = hm_adapt_alloc_slot(tbl);
    }
    if (slot) {
        slot->call_id    = call_id;
        if (is_uri == true) {
            memcpy(slot->call_uri, val, MIN(len, 32 - 1));
            slot->call_uri[MIN(len, 32 - 1)] = 0;
        } else {
            memcpy(slot->call_friendly_name, val, MIN(len, 32 - 1));
            slot->call_friendly_name[MIN(len, 32 - 1)] = 0;
        }
    }
}

static void hm_adapt_clear_lea_call_state(uint8_t con_lid)
{
    uint8_t call_idx = 0;
    hm_lea_call_table_t *tbl = hm_adapt_get_table_by_con_lid(con_lid);
    if (tbl) {
        memset(tbl, 0, sizeof(hm_lea_call_table_t));
        for (call_idx = 0; call_idx < HM_LEA_CALL_ID_MAX; call_idx++){
            tbl->slots[call_idx].call_state = HM_LEA_CALL_STATE_IDLE;
        }
    }
}

static uint8_t hm_adapt_get_com_call_state(ble_bdaddr_t *addr, uint8_t call_id[2])
{
    uint8_t con_lid = hm_adapt_addr_to_con_lid(addr);
    hm_lea_call_table_t *tbl = hm_adapt_get_table_by_con_lid(con_lid);

    if (tbl == NULL)
    {
        return HM_LEA_COM_CALL_STATE_IDLE;
    }

    uint8_t count = 0;
    uint8_t call_state_a = HM_LEA_CALL_STATE_IDLE;
    uint8_t call_state_b = HM_LEA_CALL_STATE_IDLE;
    uint8_t call_state = HM_LEA_CALL_STATE_IDLE;
    uint8_t state = 0;
    uint8_t call_id_tmp = 0;

    memset(call_id, 0, 2);

    for (uint8_t i = 0; i < HM_LEA_CALL_ID_MAX; i++)
    {
        state = tbl->slots[i].call_state;

        if (state != HM_LEA_CALL_STATE_IDLE)
        {
            count = count + 1;

            if (count == 1)
            {
                call_state_a = state;
                call_id[0] = tbl->slots[i].call_id;
            }

            if (count == 2)
            {
                call_state_b = state;
                call_id[1] = tbl->slots[i].call_id;
            }
        }
    }

    if (count == 1)
    {
        call_state = call_state_a;
    }

    if (count == 2)
    {
        if((call_state_a == HM_LEA_CALL_STATE_INCOMING && call_state_b == HM_LEA_CALL_STATE_ACTIVE))
        {
            call_state = HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING;
            call_id_tmp = call_id[0];
            call_id[0] = call_id[1];
            call_id[1] = call_id_tmp;
        }

        if((call_state_a == HM_LEA_CALL_STATE_ACTIVE && call_state_b == HM_LEA_CALL_STATE_INCOMING))
        {
            call_state = HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING;
        }

        if((call_state_a == HM_LEA_CALL_STATE_LOCAL_HELD && call_state_b == HM_LEA_CALL_STATE_ACTIVE))
        {
            call_id_tmp = call_id[0];
            call_id[0] = call_id[1];
            call_id[1] = call_id_tmp;
            call_state = HM_LEA_COM_CALL_STATE_TRREE_WAY_HOLD_CALLING;
        }

        if((call_state_a == HM_LEA_CALL_STATE_ACTIVE && call_state_b == HM_LEA_CALL_STATE_LOCAL_HELD))
        {
            call_state = HM_LEA_COM_CALL_STATE_TRREE_WAY_HOLD_CALLING;
        }

        // Held call + new incoming call: 3-way incoming.
        // Convention: call_id[0] = existing (held) call, call_id[1] = incoming call.
        if((call_state_a == HM_LEA_CALL_STATE_LOCAL_HELD && call_state_b == HM_LEA_CALL_STATE_INCOMING))
        {
            call_state = HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING;
        }

        // Incoming call allocated before the held call: swap call_id so that
        // call_id[0] = held call, call_id[1] = incoming call (same convention
        // as the INCOMING + ACTIVE branch above).
        if((call_state_a == HM_LEA_CALL_STATE_INCOMING && call_state_b == HM_LEA_CALL_STATE_LOCAL_HELD))
        {
            call_id_tmp = call_id[0];
            call_id[0] = call_id[1];
            call_id[1] = call_id_tmp;
            call_state = HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING;
        }
    }

    HM_LOG_I("%s call_state(%d ), A %d b %d", __func__, call_state,call_state_a,call_state_b);

    return call_state;
}

static void hm_adapt_lea_connection_state_cb(uint8_t con_lid, bt_lea_conn_state_t state)
{
    switch (state.acl_state)
    {
    case BT_LEA_ACL_CONNECTED:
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
            hm_adapt_clear_lea_call_state(con_lid);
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

static void hm_adapt_lea_mcp_char_value_changed_cb(uint8_t con_lid, uint8_t char_type, const uint8_t *data, uint16_t len)
{
    hm_bt_media_info_t *info = NULL;
    HM_LOG_D("[hm_adapt mcp] %s char type=%d", __func__, char_type);

    // ble_bdaddr_t ble_addr;
    // bta_ble_get_addr_by_conidx(event->p.connect_bond_handled.conidx, &ble_addr);

    if (char_type == BT_LEA_MCP_CHAR_TYPE_MEDIA_STATE)
    {
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_MEDIA_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, (len ? *data : 0)));

        return;
    }

    if (char_type == BT_LEA_MCP_CHAR_TYPE_TRACK_TITLE)
    {
        if ((con_lid < BLE_CONNECTION_MAX) && smart_tx_connected[con_lid])
        {
            HM_LOG_I("%s ignore media info from smart tx, con_lid=%d", __func__, con_lid);
            return;
        }

        info = (hm_bt_media_info_t *)hm_adapt_zalloc(sizeof(hm_bt_media_info_t));
        if (info == NULL)
        {
            return;
        }

        info->device_id = con_lid;

        memcpy(info->title, data, MIN(len, HM_BT_MEDIA_TITLE_MAX_LEN - 1));
        info->title[MIN(len, HM_BT_MEDIA_TITLE_MAX_LEN - 1)] = 0;
        info->artist[0] =  0;
        info->album[0] = 0;

    
        /* Register the allocated media info node in the shared AVRCP ID3 alloc list.
         * Without this, hm_adapt_avrcp_id3_free_media_info() called by the lib layer
         * would fail to find the node and leak the memory, eventually causing OOM. */
        hm_adapt_avrcp_id3_alloc_init();

        if (hm_adapt_avrcp_id3_alloc_is_full())
        {
            HM_LOG_E("%s avrcp id3 alloc cnt reach max, drop", __func__);
            hm_adapt_free(info);
            return;
        }

        hm_adapt_avrcp_id3_alloc_add(info);

        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BT_CONTROL_MEDIA_INFO_UPDATE, (uint32_t)info);

        return;
    }
}

static void hm_adapt_lea_ccp_char_value_changed_cb(uint8_t con_lid, uint8_t call_id,
                                                   uint8_t char_type, const uint8_t *data, uint16_t len)
{
    if (char_type == BT_LEA_CCP_CHAR_TYPE_CALL_FRIENDLY_NAME)
    {
        hm_adapt_lea_call_value_update(con_lid, call_id, false, data, len);
    }
    else if (char_type == BT_LEA_CCP_CHAR_TYPE_INCOMING_CALL)
    {
        hm_adapt_lea_call_value_update(con_lid, call_id, true, data, len);
    }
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
    hm_adapt_clear_lea_call_state(con_lid);
    HM_ADAPT_LE_SVC_STATE_SET(con_lid, HM_ADAPT_SVC_TYPE_CCP, HM_ADAPT_SVC_STATE_DISCONNECTED);
    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_LEA_CALL_DISCONNECTED, con_lid);
}

static void hm_adapt_lea_call_state_changed_cb(uint8_t con_lid, uint8_t call_id, uint8_t call_state)
{
    hm_adapt_lea_call_update(con_lid, call_id, call_state);
    hm_lea_call_slot_t *call_slot = hm_adapt_get_call_by_ids(con_lid, call_id);
    HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_LEA_CALL_STATE_UPDATE, HM_ADAPT_PARAM_2_8BITS_TO_16BITS(con_lid, call_state), call_id);

    // Send the phone number to HM lib layer first
    hm_adapt_pbap_alloc_init();

    if (hm_adapt_pbap_alloc_is_full())
    {
        HM_LOG_E("%s mcp alloc cnt reach max, drop", __func__);
    }
    else if (call_slot == NULL)
    {
        HM_LOG_E("%s call slot is NULL, drop", __func__);
    }
    else
    {
        uint8_t tel_num_len = strlen(call_slot->call_uri);
        uint8_t name_len = strlen(call_slot->call_friendly_name);
        // node layout: [1B name_len] + [name] + [\0] + [1B tel_len] + [tel] + [\0]
        uint16_t node_size = sizeof(name_len) + name_len + 1 + sizeof(tel_num_len) + tel_num_len + 1;
        uint8_t *node = (uint8_t *)hm_adapt_malloc(node_size);
        if (node == NULL)
        {
            HM_LOG_E("%s oom tel_len = %d, name_len = %d", __func__, tel_num_len, name_len);
        }
        else
        {
            node[0] = name_len;
            memcpy(node + sizeof(name_len), call_slot->call_friendly_name, name_len);
            node[sizeof(name_len) + name_len] = '\0';
            node[sizeof(name_len) + name_len + 1] = tel_num_len;
            memcpy(node + sizeof(name_len) + name_len + 1 + sizeof(tel_num_len), call_slot->call_uri, tel_num_len);
            node[sizeof(name_len) + name_len + 1 + sizeof(tel_num_len) + tel_num_len] = '\0';
            hm_adapt_pbap_alloc_add(node);

            HM_LOG_I("URI: %s", call_slot->call_uri);
            HM_LOG_I("FN: %s", call_slot->call_friendly_name);

            HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_BT_PBAP,
                                    HM_LIB_BT_PBAP_DATA_UPDATE,
                                    (uint32_t)node,
                                    con_lid);
        }
    }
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

static void hm_adapt_lea_csip_rsi_value_ind_cb(const uint8_t *p_rsi)
{
    if (p_rsi == NULL)
    {
        return;
    }

    HM_LOG_I("rsi: %x:%x:%x:xx:xx:xx", p_rsi[0], p_rsi[1], p_rsi[2]);
    memcpy(local_rsi_val, p_rsi, sizeof(local_rsi_val));
}

static void hm_adapt_lea_ase_codec_cfg_value_ind_cb(const uint8_t codec)
{
    switch (codec) {
        case CODEC_FORMAT_mSBC:
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AUDIO_DECODER_TYPE, HM_CODEC_TYPE_mSBC);
            break;
        case CODEC_FORMAT_LC3:
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AUDIO_DECODER_TYPE, HM_CODEC_TYPE_LC3);
            break;
        default:
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AUDIO_DECODER_TYPE, HM_CODEC_TYPE_UNKNOWN);
            break;
    }
}

static void hm_adapt_lea_ase_state_ind_cb(uint8_t con_lid, uint8_t curr_ase_state)
{
    uint16_t connhdl = bta_ble_get_conhdl_by_conidx(con_lid);

    HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_LEA_ASE_STATE, (uint32_t)connhdl, (uint32_t)curr_ase_state);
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
        hm_adapt_lea_mcp_char_value_changed_cb(p_evt_pkt->lea_mcp_mcc_char_value.con_lid,
                                               p_evt_pkt->lea_mcp_mcc_char_value.char_type,
                                               p_evt_pkt->lea_mcp_mcc_char_value.val,
                                               p_evt_pkt->lea_mcp_mcc_char_value.val_len);
    }
    break;
    case BT_LEA_EVT_VOL_CHANGED:
    {
        hm_adapt_lea_volume_changed_cb(p_evt_pkt->lea_vol_changed.con_lid, p_evt_pkt->lea_vol_changed.volume);
    }
    break;
    case BT_LEA_EVT_CALL_STATE_CHANGE:
    {
        hm_adapt_lea_call_state_changed_cb(
            p_evt_pkt->lea_call_state_change.con_lid,
            p_evt_pkt->lea_call_state_change.param->call_id,
            p_evt_pkt->lea_call_state_change.param->state
        );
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
    case BT_LEA_EVT_CALL_INCOMING_NUM_INF_IND:
    {
        hm_adapt_lea_ccp_char_value_changed_cb(p_evt_pkt->lea_call_incoming_num_inf_ind.con_lid,
                                               p_evt_pkt->lea_call_incoming_num_inf_ind.call_id,
                                               BT_LEA_CCP_CHAR_TYPE_INCOMING_CALL,
                                               p_evt_pkt->lea_call_incoming_num_inf_ind.p_url,
                                               p_evt_pkt->lea_call_incoming_num_inf_ind.url_len);
    }
    break;
    case BT_LEA_EVT_CCP_TBC_CHAR_VALUE_IND:
    {
        hm_adapt_lea_ccp_char_value_changed_cb(p_evt_pkt->lea_ccp_tbc_char_value_ind.con_lid,
                                               p_evt_pkt->lea_ccp_tbc_char_value_ind.call_id,
                                               p_evt_pkt->lea_ccp_tbc_char_value_ind.char_type,
                                               p_evt_pkt->lea_ccp_tbc_char_value_ind.val,
                                               p_evt_pkt->lea_ccp_tbc_char_value_ind.val_len);
    }
    break;
    case BT_LEA_EVT_CSIP_RSI_VALUE_IND:
    {
        hm_adapt_lea_csip_rsi_value_ind_cb(p_evt_pkt->lea_csip_rsi_value_ind.p_rsi);
    }
    break;
    case BT_LEA_EVT_BIS_DELEGE_SOURCE_ADD_IND:
    case BT_LEA_EVT_BIS_DELEGE_SOURCE_UPD_IND:
    case BT_LEA_EVT_BIS_DELEGE_SOURCE_RM_IND:
    case BT_LEA_EVT_BIS_SINK_STATUS_IND:
    case BT_LEA_EVT_BIS_SINK_STREAM_START_IND:
    case BT_LEA_EVT_BIS_SINK_STREAM_STOP_IND:
    case BT_LEA_EVT_BIS_SINK_PA_INFO_IND:
    {
        hm_adapt_auracast_deleg_event_handler(p_evt_pkt);
    }
    break;
    case BT_LEA_EVT_ASE_CODEC_CFG_VALUE_IND:
    {
        hm_adapt_lea_ase_codec_cfg_value_ind_cb(p_evt_pkt->lea_ase_codec_cfg_value_ind.codec_id.codec_id[0]);
    }
    break;
    case BT_LEA_EVT_STREAM_STATUS_CHANGED:
    {
        hm_adapt_lea_ase_state_ind_cb(p_evt_pkt->lea_stream_state.con_lid, p_evt_pkt->lea_stream_state.curr_state);
    }
    break;
    default:
    {
    }
    break;
    }
}

static uint8_t hm_adapter_lea_adv_data_prepare_cb(uint8_t *p_data, uint8_t max_len) {
    uint8_t adv_data[] = { HM_DUAL_MODE_ADV_EXTRA_DATA };
    memcpy(p_data, adv_data, sizeof(adv_data));
    return sizeof(adv_data);
}

#endif // * BLE_AUDIO_ENABLED

#if defined (ANCC_ENABLED)

#include "list.h"
#define HM_ADAPT_ANCS_ALLOC_MAX_COUNT 5
static list_t *g_ancs_alloc_list = NULL;
static uint8_t g_ancs_last_evt_id = 0xFF;
static uint8_t g_ancs_last_category_count = 0;

typedef struct
{
    uint16_t connhdl;
    uint16_t data_len;
    uint8_t data[0];
} hm_adapt_ancc_note_t;


static void hm_adapt_ble_ancc_connected_cb(uint16_t connhdl)
{
    HM_LOG_I("%s connhdl = 0x%x connected", __func__, connhdl);

    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BLE_ANCS, HM_LIB_BLE_ANCS_CONNECTED);
}

static void hm_adapt_ble_ancc_disconnected_cb(uint16_t connhdl, app_ancc_disconn_reason_e reason)
{
    HM_LOG_I("%s connhdl = 0x%x disconnected, reason = %d", __func__, connhdl, reason);

    HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BLE_ANCS, HM_LIB_BLE_ANCS_DISCONNECTED);
}

static void hm_adapt_ble_ancc_notify_source_cb(uint16_t connhdl, const app_ancc_notification_info_t *info)
{
    HM_LOG_I("%s connhdl = 0x%x ntf src evt = %d uid=%u", __func__, connhdl,
             (info ? info->evt_id : 0xFF), (info ? info->ntf_uid : 0U));

    if (info == NULL)
    {
        return;
    }

    g_ancs_last_evt_id = info->evt_id;
    g_ancs_last_category_count = info->category_count;

    HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_ANCS,
                            HM_LIB_BLE_ANCS_NOTIFY_UPDATE,
                            info->evt_id,
                            info->category_count,
                            info->ntf_uid);
}

static void ancs_alloc_free_cb(void *data)
{
    hm_adapt_ancc_note_t *node = (hm_adapt_ancc_note_t *)data;
    node->data_len = 0;
    hm_adapt_free(data);
}

static bool ancs_alloc_list_find_cmp(const void *src_data, const void *dst_data)
{
    return src_data == dst_data;
}

static void hm_adapt_ancs_alloc_init(void)
{
    if (g_ancs_alloc_list == NULL) {
        list_init();
        g_ancs_alloc_list = list_new(ancs_alloc_free_cb, NULL, NULL);
    }
}

static bool hm_adapt_ancs_alloc_is_full(void)
{
    return g_ancs_alloc_list ? (list_length(g_ancs_alloc_list) >= HM_ADAPT_ANCS_ALLOC_MAX_COUNT) : false;
}

static bool hm_adapt_ancs_alloc_add(void *node)
{
    if (g_ancs_alloc_list == NULL) {
        hm_adapt_ancs_alloc_init();
    }
    return list_append(g_ancs_alloc_list, node);
}

static bool hm_adapt_ancs_alloc_remove(void *node)
{
    if (g_ancs_alloc_list == NULL) {
        return false;
    }
    return list_remove(g_ancs_alloc_list, node);
}

static bool hm_adapt_ancs_alloc_find(void *node)
{
    if (g_ancs_alloc_list == NULL) {
        return false;
    }
    return list_find(g_ancs_alloc_list, ancs_alloc_list_find_cmp, node) != NULL;
}

void hm_adapt_ancs_alloc_deinit(void)
{
    if (g_ancs_alloc_list != NULL) {
        list_free(g_ancs_alloc_list);
        g_ancs_alloc_list = NULL;
    }
}

static void hm_adapt_ble_ancc_data_source_cb(uint16_t connhdl, uint8_t cmd_id, const uint8_t *data, uint16_t len)
{
    HM_LOG_I("%s connhdl = 0x%x data src cmd = %d", __func__, connhdl, cmd_id);

    hm_adapt_ancs_alloc_init();

    if (hm_adapt_ancs_alloc_is_full())
    {
        HM_LOG_E("%s alloc cnt(%d) reach max, drop", __func__, HM_ADAPT_ANCS_ALLOC_MAX_COUNT);
        return;
    }

    hm_adapt_ancc_note_t *node = (hm_adapt_ancc_note_t *)hm_adapt_malloc(len + sizeof(hm_adapt_ancc_note_t));

    if (node == NULL)
    {
        HM_LOG_E("%s oom len = %d", __func__, len);
        return;
    }

    node->connhdl = connhdl;
    node->data_len = len ? len : 1;
    memcpy(node->data, data, len);

    hm_adapt_ancs_alloc_add(node);

    HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_ANCS,
                            HM_LIB_BLE_ANCS_DATA_UPDATE,
                            (uint32_t)node,
                            g_ancs_last_evt_id,
                            g_ancs_last_category_count);
}

static const app_ancc_callback_t hm_adapt_ble_ancc_cbs =
{
    .on_connected = hm_adapt_ble_ancc_connected_cb,
    .on_disconnected = hm_adapt_ble_ancc_disconnected_cb,
    .on_ntf_source = hm_adapt_ble_ancc_notify_source_cb,
    .on_data_source = hm_adapt_ble_ancc_data_source_cb,
};

static void hm_adapt_le_ancc_event_handler_init(void)
{
    app_ble_ancc_register_callback(&hm_adapt_ble_ancc_cbs);
}
#endif /// ANCC_ENABLED

uint8_t hm_adapt_le_ancs_get_data_info(uint32_t data_handle, uint16_t *p_len_ret, uint8_t **pp_data_ret)
{
#if defined (ANCC_ENABLED)
    if (data_handle == 0 || p_len_ret == NULL || pp_data_ret == NULL)
    {
        return HM_BLUETOOTH_ERROR_FAILED;
    }

    hm_adapt_ancc_note_t *node = (hm_adapt_ancc_note_t *)data_handle;

    if (!hm_adapt_ancs_alloc_find(node))
    {
        HM_LOG_E("%s data_handle 0x%x not in alloc list", __func__, data_handle);
        return HM_BLUETOOTH_ERROR_FAILED;
    }

    *p_len_ret = node->data_len;
    *pp_data_ret = node->data;

    return HM_BLUETOOTH_SUCCESS;
#else
    return HM_BLUETOOTH_ERROR_FAILED;
#endif
}

uint8_t hm_adapt_le_ancs_free_data_info(uint32_t data_handle)
{
#if defined (ANCC_ENABLED)
    if (data_handle == 0)
    {
        return HM_BLUETOOTH_ERROR_FAILED;
    }

    hm_adapt_ancc_note_t *node = (hm_adapt_ancc_note_t *)data_handle;

    if (!hm_adapt_ancs_alloc_find(node))
    {
        HM_LOG_E("%s data_handle 0x%x not in alloc list", __func__, data_handle);
        return HM_BLUETOOTH_ERROR_FAILED;
    }

    // Check len valid
    if (node->data_len == 0)
    {
        HM_LOG_E("%s data_handle 0x%x already freed", __func__, data_handle);
        return HM_BLUETOOTH_ERROR_FAILED;
    }

    app_ble_ancc_data_source_cfm(node->connhdl);

    // Remove from list (free_cb will set data_len=0 and call hm_adapt_free)
    hm_adapt_ancs_alloc_remove(node);

    return HM_BLUETOOTH_SUCCESS;
#else
    return HM_BLUETOOTH_ERROR_FAILED;
#endif
}

void hm_adapt_le_event_handler(bt_ble_conn_evt_t *event, void *output)
{
    switch (event->evt_type)
    {
        case BT_BLE_LINK_CONNECTED_EVENT:
        {
            hm_adapt_on_ble_connected(event->p.connect_handled.conidx, event->p.connect_handled.connhdl);
            HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_CONNECTED, event->p.connect_handled.connhdl,
                                    *((uint32_t *)&(event->p.connect_handled.peer_bdaddr.addr[2])),
                                    *((uint16_t *)&(event->p.connect_handled.peer_bdaddr.addr[0])),
                                    event->p.connect_handled.peer_bdaddr.addr_type);
        }
        break;
        case BT_BLE_CONNECT_BOND_FAIL_EVENT:
        {
            uint16_t connhdl = bta_ble_get_conhdl_by_conidx(event->p.connect_bond_handled.conidx);
            ble_bdaddr_t ble_addr;
            bta_ble_get_addr_by_conidx(event->p.connect_bond_handled.conidx, &ble_addr);
            HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_ENCRYPT, connhdl,
                                    *((uint32_t *)&(ble_addr.addr[2])),
                                    *((uint16_t *)&(ble_addr.addr[0])),
                                    false);
        }
        break;
        case BT_BLE_CONNECT_ENCRYPT_EVENT:
        {
            uint16_t connhdl = bta_ble_get_conhdl_by_conidx(event->p.connect_encrypt_handled.conidx);
            ble_bdaddr_t ble_addr;
            bta_ble_get_addr_by_conidx(event->p.connect_encrypt_handled.conidx, &ble_addr);
            HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_ENCRYPT, connhdl,
                                    *((uint32_t *)&(ble_addr.addr[2])),
                                    *((uint16_t *)&(ble_addr.addr[0])),
                                    true);
        }
        break;
        case BT_BLE_DISCONNECT_EVENT:
        {
            hm_adapt_on_ble_disconnected(event->p.disconnect_handled.conidx);
            HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_BLE_DISCONNECTED, event->p.disconnect_handled.connhdl,
                                    *((uint32_t *)&(event->p.disconnect_handled.peer_bdaddr.addr[2])),
                                    *((uint16_t *)&(event->p.disconnect_handled.peer_bdaddr.addr[0])),
                                    event->p.disconnect_handled.errCode);
        }
        break;
        case BT_BLE_CONN_PARAM_UPDATE_SUCCESSFUL_EVENT:
        {
            uint16_t connhdl = bta_ble_get_conhdl_by_conidx(event->p.conn_param_update_successful_handled.conidx);
            uint16_t conn_inerval = event->p.conn_param_update_successful_handled.con_interval;
            uint16_t conn_latency = event->p.conn_param_update_successful_handled.con_latency;
            uint16_t supervision_timeout = event->p.conn_param_update_successful_handled.sup_to;
            HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_BLE_CONN_PARAM_UPDATED,
                                    HM_ADAPT_PARAM_2_16BITS_TO_32BITS(connhdl, conn_inerval),
                                    HM_ADAPT_PARAM_2_16BITS_TO_32BITS(conn_latency, supervision_timeout));
        }
        break;
        case BT_BLE_MTU_EXECHANGE_EVENT:
        {
            uint16_t connhdl = bta_ble_get_conhdl_by_conidx(event->p.mtu_exec_handled.conidx);
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_BLE_MTU_EXCHANGE,
                                    HM_ADAPT_PARAM_2_16BITS_TO_32BITS(connhdl, event->p.mtu_exec_handled.mtu));
        }
        break;
        case BT_BLE_SMP_PAIRING_CMP_EVENT:
        {
            if (!event->p.pairing_cmp_handled.err_code)
            {
                uint16_t connhdl = bta_ble_get_conhdl_by_conidx(event->p.pairing_cmp_handled.conidx);
                ble_bdaddr_t ble_addr;
                bta_ble_get_addr_by_conidx(event->p.pairing_cmp_handled.conidx, &ble_addr);
                HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_BLE_PAIRING_DONE, connhdl,
                                        *((uint32_t *)&(ble_addr.addr[2])),
                                        *((uint16_t *)&(ble_addr.addr[0])));
            }
        }
        break;
        case BT_BLE_SMP_PAIRING_REQ_EVENT:
        {
            bool *p_need_auto_cfm = (bool *)(output);
            ble_bdaddr_t *addr = &(event->p.smp_pairing_request.peer_addr);
            uint8_t conidx = event->p.smp_pairing_request.conidx;

            if (smart_tx_connected[conidx] == true)
            {
                HM_LOG_I("%s d(%d) pairing smart tx handle", __func__, conidx);
                *p_need_auto_cfm = true;
                break;
            }

            if (bta_is_pairing_mode_enabled())
            {
                HM_LOG_I("%s d(%d) pairing ux handle", __func__, conidx);
                *p_need_auto_cfm = true;
                break;
            }

            if (gfps_is_in_subsequent_pair_mode() && gfps_ble_is_connected(conidx) == true)
            {
                HM_LOG_I("%s d(%d) pairing gfps handle", __func__, conidx);
                *p_need_auto_cfm = true;
                break;
            }

            HM_LOG_I("%s d(%d) pairing custom handle", __func__, conidx);
            *p_need_auto_cfm = false;
            uint32_t param0 = event->p.smp_pairing_request.connhdl;
            uint32_t param1 = (addr->addr[5] << 24) | (addr->addr[4] << 16) | (addr->addr[3] << 8) | addr->addr[2];
            uint32_t param2 = (addr->addr[1] << 8) | addr->addr[0];
            HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_BLE_REQUEST_PAIR, param0, param1, param2);
        }
        break;
        case BT_BLE_CONN_REMOTE_VERSION_EVENT:
        {
            if (event->p.remote_version.version.company_id == SMART_TX_COMPANY_ID)
            {
                smart_tx_connected[event->p.remote_version.conidx & 0xF] = true;

                ble_bdaddr_t ble_addr;
                bta_ble_get_addr_by_conidx(event->p.remote_version.conidx, &ble_addr);
                HM_LOG_I("%s d(%d) smart tx is connected", __func__, event->p.remote_version.conidx);
                bta_lea_allow_access_to_lea_services(&ble_addr);

                bta_lea_capa_set_audio_location(&ble_addr, BT_LEA_DIRECTION_SRC,
                                                HM_LE_STEREO_RECORDING_SRC_LOCATION_BF);
            }
        }
        break;
        case BT_BLE_PEER_DEVICE_NAME_EVENT:
        {
            const char *p_dev_name = event->p.peer_device_name.dev_name;

            if (p_dev_name != NULL)
            {
                HM_LOG_I("%s d(%d) peer dev name is %s", __func__, event->p.peer_device_name.conidx, p_dev_name);
            }
        }
        break;
        default:
        {
        }
        break;
    }
}

int hm_adapt_le_setup(void)
{
    bta_ble_register_event_callback(hm_adapt_le_event_handler);
#if BLE_AUDIO_ENABLED
    hm_adapt_lea_call_state_init();
    bta_lea_register_event_callback(hm_adapt_lea_event_handler);
    bta_lea_adv_customer_data_prepare_cb_register(hm_adapter_lea_adv_data_prepare_cb);
#endif
#if defined (ANCC_ENABLED)
    hm_adapt_le_ancc_event_handler_init();
#endif
    memset(connhdl_idx_map, 0xFF, sizeof(connhdl_idx_map));
    return 0;
}


/* >>>>>> >>>>>> HM Adapter API >>>>>> >>>>>> */

uint8_t hm_adapt_ble_get_local_addr(uint8_t *addr)
{
    if (NULL == addr) return 0xFF;
    ble_bdaddr_t bleAddr = { 0 };
    bta_ble_get_local_addr(&bleAddr);
    memcpy(addr, bleAddr.addr, BT_BD_ADDR_LEN);
    return 0;
}

uint8_t hm_adapt_ble_get_addr_by_devid(uint8_t conidx, uint8_t *addr, uint8_t *addr_type)
{
    bool success = false;
    ble_bdaddr_t bleAddr;

    if ((addr == NULL) || (addr_type == NULL)) {
        return 0;
    }

    success = bta_ble_get_addr_by_conidx(conidx, &bleAddr);
    if (!success)
    {
        return 0;
    }

    memcpy(addr, bleAddr.addr, BT_BD_ADDR_LEN);
    *addr_type = bleAddr.addr_type;

    return 1;
}

uint16_t hm_adapt_ble_get_conhdl_by_devid(uint8_t conidx)
{
    return bta_ble_get_conhdl_by_conidx(conidx);
}

uint8_t hm_adapt_ble_disconn(uint8_t *addr)
{
    HM_LOG_D("%s", __func__);
    bt_bdaddr_t bdaddr;
    memcpy(bdaddr.address, addr, BT_ADDRESS_LEN);
    hm_adapt_if_remove_lea_device(&bdaddr);
    return 0;
}


uint8_t hm_adapt_ble_force_disconnect(const uint8_t *addr, uint8_t addr_type)
{
    ble_bdaddr_t bleAddr = {0};

    memcpy(bleAddr.addr, addr, sizeof(bleAddr.addr));
    bleAddr.addr_type = addr_type;
    return (uint8_t)bta_ble_disconnect(&bleAddr);
}

uint8_t hm_adapt_ble_reconn(uint8_t *addr, uint8_t timeout)
{
    HM_LOG_D("%s", __func__);
    bt_bdaddr_t bdaddr;
    memcpy(bdaddr.address, addr, BT_ADDRESS_LEN);
    hm_adapt_if_connect_lea_device(&bdaddr, timeout * 1000);
    return 0;
}

#define HM_BLE_APP_ACTV_USER    (BT_BLE_GAP_ADV_ACTIVITY_USER_1)
#define HM_BLE_APP_ADV_USER     (BT_BLE_GAP_ADV_USER_BLE_CUSTOMER_0)

#define HM_BLE_DONGLE_ACTV_USER (BT_BLE_GAP_ADV_ACTIVITY_USER_2)
#define HM_BLE_DONGLE_ADV_USER  (BT_BLE_GAP_ADV_USER_BLE_CUSTOMER_1)

static bt_ble_gap_adv_type_t hm_adv_type_from_params(bool connectable, bool scannable, bool use_legacy_pdu)
{
    if (connectable && !scannable) {
        return use_legacy_pdu ? BT_GAP_ADV_TYPE_UNDIRECT : BT_GAP_ADV_TYPE_CONN_EXT_ADV;
    } else if (!connectable && scannable) {
        return BT_GAP_ADV_TYPE_NON_CONN_SCAN;
    } else if (connectable && scannable) {
        return BT_GAP_ADV_TYPE_UNDIRECT;
    } else {
        return BT_GAP_ADV_TYPE_NON_CONN_NON_SCAN;
    }
}

uint8_t hm_adapt_ble_appadv_set(const hm_ble_adv_param_t *param, const uint8_t *adv_data, uint8_t adv_data_len)
{
    if (param == NULL)
    {
        HM_LOG_E("%s param is NULL", __func__);
        return 0xFF;
    }
    if (adv_data_len > 256)
    {
        HM_LOG_E("%s data too long (%d bytes), cannot set", __func__, adv_data_len);
        return 0xFF;
    }
    bt_ble_gap_cus_adv_param_t adv_param = {
        .actv_user = HM_BLE_APP_ACTV_USER,
        .adv_user = HM_BLE_APP_ADV_USER,
        .own_addr_type = (param->own_addr_type == BLUETOOTH_ADDR_PUBLIC) ? BT_BLE_GAP_ADV_PUBLIC_STATIC : BT_BLE_GAP_ADV_RPA,
        .adv_interval_ms = param->adv_interval_ms,
        .adv_type = hm_adv_type_from_params(param->connectable, param->scannable, param->use_legacy_pdu),
        .adv_mode = param->use_legacy_pdu ? BT_GAP_ADV_MODE_LEGACY : BT_GAP_ADV_MODE_EXTENDED,
        .adv_data = adv_data,
        .adv_data_size = adv_data_len,
    };
    HM_LOG_D("%s connectable=%d scannable=%d use_legacy=%d adv_type=%d adv_mode=%d",
             __func__, param->connectable, param->scannable, param->use_legacy_pdu,
             adv_param.adv_type, adv_param.adv_mode);
    bta_ble_custom_adv_write_info(&adv_param);
    return 0;
}

uint8_t hm_adapt_ble_appadv_start(void)
{
    HM_LOG_D("%s", __func__);
    bta_ble_custom_adv_start(HM_BLE_APP_ACTV_USER);
    return 0;
}

uint8_t hm_adapt_ble_appadv_stop(void)
{
    HM_LOG_D("%s", __func__);
    bta_ble_custom_adv_stop(HM_BLE_APP_ACTV_USER);
    return 0;
}

uint8_t hm_adapt_ble_dongleadv_set(const hm_ble_adv_param_t *param, const uint8_t *adv_data, uint8_t adv_data_len)
{
    if (param == NULL)
    {
        HM_LOG_E("%s param is NULL", __func__);
        return 0xFF;
    }
    if (adv_data_len > 256)
    {
        HM_LOG_E("%s data too long (%d bytes), cannot set", __func__, adv_data_len);
        return 0xFF;
    }
    bt_ble_gap_cus_adv_param_t adv_param = {
        .actv_user = HM_BLE_DONGLE_ACTV_USER,
        .adv_user = HM_BLE_DONGLE_ADV_USER,
        .own_addr_type = (param->own_addr_type == BLUETOOTH_ADDR_PUBLIC) ? BT_BLE_GAP_ADV_PUBLIC_STATIC : BT_BLE_GAP_ADV_RPA,
        .adv_interval_ms = param->adv_interval_ms,
        .adv_type = hm_adv_type_from_params(param->connectable, param->scannable, param->use_legacy_pdu),
        .adv_mode = param->use_legacy_pdu ? BT_GAP_ADV_MODE_LEGACY : BT_GAP_ADV_MODE_EXTENDED,
        .adv_data = adv_data,
        .adv_data_size = adv_data_len,
    };
    HM_LOG_D("%s connectable=%d scannable=%d use_legacy=%d adv_type=%d adv_mode=%d",
             __func__, param->connectable, param->scannable, param->use_legacy_pdu,
             adv_param.adv_type, adv_param.adv_mode);
    bta_ble_custom_adv_write_info(&adv_param);
    return 0;
}

uint8_t hm_adapt_ble_dongleadv_start(void)
{
    HM_LOG_D("%s", __func__);
    bta_ble_custom_adv_start(HM_BLE_DONGLE_ACTV_USER);
    return 0;
}

uint8_t hm_adapt_ble_dongleadv_stop(void)
{
    HM_LOG_D("%s", __func__);
    bta_ble_custom_adv_stop(HM_BLE_DONGLE_ACTV_USER);
    return 0;
}

uint8_t hm_adapt_lea_music_operate(int (*func)(const ble_bdaddr_t *addr), const char *name)
{
    ble_bdaddr_t addr;
    int status = 0xFF;

    if (hm_adapt_if_get_active_lea_device(&addr))
    {
        status = func(&addr);
    }

    HM_LOG_D("%s %d", name, status);

    return status;
}

uint8_t hm_adapt_lea_music_play(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_play, __func__);
}

uint8_t hm_adapt_lea_music_pause(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_pause, __func__);
}

uint8_t hm_adapt_lea_music_forward(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_fast_fw, __func__);
}

uint8_t hm_adapt_lea_music_backward(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_fast_rw, __func__);
}

uint8_t hm_adapt_lea_volume_up(void)
{
    return hm_adapt_lea_music_operate(bta_lea_vcp_volume_up, __func__);
}

uint8_t hm_adapt_lea_volume_down(void)
{
    return hm_adapt_lea_music_operate(bta_lea_vcp_volume_down, __func__);
}

uint8_t hm_adapt_lea_next_track(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_next_track, __func__);
}

uint8_t hm_adapt_lea_prev_track(void)
{
    return hm_adapt_lea_music_operate(bta_lea_mcp_media_prev_track, __func__);
}

static uint8_t hm_adapt_lea_music_operate_by_addr(int (*func)(const ble_bdaddr_t *addr), const uint8_t *addr, const char *name)
{
    ble_bdaddr_t leaAddr;
    memcpy(leaAddr.addr, addr, BT_ADDRESS_LEN);
    leaAddr.addr_type = BT_ADDR_TYPE_PUBLIC;
    int status = func(&leaAddr);
    HM_LOG_D("%s %d", name, status);
    return status;
}

uint8_t hm_adapt_lea_music_play_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_mcp_media_play, addr, __func__);
}

uint8_t hm_adapt_lea_music_pause_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_mcp_media_pause, addr, __func__);
}

uint8_t hm_adapt_lea_next_track_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_mcp_media_next_track, addr, __func__);
}

uint8_t hm_adapt_lea_prev_track_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_mcp_media_prev_track, addr, __func__);
}

uint8_t hm_adapt_lea_set_vol(uint8_t le_vol)
{
    ble_bdaddr_t addr;
    int status = 0xFF;

    if (hm_adapt_if_get_active_lea_device(&addr))
    {
        status = bta_lea_vcp_volume_set_abs(&addr,le_vol);
    }
    return status;
}

uint8_t hm_adapt_lea_volume_up_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_vcp_volume_up, addr, __func__);
}

uint8_t hm_adapt_lea_volume_down_by_addr(const uint8_t *addr)
{
    return hm_adapt_lea_music_operate_by_addr(bta_lea_vcp_volume_down, addr, __func__);
}

uint8_t hm_adapt_lea_set_vol_by_addr(const uint8_t *addr, uint8_t le_vol)
{
    ble_bdaddr_t leaAddr;
    memcpy(leaAddr.addr, addr, BT_ADDRESS_LEN);
    leaAddr.addr_type = BT_ADDR_TYPE_PUBLIC;
    int status = bta_lea_vcp_volume_set_abs(&leaAddr, le_vol);
    HM_LOG_D("%s vol %d status %d", __func__, le_vol, status);
    return status;
}

uint8_t hm_adapt_lea_call(const uint8_t *addr, uint8_t addr_type, hm_lea_call_action_e action)
{
    int status;
    ble_bdaddr_t bleAddr = { 0 };

    memcpy(bleAddr.addr, addr, sizeof(bleAddr.addr));
    bleAddr.addr_type = addr_type;

    uint8_t call_id[2] = {0};
    uint8_t com_call_state = hm_adapt_get_com_call_state(&bleAddr, call_id);

    switch (action)
    {
    case HM_LEA_CALL_ACCEPT:
    {
        if (com_call_state == HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING)
        {
            status = bta_lea_ccp_call_answer(&bleAddr, call_id[1]);
        }
        else
        {
            status = bta_lea_ccp_call_answer(&bleAddr, call_id[0]);
        }
    }   break;
    case HM_LEA_CALL_TERMINATE:
    {
        status = bta_lea_ccp_call_terminate(&bleAddr, call_id[0]);
    }   break;
    case HM_LEA_CALL_LOCAL_HOLD:
    {
        status = bta_lea_ccp_call_hold(&bleAddr, call_id[0]);
    }   break;
    case HM_LEA_CALL_3WAY_TERMINATE_INCOMING:
    {
        if (com_call_state != HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING)
        {
            status = -1;
            break;
        }

        status = bta_lea_ccp_call_terminate(&bleAddr, call_id[1]);
    }   break;
    case HM_LEA_CALL_3WAY_TERMINATE_HOLD:
    {
        if (com_call_state != HM_LEA_COM_CALL_STATE_TRREE_WAY_HOLD_CALLING)
        {
            status = -1;
            break;
        }

        status = bta_lea_ccp_call_terminate(&bleAddr, call_id[1]);
    }   break;
    default:
    {
        status = -1;
        HM_LOG_W("%s invalid action %d", __func__, action);
    }   break;
    }

    return status ? HM_BLUETOOTH_ERROR_FAILED : HM_BLUETOOTH_SUCCESS;
}

uint8_t hm_adapt_set_ble(bool enable) //BT_BLE_ADV_SWITCH_USER_CUSTOM only allow use in here
{
    HM_LOG_D("%s enable %d", __func__,enable);
    bta_ble_force_switch_adv(BT_BLE_ADV_SWITCH_USER_CUSTOM, enable);
    return 0;
}

uint8_t hm_adapt_ble_rsp_pairing_request(uint16_t conhdl, bool accept)
{
    HM_LOG_D("%s accept %d", __func__, accept);
    ble_bdaddr_t ble_addr;
    bta_ble_get_addr_by_conhdl(conhdl, &ble_addr);
    bta_ble_send_pairing_rsp(&ble_addr, NULL, accept ? 0 : 0x08);
    return 0;
}

uint8_t hm_adapt_ble_get_local_rsi_value(uint8_t rsi[6])
{
    memcpy(rsi, local_rsi_val, sizeof(local_rsi_val));
    return 0;
}

uint8_t hm_adapt_lea_micp_set_mute(uint8_t mute)
{
    return (uint8_t)bta_lea_micp_set_mute(mute);
}

uint8_t hm_adapt_aud_lea_mute_status(const uint8_t *addr, uint8_t addr_type)
{
    ble_bdaddr_t bleAddr = {0};

    memcpy(bleAddr.addr, addr, sizeof(bleAddr.addr));
    bleAddr.addr_type = addr_type;
    return bta_lea_micp_get_mic_state(&bleAddr);
}

/* <<<<<< <<<<<< HM Adapter API <<<<<< <<<<<< */

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
