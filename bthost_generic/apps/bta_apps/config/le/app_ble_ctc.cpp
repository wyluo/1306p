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

#ifdef BLE_CTC_ENABLED

#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "bta_ble_api.h"
#include "bta_gatt_api.h"

#include "app_ble_ctc.h"

#include "hal_trace.h"

#ifndef TRACE
#define TRACE(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#endif

/* -----------------------------------------------------------------------
 * Per-connection state
 * --------------------------------------------------------------------- */
typedef enum app_ble_ctc_char_type
{
    APP_CTC_CHAR_CUR_TIME = 0,
    APP_CTC_CHAR_LOCAL_TIME,
    APP_CTC_CHAR_REF_TIME,
    APP_CTC_CHAR_MAX_NUM,
} app_ble_ctc_char_type_e;

typedef struct ctc_prf
{
    bt_gatt_prf_t head;
    bool in_use;

    bt_gatt_peer_serv_t *peer_service;
    bt_gatt_peer_char_t *peer_char[APP_CTC_CHAR_MAX_NUM];

    bool cccd_done;
} ctc_prf_t;

typedef struct app_ctc_env
{
    uint8_t  prf_id;
    const app_ctc_cb_t *p_cb;
    ctc_prf_t conn[BLE_CONNECTION_MAX];
} app_ctc_env_t;

static app_ctc_env_t s_ctc_env = {0};

/* -----------------------------------------------------------------------
 * Byte helpers (CTS 1.7: least significant octet first)
 * --------------------------------------------------------------------- */
static inline uint16_t ctc_get_u16_le(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

/* -----------------------------------------------------------------------
 * Profile slot helpers
 * --------------------------------------------------------------------- */
static ctc_prf_t *ctc_get_prf(uint16_t connhdl)
{
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_ctc_env.conn[i].in_use && s_ctc_env.conn[i].head.connhdl == connhdl)
        {
            return &s_ctc_env.conn[i];
        }
    }
    return NULL;
}

static ctc_prf_t *ctc_alloc_prf(const bt_gatt_prf_t *prf)
{
    /* Reuse the existing slot when this connection is already registered */
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_ctc_env.conn[i].in_use && s_ctc_env.conn[i].head.connhdl == prf->connhdl)
        {
            s_ctc_env.conn[i].head = *prf;
            return &s_ctc_env.conn[i];
        }
    }
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (!s_ctc_env.conn[i].in_use)
        {
            memset(&s_ctc_env.conn[i], 0, sizeof(ctc_prf_t));
            s_ctc_env.conn[i].in_use = true;
            s_ctc_env.conn[i].head   = *prf;
            return &s_ctc_env.conn[i];
        }
    }
    return NULL;
}

static void ctc_free_prf(ctc_prf_t *prf)
{
    memset(prf, 0, sizeof(ctc_prf_t));
}

/* -----------------------------------------------------------------------
 * Callback dispatch
 * --------------------------------------------------------------------- */
static void ctc_cb_discovered(uint16_t connhdl)
{
    if (s_ctc_env.p_cb != NULL && s_ctc_env.p_cb->cb_discovered != NULL)
    {
        s_ctc_env.p_cb->cb_discovered(connhdl);
    }
}

static void ctc_cb_time(uint16_t connhdl, const app_ctc_exact_time_t *time,
                        bool is_notification)
{
    if (s_ctc_env.p_cb != NULL && s_ctc_env.p_cb->cb_time != NULL)
    {
        s_ctc_env.p_cb->cb_time(connhdl, time, is_notification);
    }
}

static void ctc_cb_local_time(uint16_t connhdl, const app_ctc_local_time_t *local)
{
    if (s_ctc_env.p_cb != NULL && s_ctc_env.p_cb->cb_local_time != NULL)
    {
        s_ctc_env.p_cb->cb_local_time(connhdl, local);
    }
}

static void ctc_cb_ref_time(uint16_t connhdl, const app_ctc_ref_time_t *ref)
{
    if (s_ctc_env.p_cb != NULL && s_ctc_env.p_cb->cb_ref_time != NULL)
    {
        s_ctc_env.p_cb->cb_ref_time(connhdl, ref);
    }
}

/* -----------------------------------------------------------------------
 * Characteristic UUID matching
 * --------------------------------------------------------------------- */
static app_ble_ctc_char_type_e ctc_match_char_uuid(const bt_gatt_peer_char_t *c)
{
    bt_gatt_peer_char_uuid_t uuid = {0};

    bta_gattc_get_character_uuid(c, &uuid);

    if (uuid.uuid_le == NULL)
    {
        return APP_CTC_CHAR_MAX_NUM;
    }

    /* 16-bit UUID comparison on the little-endian byte pair */
    if (uuid.uuid_le != uuid.uuid_16_le)
    {
        return APP_CTC_CHAR_MAX_NUM; /* 128-bit UUID: not a CTS char */
    }

    uint16_t uuid16 = (uint16_t)uuid.uuid_16_le[0] |
                      ((uint16_t)uuid.uuid_16_le[1] << 8);

    switch (uuid16)
    {
        case APP_CTC_CHAR_CUR_TIME_UUID:   return APP_CTC_CHAR_CUR_TIME;
        case APP_CTC_CHAR_LOCAL_TIME_UUID: return APP_CTC_CHAR_LOCAL_TIME;
        case APP_CTC_CHAR_REF_TIME_UUID:   return APP_CTC_CHAR_REF_TIME;
        default:                           return APP_CTC_CHAR_MAX_NUM;
    }
}

/* -----------------------------------------------------------------------
 * Value parsing
 * --------------------------------------------------------------------- */

/* Current Time (CTS 3.1):
 * Exact Time 256 is 9 octets: year[0..1], month[2], day[3], hours[4],
 * minutes[5], seconds[6], day_of_week[7], fractions256[8].
 * A notification appends the Adjust Reason octet at value[9]
 * (10 octets total). */
static void ctc_parse_cur_time(ctc_prf_t *ctc, const uint8_t *value,
                               uint16_t len, bool is_notification)
{
    app_ctc_exact_time_t time = {0};

    if (len < 9)
    {
        return;
    }

    time.year         = ctc_get_u16_le(&value[0]);
    time.month        = value[2];
    time.day          = value[3];
    time.hours        = value[4];
    time.minutes      = value[5];
    time.seconds      = value[6];
    time.day_of_week  = value[7];
    time.fractions256 = value[8];
    time.adjust_reason = (len >= 10) ? value[9] : 0;

    ctc_cb_time(ctc->head.connhdl, &time, is_notification);
}

/* Local Time Information (2 octets): [Time_Zone s8][DST_Offset u8] */
static void ctc_parse_local_time(ctc_prf_t *ctc, const uint8_t *value, uint16_t len)
{
    app_ctc_local_time_t local = {0};

    if (len < 2)
    {
        return;
    }

    local.time_zone  = (int8_t)value[0];
    local.dst_offset = value[1];

    ctc_cb_local_time(ctc->head.connhdl, &local);
}

/* Reference Time Information (4 octets) */
static void ctc_parse_ref_time(ctc_prf_t *ctc, const uint8_t *value, uint16_t len)
{
    app_ctc_ref_time_t ref = {0};

    if (len < 4)
    {
        return;
    }

    ref.time_source        = value[0];
    ref.accuracy           = value[1];
    ref.days_since_update  = value[2];
    ref.hours_since_update = value[3];

    ctc_cb_ref_time(ctc->head.connhdl, &ref);
}

/* -----------------------------------------------------------------------
 * GATT client callback (event state machine)
 * --------------------------------------------------------------------- */
static int ctc_write_cur_time_cccd(ctc_prf_t *ctc)
{
    uint16_t cccd_val = BT_GATT_CCCD_NOTIFICATION;

    return bta_gattc_write_descriptor_value(&ctc->head,
                                            ctc->peer_char[APP_CTC_CHAR_CUR_TIME],
                                            APP_CTC_GATT_UUID_CCCD,
                                            (uint8_t *)&cccd_val,
                                            sizeof(cccd_val));
}

static void ctc_on_opened(bt_gatt_prf_t *prf)
{
    ctc_prf_t *ctc = ctc_alloc_prf(prf);

    if (ctc == NULL)
    {
        TRACE(0, "CTC: no free slot for connhdl=0x%04x", prf->connhdl);
        return;
    }

    /* Discover the Current Time Service (0x1805) */
    bta_gattc_discover_service(&ctc->head, APP_CTC_SVC_UUID, NULL);
}

static void ctc_on_service(ctc_prf_t *ctc, bt_gattc_service_t *p)
{
    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "CTC: CTS discovery error=0x%02x", p->error_code);
        return;
    }

    ctc->peer_service = p->service;
    bta_gattc_discover_all_characters(&ctc->head, p->service);
}

static void ctc_on_character(ctc_prf_t *ctc, bt_gattc_character_t *p)
{
    bt_gatt_peer_char_t *c = p->character;

    if (p->error_code == BT_ATT_ERR_NO_ERROR && c != NULL)
    {
        app_ble_ctc_char_type_e type = ctc_match_char_uuid(c);

        if (type < APP_CTC_CHAR_MAX_NUM)
        {
            ctc->peer_char[type] = c;
        }
    }

    if (p->discover_cmpl)
    {
        if (ctc->peer_char[APP_CTC_CHAR_CUR_TIME] != NULL)
        {
            /* Enable the mandatory Current Time notification CCCD */
            ctc_write_cur_time_cccd(ctc);
        }
        else
        {
            /* No Current Time characteristic: CTS not really present */
            ctc->cccd_done = true;
            ctc_cb_discovered(ctc->head.connhdl);
        }
    }
}

static void ctc_on_desc_write_rsp(ctc_prf_t *ctc, bt_gattc_desc_write_rsp_t *p)
{
    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "CTC: CCCD write error=0x%02x", p->error_code);
        return;
    }

    if (p->character == ctc->peer_char[APP_CTC_CHAR_CUR_TIME])
    {
        ctc->cccd_done = true;
        ctc_cb_discovered(ctc->head.connhdl);
    }
}

static void ctc_on_char_read_rsp(ctc_prf_t *ctc, bt_gattc_char_read_rsp_t *p)
{
    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "CTC: read rsp error=0x%02x", p->error_code);
        return;
    }

    if (p->character == ctc->peer_char[APP_CTC_CHAR_CUR_TIME])
    {
        ctc_parse_cur_time(ctc, p->value, p->value_len, false);
    }
    else if (p->character == ctc->peer_char[APP_CTC_CHAR_LOCAL_TIME])
    {
        ctc_parse_local_time(ctc, p->value, p->value_len);
    }
    else if (p->character == ctc->peer_char[APP_CTC_CHAR_REF_TIME])
    {
        ctc_parse_ref_time(ctc, p->value, p->value_len);
    }
}

static bool ctc_gattc_callback(bt_gatt_prf_t *prf, bt_gattc_event_t event,
                               bt_gattc_callback_param_t param)
{
    if (event == BT_GATTC_EVENT_OPENED)
    {
        ctc_on_opened(prf);
        return true;
    }

    ctc_prf_t *ctc = ctc_get_prf(prf->connhdl);
    if (ctc == NULL)
    {
        return false;
    }

    switch (event)
    {
        case BT_GATTC_EVENT_CLOSED:
            ctc_free_prf(ctc);
            break;
        case BT_GATTC_EVENT_SERVICE:
            ctc_on_service(ctc, param.service);
            break;
        case BT_GATTC_EVENT_CHARACTER:
            ctc_on_character(ctc, param.character);
            break;
        case BT_GATTC_EVENT_CHAR_READ_RSP:
            ctc_on_char_read_rsp(ctc, param.char_read_rsp);
            break;
        case BT_GATTC_EVENT_DESC_WRITE_RSP:
            ctc_on_desc_write_rsp(ctc, param.desc_write_rsp);
            break;
        case BT_GATTC_EVENT_NOTIFY:
        {
            /* bt_gattc_recv_notify_t covers notifications and indications
             * (is_indicate flag). CTS only defines notifications for the
             * Current Time characteristic (CTS Table 3.3), so a genuine
             * notification arrives with is_indicate == false. The
             * cb_time() parameter is_notification must therefore be the
             * negation of is_indicate to distinguish the server-push
             * path from the read-response path. */
            bt_gattc_recv_notify_t *p = param.notify;

            if (p->character == ctc->peer_char[APP_CTC_CHAR_CUR_TIME])
            {
                ctc_parse_cur_time(ctc, p->value, p->value_len,
                                   !p->is_indicate);
            }
            break;
        }
        default:
            break;
    }

    return true;
}

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */
int app_ble_ctc_discover(uint16_t connhdl)
{
    bt_gatt_prf_t *prf = bta_gattc_get_profile(s_ctc_env.prf_id, connhdl);

    if (prf == NULL)
    {
        return -1;
    }

    ctc_prf_t *ctc = ctc_alloc_prf(prf);
    if (ctc == NULL)
    {
        return -1;
    }

    return bta_gattc_discover_service(&ctc->head, APP_CTC_SVC_UUID, NULL);
}

int app_ble_ctc_read_time(uint16_t connhdl)
{
    ctc_prf_t *ctc = ctc_get_prf(connhdl);

    if (ctc == NULL || ctc->peer_char[APP_CTC_CHAR_CUR_TIME] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&ctc->head,
                                          ctc->peer_char[APP_CTC_CHAR_CUR_TIME]);
}

int app_ble_ctc_read_local_time(uint16_t connhdl)
{
    ctc_prf_t *ctc = ctc_get_prf(connhdl);

    if (ctc == NULL || ctc->peer_char[APP_CTC_CHAR_LOCAL_TIME] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&ctc->head,
                                          ctc->peer_char[APP_CTC_CHAR_LOCAL_TIME]);
}

int app_ble_ctc_read_ref_time(uint16_t connhdl)
{
    ctc_prf_t *ctc = ctc_get_prf(connhdl);

    if (ctc == NULL || ctc->peer_char[APP_CTC_CHAR_REF_TIME] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&ctc->head,
                                          ctc->peer_char[APP_CTC_CHAR_REF_TIME]);
}

int app_ble_ctc_init(void)
{
    bt_gattc_cfg_t cfg = {0};

    /* Keep a callback registered before init() so that the common
     * "register callbacks first, then init" sequence keeps working. */
    const app_ctc_cb_t *saved_cb = s_ctc_env.p_cb;

    memset(&s_ctc_env, 0, sizeof(s_ctc_env));
    s_ctc_env.p_cb = saved_cb;

    s_ctc_env.prf_id = bta_gattc_register_profile(ctc_gattc_callback, &cfg);

    TRACE(1, "CTC: client registered prf_id=%d", s_ctc_env.prf_id);

    return 0;
}

int app_ble_ctc_deinit(void)
{
    bta_gattc_unregister_profile(s_ctc_env.prf_id);
    memset(&s_ctc_env, 0, sizeof(s_ctc_env));
    return 0;
}

void app_ble_ctc_event_reg(const app_ctc_cb_t *cb)
{
    s_ctc_env.p_cb = cb;
}

#endif /* BLE_CTC_ENABLED */
