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

#ifdef BLE_DTS_ENABLED

#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "bta_ble_api.h"
#include "bta_gatt_api.h"

#include "app_ble_dts.h"

#include "hal_trace.h"

#ifndef TRACE
#define TRACE(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#endif

/* -----------------------------------------------------------------------
 * UUIDs (16-bit, little-endian byte order)
 * --------------------------------------------------------------------- */
#define DTS_UUID_CCCD_LE        {0x02, 0x29}  /* 0x2902 */

static const bt_attr_uuid_t dts_svc_uuid_le              = {0x47, 0x18}; /* 0x1847 */
static const bt_attr_uuid_t dts_feature_uuid_le          = {0x8E, 0x2B}; /* 0x2B8E */
static const bt_attr_uuid_t dts_params_uuid_le           = {0x8F, 0x2B}; /* 0x2B8F */
static const bt_attr_uuid_t dts_time_uuid_le             = {0x90, 0x2B}; /* 0x2B90 */
static const bt_attr_uuid_t dts_ctrl_point_uuid_le       = {0x91, 0x2B}; /* 0x2B91 */
static const bt_attr_uuid_t dts_log_data_uuid_le         = {0x92, 0x2B}; /* 0x2B92 */
static const bt_attr_uuid_t dts_racp_uuid_le             = {0x93, 0x2B}; /* 0x2B93 */
static const bt_attr_uuid_t dts_cccd_uuid_le             = DTS_UUID_CCCD_LE;

/* -----------------------------------------------------------------------
 * Attribute list layout.
 *
 * The optional characteristics (Time Change Log Data + RACP) are present
 * only when the Time Change Logging feature is compiled in. Their slots
 * are kept in the enum so that attribute lookup stays stable.
 * --------------------------------------------------------------------- */
typedef enum app_ble_dts_attr_type
{
    APP_DTS_ATTR_SERVICE = 0,
    APP_DTS_ATTR_FEATURE_CHAR,
    APP_DTS_ATTR_FEATURE_CCCD,
    APP_DTS_ATTR_PARAMS_CHAR,
    APP_DTS_ATTR_PARAMS_CCCD,
    APP_DTS_ATTR_TIME_CHAR,
    APP_DTS_ATTR_TIME_CCCD,
    APP_DTS_ATTR_CTRL_PT_CHAR,
    APP_DTS_ATTR_CTRL_PT_CCCD,
    APP_DTS_ATTR_LOG_DATA_CHAR,     /* optional (Time Change Logging) */
    APP_DTS_ATTR_LOG_DATA_CCCD,     /* optional (Time Change Logging) */
    APP_DTS_ATTR_RACP_CHAR,         /* optional (Time Change Logging) */
    APP_DTS_ATTR_RACP_CCCD,         /* optional (Time Change Logging) */
    APP_DTS_ATTR_MAX,
} app_ble_dts_attr_type_e;

#define DTS_FEATURES_TIME_LOGGING \
    (APP_DTS_CFG_FEATURES & APP_DTS_FEATURE_TIME_CHANGE_LOGGING_BIT)

static bt_attr_mem_t  dts_attr_mem[APP_DTS_ATTR_MAX]  = {{{0}}};
static bt_gatt_attr_t dts_attr_list[APP_DTS_ATTR_MAX] = {{0}};
static uint8_t        dts_attr_count                  = 0;

/* -----------------------------------------------------------------------
 * Time change log record (compact in-RAM form, DTS Table 3.10)
 * --------------------------------------------------------------------- */
typedef struct dts_log_record
{
    uint16_t sequence_number;
    uint8_t  event_log_type;
    uint16_t dt_status;
    uint16_t dt_status_old;
    uint16_t rtc_time_fault_counter;
    int8_t   time_zone;
    uint8_t  dst_offset;
    uint8_t  time_source;
    uint8_t  time_accuracy;
    uint32_t base_time;
    uint32_t base_time_old;
} dts_log_record_t;

/* -----------------------------------------------------------------------
 * Control Point procedure context
 * --------------------------------------------------------------------- */
typedef enum dts_cp_proc
{
    DTS_CP_IDLE = 0,
    DTS_CP_DTCP,
    DTS_CP_RACP,
} dts_cp_proc_e;

/* -----------------------------------------------------------------------
 * Per-connection state
 * --------------------------------------------------------------------- */
typedef struct dts_conn_info
{
    uint16_t connhdl;
    uint8_t  feature_ind;   /* CCCD value | BOND flag */
    uint8_t  params_ind;
    uint8_t  time_ind;
    uint8_t  ctrl_pt_ind;
    uint8_t  log_data_ntf;
    uint8_t  racp_ind;
} dts_conn_info_t;

#define DTS_BOND_CFG_APPLIED    (0x80)
#define DTS_CCCD_MASK(v)        ((uint8_t)((v) & 0x03))

/* -----------------------------------------------------------------------
 * Module environment
 * --------------------------------------------------------------------- */
typedef struct app_dts_env
{
    const app_dts_cb_t *p_cb;
    bool                initialized;

    uint16_t            dt_features;    /* reported DT_Features field */
    uint16_t            rtc_resolution;
    uint16_t            max_drift_limit;
    uint16_t            max_days_sync_loss;
    uint16_t            nlog_adj_limit;

    app_dts_time_t      time;

    uint16_t            dt_status;
    uint16_t            next_seq_number;
    uint16_t            rtc_time_fault_counter;

    /* log ring buffer: oldest record at head */
    dts_log_record_t    log[APP_DTS_CFG_LOG_RECORDS_MAX];
    uint8_t             log_head;
    uint8_t             log_count;

    dts_cp_proc_e       cp_proc;        /* active control point procedure */
    uint16_t            cp_connhdl;
    /* Characteristic awaiting indication confirmation for the active CP
     * procedure (DTS 3.5.2: the procedure completes when the confirmation
     * of the CP indication is received). NULL = none. */
    const bt_gatt_attr_t *cp_confirm_attr;

    dts_conn_info_t     conn[BLE_CONNECTION_MAX];
} app_dts_env_t;

static app_dts_env_t s_dts_env = {0};

/* -----------------------------------------------------------------------
 * Byte helpers (DTS 1.7: least significant octet first)
 * --------------------------------------------------------------------- */
static inline uint16_t dts_get_u16_le(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static inline int8_t dts_get_s8(const uint8_t *p)
{
    return (int8_t)p[0];
}

static inline void dts_put_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

static inline void dts_put_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)((v >> 8) & 0xFF);
    p[2] = (uint8_t)((v >> 16) & 0xFF);
    p[3] = (uint8_t)(v >> 24);
}

/* -----------------------------------------------------------------------
 * Connection slot helpers
 * --------------------------------------------------------------------- */
static dts_conn_info_t *dts_find_conn(uint16_t connhdl)
{
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_dts_env.conn[i].connhdl == connhdl)
        {
            return &s_dts_env.conn[i];
        }
    }
    return NULL;
}

static dts_conn_info_t *dts_alloc_conn(uint16_t connhdl)
{
    dts_conn_info_t *conn = dts_find_conn(connhdl);
    if (conn != NULL)
    {
        return conn;
    }
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_dts_env.conn[i].connhdl == BT_INVALID_HANDLE)
        {
            memset(&s_dts_env.conn[i], 0, sizeof(dts_conn_info_t));
            s_dts_env.conn[i].connhdl = connhdl;
            return &s_dts_env.conn[i];
        }
    }
    return NULL;
}

static void dts_free_conn(uint16_t connhdl)
{
    dts_conn_info_t *conn = dts_find_conn(connhdl);
    if (conn != NULL)
    {
        memset(conn, 0, sizeof(dts_conn_info_t));
        conn->connhdl = BT_INVALID_HANDLE;
    }
}

/* -----------------------------------------------------------------------
 * Attribute helpers
 * --------------------------------------------------------------------- */
static const bt_attr_t *dts_get_attr(app_ble_dts_attr_type_e type)
{
    return dts_attr_list[type].attr_data;
}

/* -----------------------------------------------------------------------
 * DT characteristic value packing (DTS Table 3.6, 8 octets):
 * [Base_Time u32][Time_Zone s8][DST_Offset u8][DT_Status u16]
 * --------------------------------------------------------------------- */
static uint8_t dts_pack_time(uint8_t *buf, uint8_t buf_len)
{
    uint8_t *p = buf;

    if (buf_len < 8)
    {
        return 0;
    }

    dts_put_u32_le(p, s_dts_env.time.base_time);
    p += 4;
    *p++ = (uint8_t)s_dts_env.time.time_zone;
    *p++ = s_dts_env.time.dst_offset;
    dts_put_u16_le(p, s_dts_env.dt_status);

    return 8;
}

/* -----------------------------------------------------------------------
 * DT Feature characteristic value packing (DTS Table 3.2, 4 octets):
 * [E2E_CRC u16][DT_Features u16]
 * E2E-CRC feature is not implemented -> CRC field fixed to 0xFFFF (DTS 3.1.1.1)
 * --------------------------------------------------------------------- */
static uint8_t dts_pack_feature(uint8_t *buf, uint8_t buf_len)
{
    uint8_t *p = buf;

    if (buf_len < 4)
    {
        return 0;
    }

    dts_put_u16_le(p, 0xFFFF); /* E2E_CRC not supported */
    p += 2;
    dts_put_u16_le(p, s_dts_env.dt_features);

    return 4;
}

/* -----------------------------------------------------------------------
 * DT Parameters characteristic value packing (DTS Table 3.4):
 * [RTC_Resolution u16][Max_RTC_Drift_Limit u16][Max_Days_Until_Sync_Loss u16]
 * [Non_Logged_Time_Adjustment_Limit u16]
 * Conditional fields are omitted when the associated feature is not
 * supported (max 8 octets with this configuration).
 * --------------------------------------------------------------------- */
static uint8_t dts_pack_params(uint8_t *buf, uint8_t buf_len)
{
    uint8_t *p = buf;

    if (buf_len < 2)
    {
        return 0;
    }

    dts_put_u16_le(p, s_dts_env.rtc_resolution);
    p += 2;

    if (s_dts_env.dt_features & APP_DTS_FEATURE_RTC_DRIFT_TRACKING_BIT)
    {
        if (buf_len < (uint8_t)(p - buf) + 4)
        {
            return 0;
        }
        dts_put_u16_le(p, s_dts_env.max_drift_limit);
        p += 2;
        dts_put_u16_le(p, s_dts_env.max_days_sync_loss);
        p += 2;
    }

    if (s_dts_env.dt_features & APP_DTS_FEATURE_TIME_CHANGE_LOGGING_BIT)
    {
        if (buf_len < (uint8_t)(p - buf) + 2)
        {
            return 0;
        }
        dts_put_u16_le(p, s_dts_env.nlog_adj_limit);
        p += 2;
    }

    return (uint8_t)(p - buf);
}

/* -----------------------------------------------------------------------
 * Log record helpers
 * --------------------------------------------------------------------- */

/* Store a record. Overwrites the oldest entry when full (DTS 3.6). */
static void dts_log_store(dts_log_record_t *rec)
{
    uint8_t idx;

    if (s_dts_env.log_count >= APP_DTS_CFG_LOG_RECORDS_MAX)
    {
        /* ring full: overwrite oldest */
        idx = s_dts_env.log_head;
        s_dts_env.log_head = (uint8_t)((s_dts_env.log_head + 1) %
                                       APP_DTS_CFG_LOG_RECORDS_MAX);
    }
    else
    {
        idx = (uint8_t)((s_dts_env.log_head + s_dts_env.log_count) %
                        APP_DTS_CFG_LOG_RECORDS_MAX);
        s_dts_env.log_count++;
    }

    s_dts_env.log[idx] = *rec;
}

static void dts_log_add(uint8_t event_type, uint16_t dt_status_old,
                        uint32_t base_time_old, uint32_t base_time)
{
    dts_log_record_t rec = {0};

    rec.sequence_number         = s_dts_env.next_seq_number++;
    rec.event_log_type          = event_type;
    rec.dt_status               = s_dts_env.dt_status;
    rec.dt_status_old           = dt_status_old;
    rec.rtc_time_fault_counter  = s_dts_env.rtc_time_fault_counter;
    rec.time_zone               = s_dts_env.time.time_zone;
    rec.dst_offset              = s_dts_env.time.dst_offset;
    rec.time_source             = s_dts_env.time.time_source;
    rec.time_accuracy           = s_dts_env.time.time_accuracy;
    rec.base_time               = base_time;
    rec.base_time_old           = base_time_old;

    dts_log_store(&rec);

    TRACE(2, "DTS: log seq=%d type=%d", rec.sequence_number, event_type);
}

/* -----------------------------------------------------------------------
 * Time Change Log Data characteristic packing.
 *
 * Notification: [Segmentation_Header u8][Time_Change_Log_Data_Record]
 * Record (this configuration, DTS Table 3.10, Time_Update event):
 * [Sequence_Number u16][Event_Log_Type u8][Event_Log_Flags 3B]
 * [DT_Status u16][DT_Status_Old u16][RTC_Time_Fault_Counter u16]
 * [Time_Zone s8][DST_Offset u8][Time_Source u8][Time_Accuracy u8]
 * [Base_Time u32][Base_Time_Old u32]  = 24 octets + 1 header
 * --------------------------------------------------------------------- */
#define DTS_LOG_NTF_FIXED_LEN   (1 + 24)

static uint8_t dts_pack_log_record(const dts_log_record_t *rec, uint8_t *buf)
{
    uint8_t *p = buf;

    /* Event_Log_Flags: optional fields gated by flags bits 0..12 of
     * Table 3.10 are all excluded in this implementation -> flags = 0.
     * DT_Status_Old and Base_Time_Old are mandatory fields for
     * Time_Update / Time_Fault events and are always present. */
    dts_put_u16_le(p, rec->sequence_number);
    p += 2;
    *p++ = rec->event_log_type;
    *p++ = 0x00; /* Event_Log_Flags LSB */
    *p++ = 0x00;
    *p++ = 0x00;
    dts_put_u16_le(p, rec->dt_status);
    p += 2;
    dts_put_u16_le(p, rec->dt_status_old);
    p += 2;
    dts_put_u16_le(p, rec->rtc_time_fault_counter);
    p += 2;
    *p++ = (uint8_t)rec->time_zone;
    *p++ = rec->dst_offset;
    *p++ = rec->time_source;
    *p++ = rec->time_accuracy;
    dts_put_u32_le(p, rec->base_time);
    p += 4;
    dts_put_u32_le(p, rec->base_time_old);
    p += 4;

    return (uint8_t)(p - buf);
}

/* Notify the log records selected by an RACP procedure (FIFO order,
 * DTS 3.8.3.3). A single notification per record is used since the
 * records fit within the default ATT MTU; only one RACP procedure may
 * be active at a time (DTS 3.5.1). */
static uint8_t dts_log_roll_number = 0;

static void dts_log_data_notify_reset(void)
{
    dts_log_roll_number = 0;
}

/* Notify one log record. Returns 0 on success, negative when the
 * notification could not be queued (e.g. TX buffer exhaustion) so the
 * caller can abort the report with Procedure Not Completed (DTS 3.5.3). */
static int dts_log_data_notify_next(uint16_t connhdl, uint8_t record_index)
{
    app_dts_env_t *env = &s_dts_env;
    const bt_attr_t *svc    = dts_get_attr(APP_DTS_ATTR_SERVICE);
    const bt_attr_t *log_ch = dts_get_attr(APP_DTS_ATTR_LOG_DATA_CHAR);
    dts_conn_info_t *conn   = dts_find_conn(connhdl);
    uint8_t buf[DTS_LOG_NTF_FIXED_LEN];

    if (log_ch == NULL || conn == NULL ||
            DTS_CCCD_MASK(conn->log_data_ntf) != BT_GATT_CCCD_NOTIFICATION)
    {
        return -1;
    }

    if (record_index >= env->log_count)
    {
        return -1;
    }

    /* Oldest first (DTS 3.6, FIFO): index 0 = env->log[env->log_head] */
    uint8_t idx = (uint8_t)((env->log_head + record_index) %
                            APP_DTS_CFG_LOG_RECORDS_MAX);
    const dts_log_record_t *rec = &env->log[idx];

    buf[0] = 0xC0 | dts_log_roll_number; /* First|Last segment + rolling num */
    dts_log_roll_number = (uint8_t)((dts_log_roll_number + 1) & 0x3F);

    uint8_t len = (uint8_t)(dts_pack_log_record(rec, &buf[1]) + 1);

    bt_gatt_char_notify_t ntf =
    {
        .service   = svc,
        .character = log_ch,
    };

    return bta_gatts_send_character_value(connhdl, true, &ntf, buf, len);
}

/* -----------------------------------------------------------------------
 * DTCP response / time update handling
 * --------------------------------------------------------------------- */

/* DTCP Response indication payload:
 * [Opcode=0x09][Request_Opcode u8][Response_Value u8][Rejection_Flags u16] */
static void dts_dtcp_send_response(uint16_t connhdl, uint8_t request_opcode,
                                   uint8_t resp_value, uint16_t rej_flags)
{
    const bt_attr_t *svc = dts_get_attr(APP_DTS_ATTR_SERVICE);
    const bt_attr_t *cp  = dts_get_attr(APP_DTS_ATTR_CTRL_PT_CHAR);
    uint8_t buf[6];
    uint8_t len = 3;

    if (svc == NULL || cp == NULL)
    {
        return;
    }

    buf[0] = APP_DTS_DTCP_RSP_RESPONSE;
    buf[1] = request_opcode;
    buf[2] = resp_value;

    if (resp_value == APP_DTS_DTCP_RESP_PROCEDURE_REJECTED)
    {
        dts_put_u16_le(&buf[3], rej_flags);
        len = 5;
    }

    /* The procedure completes only after the confirmation of the DTCP
     * indication is received; the CP stays busy until then and only the
     * confirmation matching this characteristic releases it (DTS 3.5.1 /
     * 3.5.2). */
    s_dts_env.cp_proc         = DTS_CP_DTCP;
    s_dts_env.cp_connhdl      = connhdl;
    s_dts_env.cp_confirm_attr = &dts_attr_list[APP_DTS_ATTR_CTRL_PT_CHAR];

    bt_gatt_char_notify_t ntf =
    {
        .service   = svc,
        .character = cp,
    };

    bta_gatts_send_character_value(connhdl, false, &ntf, buf, len);
}

/* Evaluate a Time Update operand (DTS 3.7.2).
 * Returns an APP_DTS_DTCP_RESP_* value and fills rej_flags on rejection.
 *  - Force Time Update is accepted without quality evaluation
 *    (DTS 3.7.2.3); only the epoch year rule is enforced (DTS 3.7.1.2).
 *  - Propose Time Update is accepted when it does not degrade the
 *    server time quality (DTS 3.7.2.2). */
static uint8_t dts_time_update_eval(bool force, const app_dts_time_update_t *upd,
                                    uint16_t *rej_flags)
{
    uint16_t flags = 0;

    /* Epoch year mismatch shall always be rejected (DTS 3.7.1.2.2.2) */
    if (upd->flags & APP_DTS_UPDATE_FLAG_EPOCH_2000)
    {
        if (!(s_dts_env.dt_features & APP_DTS_FEATURE_EPOCH_2000_BIT))
        {
            flags |= APP_DTS_REJ_EPOCH_MISMATCH;
        }
    }
    else
    {
        if (!(s_dts_env.dt_features & APP_DTS_FEATURE_EPOCH_1900_BIT))
        {
            flags |= APP_DTS_REJ_EPOCH_MISMATCH;
        }
    }

    if (flags != 0)
    {
        *rej_flags = flags;
        return APP_DTS_DTCP_RESP_PROCEDURE_REJECTED;
    }

    if (!force)
    {
        bool cur_utc = (s_dts_env.dt_status & APP_DTS_STATUS_UTC_ALIGNED) != 0;
        bool new_utc = (upd->flags & APP_DTS_UPDATE_FLAG_UTC_ALIGNED) != 0;

        /* Reject a proposal that would degrade UTC alignment (bit3) or
         * offer a lower quality source (bit5, DTS Appendix A.5). */
        if (cur_utc && !new_utc)
        {
            flags |= APP_DTS_REJ_SRC_NOT_UTC_ALIGNED;
        }

        if (upd->time_source == APP_DTS_TIME_SOURCE_MANUAL &&
                s_dts_env.time.time_source != APP_DTS_TIME_SOURCE_MANUAL)
        {
            flags |= APP_DTS_REJ_SRC_LOWER_QUALITY;
        }

        if (upd->time_accuracy == APP_DTS_TIME_ACCURACY_UNKNOWN)
        {
            flags |= APP_DTS_REJ_ACCURACY_OUT_OF_RANGE;
        }

        if (upd->time_zone < APP_DTS_TIME_ZONE_MIN ||
                upd->time_zone > APP_DTS_TIME_ZONE_MAX)
        {
            flags |= APP_DTS_REJ_FIELD_OUT_OF_RANGE;
        }

        if (flags != 0)
        {
            *rej_flags = flags;
            return APP_DTS_DTCP_RESP_PROCEDURE_REJECTED;
        }
    }

    return APP_DTS_DTCP_RESP_SUCCESS;
}

/* Apply an accepted Time Update (DTS 3.4.1.1.1, Equation 1):
 * forward adjustment = positive, backward adjustment = negative. */
static void dts_time_update_apply(bool force, const app_dts_time_update_t *upd)
{
    uint16_t dt_status_old = s_dts_env.dt_status;
    uint32_t base_time_old = s_dts_env.time.base_time;
    bool epoch_2000 = (upd->flags & APP_DTS_UPDATE_FLAG_EPOCH_2000) != 0;
    (void)force;

    s_dts_env.time.base_time       = upd->base_time;
    s_dts_env.time.time_zone       = upd->time_zone;
    s_dts_env.time.dst_offset      = upd->dst_offset;
    s_dts_env.time.time_source     = upd->time_source;
    s_dts_env.time.time_accuracy   = upd->time_accuracy;
    s_dts_env.time.utc_aligned     = (upd->flags & APP_DTS_UPDATE_FLAG_UTC_ALIGNED) != 0;
    s_dts_env.time.qualified_local = (upd->flags & APP_DTS_UPDATE_FLAG_QUALIFIED_LOCAL) != 0;
    s_dts_env.time.epoch_2000      = epoch_2000;

    s_dts_env.dt_status &= ~(APP_DTS_STATUS_UTC_ALIGNED |
                             APP_DTS_STATUS_QUALIFIED_LOCAL_SYNC |
                             APP_DTS_STATUS_TIME_FAULT |
                             APP_DTS_STATUS_PROP_UPDATE_REQ |
                             APP_DTS_STATUS_EPOCH_2000);

    if (s_dts_env.time.utc_aligned)
    {
        s_dts_env.dt_status |= APP_DTS_STATUS_UTC_ALIGNED;
    }
    if (s_dts_env.time.qualified_local)
    {
        s_dts_env.dt_status |= APP_DTS_STATUS_QUALIFIED_LOCAL_SYNC;
    }
    if (epoch_2000)
    {
        s_dts_env.dt_status |= APP_DTS_STATUS_EPOCH_2000;
    }

    dts_log_add(APP_DTS_LOG_TYPE_TIME_UPDATE, dt_status_old,
                base_time_old, upd->base_time);
}

static void dts_dtcp_handle_time_update(uint16_t connhdl, bool force,
                                        const uint8_t *value, uint16_t len)
{
    app_dts_time_update_t upd = {0};
    uint16_t rej_flags = 0;
    uint8_t resp_value;

    /* Time Update Operand without Base_Time_Second_Fractions_Update:
     * [Time_Update_Flags u16][Base_Time_Update u32][Time_Zone s8]
     * [DST_Offset u8][Time_Source u8][Time_Accuracy u8] = 10 octets
     * (DTS Table 3.16). The Second-Fractions feature is not supported;
     * any other length is an Invalid Operand (DTS 3.7.2.1.3). */
    if (value == NULL || len != 10)
    {
        dts_dtcp_send_response(connhdl,
                               force ? APP_DTS_DTCP_REQ_FORCE_UPDATE
                               : APP_DTS_DTCP_REQ_PROPOSE_UPDATE,
                               APP_DTS_DTCP_RESP_INVALID_OPERAND, 0);
        return;
    }

    upd.flags         = dts_get_u16_le(&value[0]);
    upd.base_time     = (uint32_t)value[2] | ((uint32_t)value[3] << 8) |
                        ((uint32_t)value[4] << 16) | ((uint32_t)value[5] << 24);
    upd.time_zone     = dts_get_s8(&value[6]);
    upd.dst_offset    = value[7];
    upd.time_source   = value[8];
    upd.time_accuracy = value[9];

    resp_value = dts_time_update_eval(force, &upd, &rej_flags);

    if (resp_value == APP_DTS_DTCP_RESP_SUCCESS)
    {
        dts_time_update_apply(force, &upd);
    }

    dts_dtcp_send_response(connhdl,
                           force ? APP_DTS_DTCP_REQ_FORCE_UPDATE
                           : APP_DTS_DTCP_REQ_PROPOSE_UPDATE,
                           resp_value, rej_flags);
}

/* -----------------------------------------------------------------------
 * RACP handling (DTS 3.8)
 * --------------------------------------------------------------------- */
#define DTS_RACP_OP_REPORT_STORED_RECORDS   (0x01)
#define DTS_RACP_OP_REPORT_NUM_RECORDS      (0x03)
#define DTS_RACP_OP_ABORT_OPERATION         (0x04)
#define DTS_RACP_RSP_RESPONSE_CODE          (0x06)
#define DTS_RACP_RSP_NUM_STORED_RECORDS     (0x07)

#define DTS_RACP_OPERATOR_NULL              (0x00)
#define DTS_RACP_OPERATOR_ALL_RECORDS       (0x01)

#define DTS_RACP_RESP_SUCCESS               (0x01)
#define DTS_RACP_RESP_OPCODE_NOT_SUPPORTED  (0x02)
#define DTS_RACP_RESP_INVALID_OPERATOR      (0x03)
#define DTS_RACP_RESP_NO_RECORDS_FOUND      (0x06)
#define DTS_RACP_RESP_PROC_NOT_COMPLETED    (0x08)

static void dts_racp_send_response_code(uint16_t connhdl,
                                        uint8_t request_opcode,
                                        uint8_t resp_code_value)
{
    const bt_attr_t *svc  = dts_get_attr(APP_DTS_ATTR_SERVICE);
    const bt_attr_t *racp = dts_get_attr(APP_DTS_ATTR_RACP_CHAR);
    uint8_t buf[4];

    if (svc == NULL || racp == NULL)
    {
        return;
    }

    buf[0] = DTS_RACP_RSP_RESPONSE_CODE;
    buf[1] = DTS_RACP_OPERATOR_NULL;
    buf[2] = request_opcode;
    buf[3] = resp_code_value;

    bt_gatt_char_notify_t ntf =
    {
        .service   = svc,
        .character = racp,
    };

    bta_gatts_send_character_value(connhdl, false, &ntf, buf, sizeof(buf));
}

/* Handle a validated RACP request (length and CCCD configuration are
 * checked by the caller before the write response is sent, so this
 * function never responds to the write request itself). */
static void dts_racp_handle_request(uint16_t connhdl,
                                    const uint8_t *value, uint16_t len)
{
    const bt_attr_t *racp = dts_get_attr(APP_DTS_ATTR_RACP_CHAR);
    uint8_t opcode;
    uint8_t operator_val;

    opcode       = value[0];
    operator_val = value[1];

    switch (opcode)
    {
        case DTS_RACP_OP_REPORT_NUM_RECORDS:
        {
            if (operator_val != DTS_RACP_OPERATOR_ALL_RECORDS)
            {
                dts_racp_send_response_code(connhdl, opcode,
                                            DTS_RACP_RESP_INVALID_OPERATOR);
                break;
            }

            /* [Opcode=0x07][Operator=Null][Number of Records u16] */
            uint8_t buf[4];
            bt_gatt_char_notify_t ntf =
            {
                .service   = dts_get_attr(APP_DTS_ATTR_SERVICE),
                .character = racp,
            };

            buf[0] = DTS_RACP_RSP_NUM_STORED_RECORDS;
            buf[1] = DTS_RACP_OPERATOR_NULL;
            dts_put_u16_le(&buf[2], s_dts_env.log_count);
            bta_gatts_send_character_value(connhdl, false, &ntf, buf, sizeof(buf));
        }
        break;

        case DTS_RACP_OP_REPORT_STORED_RECORDS:
        {
            if (operator_val != DTS_RACP_OPERATOR_ALL_RECORDS)
            {
                dts_racp_send_response_code(connhdl, opcode,
                                            DTS_RACP_RESP_INVALID_OPERATOR);
                break;
            }

            if (s_dts_env.log_count == 0)
            {
                dts_racp_send_response_code(connhdl, opcode,
                                            DTS_RACP_RESP_NO_RECORDS_FOUND);
                break;
            }

            /* Stream all records oldest first (DTS 3.8.3.3, FIFO per
             * DTS 3.6). Abort with Procedure Not Completed when a
             * notification cannot be queued (e.g. TX buffer full). */
            dts_log_data_notify_reset();
            for (uint8_t i = 0; i < s_dts_env.log_count; i++)
            {
                if (dts_log_data_notify_next(connhdl, i) != 0)
                {
                    TRACE(1, "DTS: log notify failed at %d", i);
                    dts_racp_send_response_code(connhdl, opcode,
                                                DTS_RACP_RESP_PROC_NOT_COMPLETED);
                    s_dts_env.cp_proc = DTS_CP_IDLE;
                    s_dts_env.cp_confirm_attr = NULL;
                    return;
                }
            }
            dts_racp_send_response_code(connhdl, opcode, DTS_RACP_RESP_SUCCESS);
        }
        break;

        case DTS_RACP_OP_ABORT_OPERATION:
        {
            if (operator_val != DTS_RACP_OPERATOR_NULL)
            {
                dts_racp_send_response_code(connhdl, opcode,
                                            DTS_RACP_RESP_INVALID_OPERATOR);
                break;
            }
            dts_racp_send_response_code(connhdl, opcode, DTS_RACP_RESP_SUCCESS);
        }
        break;

        default:
            dts_racp_send_response_code(connhdl, opcode,
                                        DTS_RACP_RESP_OPCODE_NOT_SUPPORTED);
            break;
    }
}

/* -----------------------------------------------------------------------
 * GATT server callback
 * --------------------------------------------------------------------- */
static bool app_ble_dts_server_callback(bt_gatt_svc_t *svc, bt_gatts_event_t event,
                                        bt_gatts_callback_param_t param)
{
    if (!s_dts_env.initialized)
    {
        return false;
    }

    uint16_t connhdl = svc->connhdl;

    switch (event)
    {
        case BT_GATTS_EVENT_CONN_OPENED:
        {
            dts_alloc_conn(connhdl);
            return true;
        }
        case BT_GATTS_EVENT_CONN_CLOSED:
        {
            if (s_dts_env.cp_connhdl == connhdl)
            {
                /* Connection lost during a CP procedure: the procedure is
                 * considered failed and does not resume (DTS 3.5.2). */
                s_dts_env.cp_proc = DTS_CP_IDLE;
                s_dts_env.cp_confirm_attr = NULL;
            }
            dts_free_conn(connhdl);
            return true;
        }
        case BT_GATTS_EVENT_CHAR_READ:
        {
            bt_gatts_char_read_t *p = param.char_read;
            uint8_t buf[8];
            uint8_t len = 0;

            if (p->char_attr == &dts_attr_list[APP_DTS_ATTR_FEATURE_CHAR])
            {
                len = dts_pack_feature(buf, sizeof(buf));
            }
            else if (p->char_attr == &dts_attr_list[APP_DTS_ATTR_PARAMS_CHAR])
            {
                len = dts_pack_params(buf, sizeof(buf));
            }
            else if (p->char_attr == &dts_attr_list[APP_DTS_ATTR_TIME_CHAR])
            {
                len = dts_pack_time(buf, sizeof(buf));
            }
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
            dts_conn_info_t *conn = dts_find_conn(connhdl);
            uint16_t cccd = 0;

            if (conn != NULL)
            {
                if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_FEATURE_CCCD])
                {
                    cccd = DTS_CCCD_MASK(conn->feature_ind);
                }
                else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_PARAMS_CCCD])
                {
                    cccd = DTS_CCCD_MASK(conn->params_ind);
                }
                else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_TIME_CCCD])
                {
                    cccd = DTS_CCCD_MASK(conn->time_ind);
                }
                else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_CTRL_PT_CCCD])
                {
                    cccd = DTS_CCCD_MASK(conn->ctrl_pt_ind);
                }
                else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_LOG_DATA_CCCD])
                {
                    cccd = DTS_CCCD_MASK(conn->log_data_ntf);
                }
                else
                {
                    cccd = DTS_CCCD_MASK(conn->racp_ind);
                }
            }

            bta_gatts_send_read_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR,
                                    (uint8_t *)&cccd, sizeof(cccd));
            return true;
        }
        case BT_GATTS_EVENT_DESC_WRITE:
        {
            bt_gatts_desc_write_t *p = param.desc_write;
            dts_conn_info_t *conn = dts_alloc_conn(connhdl);
            uint16_t config;

            if (p->value_len != sizeof(uint16_t) || p->value == NULL || conn == NULL)
            {
                return false;
            }

            config = dts_get_u16_le(p->value);
            if (config > (BT_GATT_CCCD_NOTIFICATION | BT_GATT_CCCD_INDICATION))
            {
                return false;
            }

            if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_FEATURE_CCCD])
            {
                conn->feature_ind = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }
            else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_PARAMS_CCCD])
            {
                conn->params_ind = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }
            else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_TIME_CCCD])
            {
                conn->time_ind = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }
            else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_CTRL_PT_CCCD])
            {
                conn->ctrl_pt_ind = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }
            else if (p->desc_attr == &dts_attr_list[APP_DTS_ATTR_LOG_DATA_CCCD])
            {
                conn->log_data_ntf = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }
            else
            {
                conn->racp_ind = (uint8_t)config | DTS_BOND_CFG_APPLIED;
            }

            return true;
        }
        case BT_GATTS_EVENT_CHAR_WRITE:
        {
            bt_gatts_char_write_t *p = param.char_write;

            if (p->char_attr == &dts_attr_list[APP_DTS_ATTR_CTRL_PT_CHAR])
            {
                /* DTCP write: opcode + optional operand (DTS Table 3.14) */
                if (p->value_len < 1 || p->value == NULL)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_INVALID_ATTR_VALUE_LEN);
                    return false;
                }

                if (s_dts_env.cp_proc != DTS_CP_IDLE)
                {
                    /* One CP procedure at a time within the service (DTS 3.5.1) */
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_PROC_ALREADY_IN_PROGRESS);
                    return true;
                }

                uint8_t opcode = p->value[0];

                bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR);

                switch (opcode)
                {
                    case APP_DTS_DTCP_REQ_PROPOSE_UPDATE:
                        dts_dtcp_handle_time_update(connhdl, false,
                                                    &p->value[1], p->value_len - 1);
                        break;

                    case APP_DTS_DTCP_REQ_FORCE_UPDATE:
                        dts_dtcp_handle_time_update(connhdl, true,
                                                    &p->value[1], p->value_len - 1);
                        break;

                    default:
                        /* Unsupported opcode: respond through the CP
                         * response procedure (DTS 3.5.3) */
                        dts_dtcp_send_response(connhdl, opcode,
                                               APP_DTS_DTCP_RESP_OPCODE_NOT_SUP, 0);
                        break;
                }
                return true;
            }
            else if (p->char_attr == &dts_attr_list[APP_DTS_ATTR_RACP_CHAR])
            {
                /* All validation happens BEFORE the write response is sent:
                 * a single ATT write request must receive exactly one
                 * response. */
                if (p->value_len < 2 || p->value == NULL)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_INVALID_ATTR_VALUE_LEN);
                    return false;
                }

                if (s_dts_env.cp_proc != DTS_CP_IDLE)
                {
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_PROC_ALREADY_IN_PROGRESS);
                    return true;
                }

                dts_conn_info_t *conn = dts_find_conn(connhdl);

                if (conn == NULL ||
                        DTS_CCCD_MASK(conn->racp_ind) != BT_GATT_CCCD_INDICATION ||
                        DTS_CCCD_MASK(conn->log_data_ntf) != BT_GATT_CCCD_NOTIFICATION)
                {
                    /* RACP CCCD improperly configured (DTS 3.5.5.2) */
                    bta_gatts_send_write_rsp(connhdl, p->token,
                                             BT_ATT_ERR_CCCD_IMPROPER_CONFIGED);
                    return true;
                }

                bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_NO_ERROR);
                s_dts_env.cp_proc    = DTS_CP_RACP;
                s_dts_env.cp_connhdl = connhdl;
                s_dts_env.cp_confirm_attr = &dts_attr_list[APP_DTS_ATTR_RACP_CHAR];
                dts_racp_handle_request(connhdl, p->value, p->value_len);
                return true;
            }

            bta_gatts_send_write_rsp(connhdl, p->token, BT_ATT_ERR_WR_NOT_PERMITTED);
            return false;
        }
        case BT_GATTS_EVENT_INDICATE_CFM:
        {
            /* The CP procedure ends only when the confirmation matching the
             * characteristic whose indication is pending is received
             * (DTS 3.5.2). Confirmations of other indications (e.g. the DT
             * characteristic) must not release the control point. */
            bt_gatts_indicate_cfm_t *p = param.confirm;

            if (s_dts_env.cp_proc != DTS_CP_IDLE &&
                    s_dts_env.cp_connhdl == connhdl &&
                    s_dts_env.cp_confirm_attr != NULL &&
                    p->char_attr == s_dts_env.cp_confirm_attr)
            {
                s_dts_env.cp_proc = DTS_CP_IDLE;
                s_dts_env.cp_confirm_attr = NULL;
            }
            return true;
        }
        default:
            break;
    }

    return false;
}

/* -----------------------------------------------------------------------
 * Attribute list builder
 * --------------------------------------------------------------------- */
static const bt_gatt_attr_t *dts_build_attr_list(uint8_t *p_attr_count)
{
    bt_attr_info_t info = {0};

    /* Device Time Service (0x1847) */
    info.attr_uuid = dts_svc_uuid_le;
    dts_attr_list[APP_DTS_ATTR_SERVICE] =
        bta_gatts_build_attr(BT_ATTR_TYPE_PRI_SERVICE, &info,
                             &dts_attr_mem[APP_DTS_ATTR_SERVICE]);

    /* Device Time Feature: Read + Indicate */
    info.attr_prop = BT_GATT_PROP_RD_REQ | BT_GATT_PROP_IND_PROP;
    info.attr_uuid = dts_feature_uuid_le;
    dts_attr_list[APP_DTS_ATTR_FEATURE_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_FEATURE_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_FEATURE_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_FEATURE_CCCD]);

    /* Device Time Parameters: Read + Indicate */
    info.attr_prop = BT_GATT_PROP_RD_REQ | BT_GATT_PROP_IND_PROP;
    info.attr_uuid = dts_params_uuid_le;
    dts_attr_list[APP_DTS_ATTR_PARAMS_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_PARAMS_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_PARAMS_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_PARAMS_CCCD]);

    /* Device Time: Read + Indicate */
    info.attr_prop = BT_GATT_PROP_RD_REQ | BT_GATT_PROP_IND_PROP;
    info.attr_uuid = dts_time_uuid_le;
    dts_attr_list[APP_DTS_ATTR_TIME_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_TIME_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_TIME_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_TIME_CCCD]);

    /* Device Time Control Point: Write + Indicate */
    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_IND_PROP;
    info.attr_uuid = dts_ctrl_point_uuid_le;
    dts_attr_list[APP_DTS_ATTR_CTRL_PT_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_CTRL_PT_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_CTRL_PT_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_CTRL_PT_CCCD]);

    uint8_t count = 9;

#if DTS_FEATURES_TIME_LOGGING
    /* Time Change Log Data: Notify (conditional characteristic, DTS C.3) */
    info.attr_prop = BT_GATT_PROP_NTF_PROP;
    info.attr_uuid = dts_log_data_uuid_le;
    dts_attr_list[APP_DTS_ATTR_LOG_DATA_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_LOG_DATA_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_LOG_DATA_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_LOG_DATA_CCCD]);

    /* Record Access Control Point: Write + Indicate (conditional, DTS C.3) */
    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_IND_PROP;
    info.attr_uuid = dts_racp_uuid_le;
    dts_attr_list[APP_DTS_ATTR_RACP_CHAR] =
        bta_gatts_build_attr(BT_ATTR_TYPE_CHARACTER, &info,
                             &dts_attr_mem[APP_DTS_ATTR_RACP_CHAR]);

    info.attr_prop = BT_GATT_PROP_WR_REQ | BT_GATT_PROP_RD_REQ;
    info.attr_uuid = dts_cccd_uuid_le;
    dts_attr_list[APP_DTS_ATTR_RACP_CCCD] =
        bta_gatts_build_attr(BT_ATTR_TYPE_DESCRIPTOR, &info,
                             &dts_attr_mem[APP_DTS_ATTR_RACP_CCCD]);

    count += 4;
#endif /* DTS_FEATURES_TIME_LOGGING */

    if (p_attr_count != NULL)
    {
        *p_attr_count = count;
    }

    return dts_attr_list;
}

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */
int app_ble_dts_init(void)
{
    if (s_dts_env.initialized)
    {
        return -1;
    }

    /* Keep a callback registered before init() so that the common
     * "register callbacks first, then init" sequence keeps working. */
    const app_dts_cb_t *saved_cb = s_dts_env.p_cb;

    memset(&s_dts_env, 0, sizeof(s_dts_env));
    s_dts_env.p_cb = saved_cb;

    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        s_dts_env.conn[i].connhdl = BT_INVALID_HANDLE;
    }

    /* The DT_Features value is static for the lifetime of the device in
     * this implementation (DTS 3.1.1). */
    s_dts_env.dt_features    = (uint16_t)APP_DTS_CFG_FEATURES;
    s_dts_env.rtc_resolution = APP_DTS_CFG_RTC_RESOLUTION;
    s_dts_env.nlog_adj_limit = 0; /* log every Base_Time change (DTS 3.2.1.5) */

    /* Default time: epoch start of the primary supported epoch year.
     * The application should call app_ble_dts_set_time() to provide an
     * improved re-initialization value (DTS 3.3.1.5.1.1). */
    s_dts_env.time.base_time     = 0;
    s_dts_env.time.time_zone     = 0;
    s_dts_env.time.dst_offset    = 0;
    s_dts_env.time.time_source   = APP_DTS_TIME_SOURCE_UNKNOWN;
    s_dts_env.time.time_accuracy = APP_DTS_TIME_ACCURACY_UNKNOWN;
    s_dts_env.time.epoch_2000    =
        (APP_DTS_CFG_FEATURES & APP_DTS_FEATURE_EPOCH_2000_BIT) != 0;

    s_dts_env.dt_status  = s_dts_env.time.epoch_2000 ? APP_DTS_STATUS_EPOCH_2000 : 0;
    s_dts_env.dt_status |= APP_DTS_STATUS_TIME_FAULT | APP_DTS_STATUS_PROP_UPDATE_REQ;

    const bt_gatt_attr_t *attr_list = dts_build_attr_list(&dts_attr_count);

    bt_gatts_cfg_t svc_cfg = {0};
    int ret = bta_gatts_register_service(attr_list, dts_attr_count,
                                         app_ble_dts_server_callback, &svc_cfg);
    if (ret == 0)
    {
        s_dts_env.initialized = true;
        TRACE(1, "DTS: server registered, %d attrs", dts_attr_count);
    }
    else
    {
        TRACE(1, "DTS: register failed %d", ret);
    }

    return ret;
}

int app_ble_dts_deinit(void)
{
    if (!s_dts_env.initialized)
    {
        return -1;
    }

    bta_gatts_unregister_service(dts_attr_list);
    memset(&s_dts_env, 0, sizeof(s_dts_env));

    return 0;
}

void app_ble_dts_event_reg(const app_dts_cb_t *cb)
{
    s_dts_env.p_cb = cb;
}

int app_ble_dts_set_time(const app_dts_time_t *time)
{
    app_dts_time_update_t upd = {0};

    if (!s_dts_env.initialized || time == NULL)
    {
        return -1;
    }

    upd.base_time      = time->base_time;
    upd.time_zone      = time->time_zone;
    upd.dst_offset     = time->dst_offset;
    upd.time_source    = time->time_source;
    upd.time_accuracy  = time->time_accuracy;
    upd.flags          = time->utc_aligned     ? APP_DTS_UPDATE_FLAG_UTC_ALIGNED    : 0;
    upd.flags         |= time->qualified_local ? APP_DTS_UPDATE_FLAG_QUALIFIED_LOCAL : 0;
    upd.flags         |= time->epoch_2000      ? APP_DTS_UPDATE_FLAG_EPOCH_2000     : 0;

    dts_time_update_apply(false, &upd);

    return app_ble_dts_indicate_time(BT_INVALID_HANDLE);
}

int app_ble_dts_get_time(app_dts_time_t *time)
{
    if (!s_dts_env.initialized || time == NULL)
    {
        return -1;
    }

    *time = s_dts_env.time;
    return 0;
}

int app_ble_dts_time_fault(void)
{
    uint16_t dt_status_old;
    uint32_t base_time_old;

    if (!s_dts_env.initialized)
    {
        return -1;
    }

    dt_status_old = s_dts_env.dt_status;
    base_time_old = s_dts_env.time.base_time;

    /* A time fault clears UTC Aligned and Qualified Local Time and sets
     * Time Fault + Propose Time Update Request (DTS 3.3.1.5.1). */
    s_dts_env.dt_status &= ~(APP_DTS_STATUS_UTC_ALIGNED |
                             APP_DTS_STATUS_QUALIFIED_LOCAL_SYNC);
    s_dts_env.dt_status |= (APP_DTS_STATUS_TIME_FAULT |
                            APP_DTS_STATUS_PROP_UPDATE_REQ);

    s_dts_env.rtc_time_fault_counter++;
    s_dts_env.time.utc_aligned     = false;
    s_dts_env.time.qualified_local = false;
    s_dts_env.time.time_source     = APP_DTS_TIME_SOURCE_UNKNOWN;
    s_dts_env.time.time_accuracy   = APP_DTS_TIME_ACCURACY_UNKNOWN;

    dts_log_add(APP_DTS_LOG_TYPE_TIME_FAULT, dt_status_old,
                base_time_old, s_dts_env.time.base_time);

    if (s_dts_env.p_cb != NULL && s_dts_env.p_cb->cb_time_fault != NULL)
    {
        s_dts_env.p_cb->cb_time_fault();
    }

    return app_ble_dts_indicate_time(BT_INVALID_HANDLE);
}

int app_ble_dts_indicate_time(uint16_t connhdl)
{
    const bt_attr_t *svc = dts_get_attr(APP_DTS_ATTR_SERVICE);
    const bt_attr_t *ch  = dts_get_attr(APP_DTS_ATTR_TIME_CHAR);
    uint8_t buf[8];
    uint8_t len;

    if (!s_dts_env.initialized || svc == NULL || ch == NULL)
    {
        return -1;
    }

    len = dts_pack_time(buf, sizeof(buf));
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
        dts_conn_info_t *conn = dts_find_conn(connhdl);
        if (conn == NULL ||
                DTS_CCCD_MASK(conn->time_ind) != BT_GATT_CCCD_INDICATION)
        {
            return -1;
        }
        return bta_gatts_send_character_value(connhdl, false, &ntf, buf, len);
    }

    int ret = -1;
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        dts_conn_info_t *conn = &s_dts_env.conn[i];
        if (conn->connhdl == BT_INVALID_HANDLE)
        {
            continue;
        }
        if (DTS_CCCD_MASK(conn->time_ind) != BT_GATT_CCCD_INDICATION)
        {
            continue;
        }
        int r = bta_gatts_send_character_value(conn->connhdl, false, &ntf, buf, len);
        if (r == 0)
        {
            ret = 0;
        }
    }

    return ret;
}

#endif /* BLE_DTS_ENABLED */
