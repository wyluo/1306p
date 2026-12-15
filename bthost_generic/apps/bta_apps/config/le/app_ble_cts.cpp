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

#ifdef BLE_CTS_ENABLED

#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "bta_ble_api.h"
#include "bta_gatt_api.h"

#include "app_ble_cts.h"

#include "cmsis_os2.h"

#include "hal_trace.h"

#ifndef TRACE
#define TRACE(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#endif

/* -----------------------------------------------------------------------
 * UUIDs (16-bit, little-endian byte order)
 * --------------------------------------------------------------------- */
#define CTS_UUID_CCCD_LE        {0x02, 0x29}  /* 0x2902 */

static const bt_attr_uuid_t cts_svc_uuid_le          = {0x05, 0x18}; /* 0x1805 */
static const bt_attr_uuid_t cts_cur_time_uuid_le     = {0x2B, 0x2A}; /* 0x2A2B */
static const bt_attr_uuid_t cts_local_time_uuid_le   = {0x0F, 0x2A}; /* 0x2A0F */
static const bt_attr_uuid_t cts_ref_time_uuid_le     = {0x14, 0x2A}; /* 0x2A14 */
static const bt_attr_uuid_t cts_cccd_uuid_le         = CTS_UUID_CCCD_LE;

/* -----------------------------------------------------------------------
 * Attribute list layout.
 * The CCCD slot is always present because the Current Time characteristic
 * mandatorily supports notifications (CTS Table 3.3). The Local Time
 * Information and Reference Time Information characteristics are optional
 * (CTS Table 3.2); their attribute slots are omitted from the service
 * attribute list when the features are compiled out, therefore the list
 * is packed in build_attr_list and looked up by pointer comparison.
 * --------------------------------------------------------------------- */
typedef enum app_ble_cts_attr_type
{
    APP_CTS_ATTR_SERVICE = 0,
    APP_CTS_ATTR_CUR_TIME_CHAR,
    APP_CTS_ATTR_CUR_TIME_CCCD,
    APP_CTS_ATTR_LOCAL_TIME_CHAR,   /* optional */
    APP_CTS_ATTR_REF_TIME_CHAR,     /* optional */
    APP_CTS_ATTR_MAX,
} app_ble_cts_attr_type_e;

/* The maximum attribute count is reached with both optional
 * characteristics present. */
#define CTS_ATTR_LIST_MAX       (APP_CTS_ATTR_MAX)

static bt_attr_mem_t  cts_attr_mem[CTS_ATTR_LIST_MAX]  = {{{0}}};
static bt_gatt_attr_t cts_attr_list[CTS_ATTR_LIST_MAX] = {{0}};
static uint8_t        cts_attr_count                   = 0;

/* -----------------------------------------------------------------------
 * Per-connection state
 * --------------------------------------------------------------------- */
typedef struct cts_conn_info
{
    uint16_t connhdl;
    uint8_t  cur_time_ntf;  /* CCCD value | BOND flag */
} cts_conn_info_t;

#define CTS_BOND_CFG_APPLIED    (0x80)
#define CTS_CCCD_MASK(v)        ((uint8_t)((v) & 0x03))

/* -----------------------------------------------------------------------
 * Module environment
 * --------------------------------------------------------------------- */
typedef struct app_cts_env
{
    const app_cts_cb_t *p_cb;
    bool                initialized;

    /* last notified time: used by the 15-minute / 1-minute throttle of
     * CTS 3.1.2 for reference-time-update caused notifications */
    app_cts_exact_time_t last_notified;
    bool                last_notified_valid;
    uint32_t            last_notify_tick;   /* osKernelGetTickCount value */
    bool                last_notify_valid;

    app_cts_local_time_t local_time;        /* used by Local Time char */
    bool                 local_time_valid;

    app_cts_ref_time_t   ref_time;          /* used by Ref Time char */
    bool                 ref_time_valid;

    cts_conn_info_t      conn[BLE_CONNECTION_MAX];
} app_cts_env_t;

static app_cts_env_t s_cts_env = {0};

/* -----------------------------------------------------------------------
 * Byte helpers (CTS 1.7: least significant octet first)
 * --------------------------------------------------------------------- */
static inline uint16_t cts_get_u16_le(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static inline void cts_put_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

/* -----------------------------------------------------------------------
 * Connection slot helpers
 * --------------------------------------------------------------------- */
static cts_conn_info_t *cts_find_conn(uint16_t connhdl)
{
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_cts_env.conn[i].connhdl == connhdl)
        {
            return &s_cts_env.conn[i];
        }
    }
    return NULL;
}

static cts_conn_info_t *cts_alloc_conn(uint16_t connhdl)
{
    cts_conn_info_t *conn = cts_find_conn(connhdl);
    if (conn != NULL)
    {
        return conn;
    }
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_cts_env.conn[i].connhdl == BT_INVALID_HANDLE)
        {
            memset(&s_cts_env.conn[i], 0, sizeof(cts_conn_info_t));
            s_cts_env.conn[i].connhdl = connhdl;
            return &s_cts_env.conn[i];
        }
    }
    return NULL;
}

static void cts_free_conn(uint16_t connhdl)
{
    cts_conn_info_t *conn = cts_find_conn(connhdl);
    if (conn != NULL)
    {
        memset(conn, 0, sizeof(cts_conn_info_t));
        conn->connhdl = BT_INVALID_HANDLE;
    }
}

/* -----------------------------------------------------------------------
 * Attribute helpers
 * --------------------------------------------------------------------- */
static const bt_attr_t *cts_get_attr(app_ble_cts_attr_type_e type)
{
    return cts_attr_list[type].attr_data;
}

/* -----------------------------------------------------------------------
 * Characteristic value packing
 *
 * Current Time (CTS 3.1): Exact Time 256 is 9 octets --
 * [Year u16][Month u8][Day u8][Hours u8][Minutes u8][Seconds u8]
 * [Day of Week u8][Fractions256 u8]. The Adjust Reason field is NOT part
 * of the read value; CTS 3.1.2 requires it only in notifications, where
 * it is appended as the 10th octet (value[9]).
 * --------------------------------------------------------------------- */
#define CTS_CUR_TIME_READ_LEN   (9)   /* Exact Time 256 */
#define CTS_CUR_TIME_NTF_LEN    (10)  /* Exact Time 256 + Adjust Reason */

static uint8_t cts_pack_cur_time(const app_cts_exact_time_t *time,
                                 uint8_t adjust_reason, bool with_reason,
                                 uint8_t *buf, uint8_t buf_len)
{
    uint8_t *p = buf;
    uint8_t len = with_reason ? CTS_CUR_TIME_NTF_LEN : CTS_CUR_TIME_READ_LEN;

    if (buf_len < len)
    {
        return 0;
    }

    cts_put_u16_le(p, time->year);
    p += 2;
    *p++ = time->month;
    *p++ = time->day;
    *p++ = time->hours;
    *p++ = time->minutes;
    *p++ = time->seconds;
    *p++ = time->day_of_week;
    *p++ = time->fractions256;

    if (with_reason)
    {
        *p++ = adjust_reason;
    }

    return len;
}

/* Local Time Information (2 octets, CTS 3.2): [Time_Zone s8][DST_Offset u8] */
static uint8_t cts_pack_local_time(const app_cts_local_time_t *local,
                                   uint8_t *buf, uint8_t buf_len)
{
    if (buf_len < 2)
    {
        return 0;
    }

    buf[0] = (uint8_t)local->time_zone;
    buf[1] = local->dst_offset;

    return 2;
}

/* Reference Time Information (4 octets, CTS 3.3):
 * [Time_Source u8][Accuracy u8][Days_Since_Update u8][Hours_Since_Update u8] */
static uint8_t cts_pack_ref_time(const app_cts_ref_time_t *ref,
                                 uint8_t *buf, uint8_t buf_len)
{
    if (buf_len < 4)
    {
        return 0;
    }

    buf[0] = ref->time_source;
    buf[1] = ref->accuracy;
    buf[2] = ref->days_since_update;
    buf[3] = ref->hours_since_update;

    return 4;
}

/* -----------------------------------------------------------------------
 * Time comparison helpers for the notification throttle (CTS 3.1.2)
 * --------------------------------------------------------------------- */

/* Returns the absolute difference of two Exact Time 256 values in seconds
 * (ignoring the fraction), or UINT32_MAX when any date field is unknown. */
static uint32_t cts_time_diff_seconds(const app_cts_exact_time_t *a,
                                      const app_cts_exact_time_t *b)
{
    /* convert to a coarse day/second count; sufficient for the 1-minute
     * threshold check of CTS 3.1.2 */
    if (a->year == 0 || b->year == 0 ||
            a->month == 0 || b->month == 0 || a->day == 0 || b->day == 0)
    {
        return 0xFFFFFFFF;
    }

    int32_t day_diff = (int32_t)a->day - (int32_t)b->day; /* same-month simplification */

    int32_t sec = day_diff * 86400 +
                  ((int32_t)a->hours - (int32_t)b->hours) * 3600 +
                  ((int32_t)a->minutes - (int32_t)b->minutes) * 60 +
                  ((int32_t)a->seconds - (int32_t)b->seconds);

    return (uint32_t)((sec < 0) ? -sec : sec);
}

/* -----------------------------------------------------------------------
 * Notification decision (CTS 3.1.2)
 *
 * Returns true when the notification must be conveyed:
 *  - Non-reference-update events (manual, time zone, DST): always notify
 *    immediately.
 *  - Reference time updates: throttled to one notification per 15 minutes
 *    unless the change exceeds 1 minute or the update was client-caused. */
static bool cts_notify_allowed(uint8_t adjust_reason, bool client_caused,
                               const app_cts_exact_time_t *new_time)
{
    /* throttle window in kernel ticks (osKernelGetTickCount, CTS 3.1.2) */
    uint32_t now_tick        = (uint32_t)osKernelGetTickCount();
    uint32_t throttle_window = (uint32_t)((uint64_t)APP_CTS_CFG_NOTIFY_THROTTLE_MS *
                                          osKernelGetTickFreq() / 1000);

    if (adjust_reason & (APP_CTS_ADJ_MANUAL |
                         APP_CTS_ADJ_TIME_ZONE |
                         APP_CTS_ADJ_DST_OFFSET))
    {
        /* conveyed immediately (CTS 3.1.2) */
        return true;
    }

    /* External reference update: check the throttle window */
    if (!s_cts_env.last_notify_valid)
    {
        return true;
    }

    if ((now_tick - s_cts_env.last_notify_tick) >= throttle_window)
    {
        return true;
    }

    /* inside the 15-minute window: notify only on >1 minute change or a
     * client-caused update (CTS 3.1.2 conditions 1 and 2) */
    if (client_caused)
    {
        return true;
    }

    return cts_time_diff_seconds(new_time, &s_cts_env.last_notified) > 60;
}

/* -----------------------------------------------------------------------
 * GATT server callback
 * --------------------------------------------------------------------- */
static bool app_ble_cts_server_callback(bt_gatt_svc_t *svc, bt_gatts_event_t event,
                                        bt_gatts_callback_param_t param)
{
    if (!s_cts_env.initialized)
    {
        return false;
    }

    uint16_t connhdl = svc->connhdl;

    switch (event)
    {
        case BT_GATTS_EVENT_CONN_OPENED:
        {
            cts_alloc_conn(connhdl);
            return true;
        }
        case BT_GATTS_EVENT_CONN_CLOSED:
        {
            cts_free_conn(connhdl);
            return true;
        }
        case BT_GATTS_EVENT_CHAR_READ:
        {
            bt_gatts_char_read_t *p = param.char_read;
            uint8_t buf[CTS_CUR_TIME_NTF_LEN];
            uint8_t len = 0;

            if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_CUR_TIME_CHAR])
            {
                /* Application supplies the current local time through the
                 * notification API; reads use the last known value. */
                app_cts_exact_time_t zero_time = {0};

                len = cts_pack_cur_time(&(s_cts_env.last_notified_valid ?
                                          s_cts_env.last_notified : zero_time),
                                        0, false, buf, sizeof(buf));
            }
            else if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_LOCAL_TIME_CHAR])
            {
                app_cts_local_time_t unknown_local =
                {
                    .time_zone  = -0x80,  /* time zone unknown */
                    .dst_offset = 0xFF,   /* DST offset unknown */
                };

                len = cts_pack_local_time(s_cts_env.local_time_valid ?
                                          &s_cts_env.local_time : &unknown_local,
                                          buf, sizeof(buf));
            }
#if (APP_CTS_CFG_REF_TIME_SUPPORTED)
            else if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_REF_TIME_CHAR])
            {
                app_cts_ref_time_t unknown_ref =
                {
                    .time_source        = 0x00, /* unknown */
                    .accuracy           = 0xFF, /* accuracy unknown */
                    .days_since_update  = 0xFF,
                    .hours_since_update = 0xFF,
                };

                len = cts_pack_ref_time(s_cts_env.ref_time_valid ?
                                        &s_cts_env.ref_time : &unknown_ref,
                                        buf, sizeof(buf));
            }
#endif
            else
            {
                bta_gatts_send_read_rsp(connhdl, p->token,
                                        BT_ATT_ERR_RD_NOT_PERMITTED, NULL, 0);
                return false;
            }

            bta_gatts_send_read_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR,
                                    buf, len);
            return true;
        }
        case BT_GATTS_EVENT_DESC_READ:
        {
            bt_gatts_desc_read_t *p = param.desc_read;
            cts_conn_info_t *conn = cts_find_conn(connhdl);
            uint16_t cccd = 0;

            if (conn != NULL)
            {
                cccd = CTS_CCCD_MASK(conn->cur_time_ntf);
            }

            bta_gatts_send_read_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR,
                                    (uint8_t *)&cccd, sizeof(cccd));
            return true;
        }
        case BT_GATTS_EVENT_DESC_WRITE:
        {
            bt_gatts_desc_write_t *p = param.desc_write;
            cts_conn_info_t *conn = cts_alloc_conn(connhdl);
            uint16_t config;

            if (p->value_len != sizeof(uint16_t) || p->value == NULL || conn == NULL)
            {
                return false;
            }

            config = cts_get_u16_le(p->value);
            if (config != 0 && config != BT_GATT_CCCD_NOTIFICATION)
            {
                /* Current Time supports notification only (CTS Table 3.3) */
                return false;
            }

            conn->cur_time_ntf = (uint8_t)config | CTS_BOND_CFG_APPLIED;
            return true;
        }
        case BT_GATTS_EVENT_CHAR_WRITE:
        {
            bt_gatts_char_write_t *p = param.char_write;

#if (APP_CTS_CFG_CUR_TIME_WRITABLE)
            if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_CUR_TIME_CHAR])
            {
                if (p->value == NULL || p->value_len < CTS_CUR_TIME_READ_LEN)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_INVALID_ATTR_VALUE_LEN);
                    return false;
                }

                app_cts_exact_time_t time = {0};
                time.year         = cts_get_u16_le(&p->value[0]);
                time.month        = p->value[2];
                time.day          = p->value[3];
                time.hours        = p->value[4];
                time.minutes      = p->value[5];
                time.seconds      = p->value[6];
                time.day_of_week  = p->value[7];
                time.fractions256 = p->value[8];
                /* p->value[9] = Adjust Reason of the write (ignored) */

                bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR);

                if (s_cts_env.p_cb != NULL && s_cts_env.p_cb->cb_time_write != NULL)
                {
                    s_cts_env.p_cb->cb_time_write(connhdl, &time);
                }
                return true;
            }
#endif
#if (APP_CTS_CFG_LOCAL_TIME_WRITABLE)
            if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_LOCAL_TIME_CHAR])
            {
                if (p->value == NULL || p->value_len < 2)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_INVALID_ATTR_VALUE_LEN);
                    return false;
                }

                app_cts_local_time_t local =
                {
                    .time_zone  = (int8_t)p->value[0],
                    .dst_offset = p->value[1],
                };

                /* CTS 3.2.2: fields may be ignored -> when this server
                 * ignores any written field it shall report
                 * Data Field Ignored (CTS 1.6). This implementation
                 * accepts both fields when their values are known. */
                if (local.time_zone == -0x80 || local.dst_offset == 0xFF)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             APP_CTS_ATT_ERR_FIELD_IGNORED);
                    return true;
                }

                bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR);

                if (s_cts_env.p_cb != NULL && s_cts_env.p_cb->cb_local_time_write != NULL)
                {
                    s_cts_env.p_cb->cb_local_time_write(connhdl, &local);
                }
                return true;
            }
#endif
            bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_WR_NOT_PERMITTED);
            return false;
        }
        case BT_GATTS_EVENT_NTF_TX_DONE:
        {
            bt_gatts_indicate_cfm_t *p = param.confirm;

            if (p->char_attr == &cts_attr_list[APP_CTS_ATTR_CUR_TIME_CHAR])
            {
                if (s_cts_env.p_cb != NULL && s_cts_env.p_cb->cb_notify_done != NULL)
                {
                    s_cts_env.p_cb->cb_notify_done(connhdl, p->error_code);
                }
                return true;
            }
            return false;
        }
        default:
            break;
    }

    return false;
}

/* -----------------------------------------------------------------------
 * Attribute list builder
 * --------------------------------------------------------------------- */
static const bt_gatt_attr_t *cts_build_attr_list(uint8_t *p_attr_count)
{
    bt_attr_info_t info = {0};
    uint8_t count = 0;

    /* Current Time Service (0x1805) */
    info.attr_uuid = cts_svc_uuid_le;
    cts_attr_list[APP_CTS_ATTR_SERVICE] =
        bta_gatts_build_attr(BT_ATTR_TYPE_PRI_SERVICE, &info,
                             &cts_attr_mem[APP_CTS_ATTR_SERVICE]);
    count++;

    /* Current Time: Read + Notify (+ Write optional) */
    info.attr_prop = BT_GATT_PROP_RD_REQ | BT_GATT_PROP_NTF_PROP;
#if (APP_CTS_CFG_CUR_TIME_WRITABLE)
    info.attr_prop |= BT_GATT_PROP_WR_REQ;
#endif
    info.attr_uuid = cts_cur_time_uuid_le;
    cts_attr_list[APP_CTS_ATTR_CUR_TIME_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &cts_attr_mem[APP_CTS_ATTR_CUR_TIME_CHAR]);
    count++;

    /* CCCD of Current Time: readable and writable (CTS 3.1.4.1) */
    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = cts_cccd_uuid_le;
    cts_attr_list[APP_CTS_ATTR_CUR_TIME_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &cts_attr_mem[APP_CTS_ATTR_CUR_TIME_CCCD]);
    count++;

#if (APP_CTS_CFG_LOCAL_TIME_WRITABLE)
    /* Local Time Information: Read + Write */
    info.attr_prop = BT_GATT_PROP_RD_REQ | BT_GATT_PROP_WR_REQ;
#else
    /* Local Time Information: Read */
    info.attr_prop = BT_GATT_PROP_RD_REQ;
#endif
    info.attr_uuid = cts_local_time_uuid_le;
    cts_attr_list[APP_CTS_ATTR_LOCAL_TIME_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &cts_attr_mem[APP_CTS_ATTR_LOCAL_TIME_CHAR]);
    count++;

#if (APP_CTS_CFG_REF_TIME_SUPPORTED)
    /* Reference Time Information: Read */
    info.attr_prop = BT_GATT_PROP_RD_REQ;
    info.attr_uuid = cts_ref_time_uuid_le;
    cts_attr_list[APP_CTS_ATTR_REF_TIME_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &cts_attr_mem[APP_CTS_ATTR_REF_TIME_CHAR]);
    count++;
#endif /* APP_CTS_CFG_REF_TIME_SUPPORTED */

    if (p_attr_count != NULL)
    {
        *p_attr_count = count;
    }

    return cts_attr_list;
}

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */
int app_ble_cts_init(void)
{
    if (s_cts_env.initialized)
    {
        return -1;
    }

    /* Keep a callback registered before init() so that the common
     * "register callbacks first, then init" sequence keeps working. */
    const app_cts_cb_t *saved_cb = s_cts_env.p_cb;

    memset(&s_cts_env, 0, sizeof(s_cts_env));
    s_cts_env.p_cb = saved_cb;

    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        s_cts_env.conn[i].connhdl = BT_INVALID_HANDLE;
    }

    const bt_gatt_attr_t *attr_list = cts_build_attr_list(&cts_attr_count);

    bt_gatts_cfg_t svc_cfg = {0};
    int ret = bta_gatts_register_service(attr_list, cts_attr_count,
                                         app_ble_cts_server_callback, &svc_cfg);
    if (ret == 0)
    {
        s_cts_env.initialized = true;
        TRACE(1, "CTS: server registered, %d attrs", cts_attr_count);
    }
    else
    {
        TRACE(1, "CTS: register failed %d", ret);
    }

    return ret;
}

int app_ble_cts_deinit(void)
{
    if (!s_cts_env.initialized)
    {
        return -1;
    }

    bta_gatts_unregister_service(cts_attr_list);

    /* Keep a registered callback across deinit so that a subsequent
     * init() (deinit -> init sequence) does not silently drop it. */
    const app_cts_cb_t *saved_cb = s_cts_env.p_cb;

    memset(&s_cts_env, 0, sizeof(s_cts_env));
    s_cts_env.p_cb = saved_cb;

    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        s_cts_env.conn[i].connhdl = BT_INVALID_HANDLE;
    }

    return 0;
}

void app_ble_cts_event_reg(const app_cts_cb_t *cb)
{
    s_cts_env.p_cb = cb;
}

int app_ble_cts_set_ref_time(const app_cts_ref_time_t *ref)
{
    if (!s_cts_env.initialized || ref == NULL)
    {
        return -1;
    }

    /* CTS 3.3: when the last update is more than 254 days and 23 hours
     * ago both freshness fields shall be 255. */
    s_cts_env.ref_time       = *ref;
    s_cts_env.ref_time_valid = true;

    return 0;
}

int app_ble_cts_set_local_time(const app_cts_local_time_t *local)
{
    if (!s_cts_env.initialized || local == NULL)
    {
        return -1;
    }

    s_cts_env.local_time       = *local;
    s_cts_env.local_time_valid = true;

    return 0;
}

/* Commit the notification throttle state. Called only after at least one
 * notification has been queued successfully, so a failed send does not
 * occupy the 15-minute window of CTS 3.1.2. */
static void cts_notify_state_commit(const app_cts_exact_time_t *time)
{
    s_cts_env.last_notified       = *time;
    s_cts_env.last_notified_valid = true;
    s_cts_env.last_notify_tick    = (uint32_t)osKernelGetTickCount();
    s_cts_env.last_notify_valid   = true;
}

int app_ble_cts_notify_time(uint16_t connhdl,
                            const app_cts_exact_time_t *time,
                            uint8_t adjust_reason)
{
    const bt_attr_t *svc = cts_get_attr(APP_CTS_ATTR_SERVICE);
    const bt_attr_t *ch  = cts_get_attr(APP_CTS_ATTR_CUR_TIME_CHAR);
    uint8_t buf[CTS_CUR_TIME_NTF_LEN];
    uint8_t len;

    if (!s_cts_env.initialized || svc == NULL || ch == NULL || time == NULL)
    {
        return -1;
    }

    if (!cts_notify_allowed(adjust_reason, false, time))
    {
        /* Throttled by CTS 3.1.2: silently skip the notification */
        return 0;
    }

    len = cts_pack_cur_time(time, adjust_reason, true, buf, sizeof(buf));
    if (len == 0)
    {
        return -1;
    }

    bt_gatt_char_notify_t ntf =
    {
        .service   = svc,
        .character = ch,
    };

    if (connhdl != BT_INVALID_HANDLE)
    {
        cts_conn_info_t *conn = cts_find_conn(connhdl);
        if (conn == NULL ||
                CTS_CCCD_MASK(conn->cur_time_ntf) != BT_GATT_CCCD_NOTIFICATION)
        {
            return -1;
        }

        int ret = bta_gatts_send_character_value(connhdl, true, &ntf, buf, len);

        /* Update the throttle state only after a successful send so a
         * failed notification does not consume the 15-minute window. */
        if (ret == 0)
        {
            cts_notify_state_commit(time);
        }
        return ret;
    }

    int ret = -1;
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        cts_conn_info_t *conn = &s_cts_env.conn[i];
        if (conn->connhdl == BT_INVALID_HANDLE)
        {
            continue;
        }
        if (CTS_CCCD_MASK(conn->cur_time_ntf) != BT_GATT_CCCD_NOTIFICATION)
        {
            continue;
        }
        int r = bta_gatts_send_character_value(conn->connhdl, true, &ntf, buf, len);
        if (r == 0 && ret != 0)
        {
            /* first successful send commits the throttle state once */
            cts_notify_state_commit(time);
            ret = 0;
        }
    }

    return ret;
}

#endif /* BLE_CTS_ENABLED */
