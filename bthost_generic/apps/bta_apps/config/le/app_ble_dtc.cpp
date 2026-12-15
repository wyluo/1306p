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

#ifdef BLE_DTC_ENABLED

#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "bta_ble_api.h"
#include "bta_gatt_api.h"

#include "app_ble_dtc.h"

#include "hal_trace.h"

#ifndef TRACE
#define TRACE(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#endif

/* -----------------------------------------------------------------------
 * Peer characteristic identification (16-bit UUIDs, little-endian)
 * --------------------------------------------------------------------- */
typedef enum app_ble_dtc_char_type
{
    APP_DTC_CHAR_FEATURE = 0,
    APP_DTC_CHAR_PARAMS,
    APP_DTC_CHAR_TIME,
    APP_DTC_CHAR_CTRL_POINT,
    APP_DTC_CHAR_LOG_DATA,
    APP_DTC_CHAR_RACP,
    APP_DTC_CHAR_MAX_NUM,
} app_ble_dtc_char_type_e;

/* -----------------------------------------------------------------------
 * Per-connection state
 * --------------------------------------------------------------------- */
typedef struct dtc_prf
{
    bt_gatt_prf_t head;
    bool in_use;

    bt_gatt_peer_serv_t *peer_service;
    bt_gatt_peer_char_t *peer_char[APP_DTC_CHAR_MAX_NUM];

    /* peer capabilities (DTP 4.5) */
    uint16_t dt_features;
    app_dtc_peer_info_t info;

    /* CCCD config pending flags (RACP requires log notify CCCD too) */
    bool cccd_done;
    bool log_ntf_done;
    bool racp_ind_done;
    bool ctrl_ind_done;

    /* segmentation reassembly for Time Change Log notifications */
    uint8_t seg_buf[64];
    uint8_t seg_len;
} dtc_prf_t;

/* -----------------------------------------------------------------------
 * Module environment
 * --------------------------------------------------------------------- */
typedef struct app_dtc_env
{
    uint8_t  prf_id;
    const app_dtc_cb_t *p_cb;
    dtc_prf_t conn[BLE_CONNECTION_MAX];
} app_dtc_env_t;

static app_dtc_env_t s_dtc_env = {0};

/* -----------------------------------------------------------------------
 * Byte helpers (DTS 1.7: least significant octet first)
 * --------------------------------------------------------------------- */
static inline uint16_t dtc_get_u16_le(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static inline uint32_t dtc_get_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline void dtc_put_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

static inline void dtc_put_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)((v >> 8) & 0xFF);
    p[2] = (uint8_t)((v >> 16) & 0xFF);
    p[3] = (uint8_t)(v >> 24);
}

/* -----------------------------------------------------------------------
 * Profile slot helpers
 * --------------------------------------------------------------------- */
static dtc_prf_t *dtc_get_prf(uint16_t connhdl)
{
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_dtc_env.conn[i].in_use && s_dtc_env.conn[i].head.connhdl == connhdl)
        {
            return &s_dtc_env.conn[i];
        }
    }
    return NULL;
}

static dtc_prf_t *dtc_alloc_prf(const bt_gatt_prf_t *prf)
{
    /* Reuse the existing slot when this connection is already registered
     * (e.g. app_ble_dtc_discover() called after BT_GATTC_EVENT_OPENED). */
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (s_dtc_env.conn[i].in_use && s_dtc_env.conn[i].head.connhdl == prf->connhdl)
        {
            s_dtc_env.conn[i].head = *prf;
            return &s_dtc_env.conn[i];
        }
    }
    for (int i = 0; i < BLE_CONNECTION_MAX; i++)
    {
        if (!s_dtc_env.conn[i].in_use)
        {
            memset(&s_dtc_env.conn[i], 0, sizeof(dtc_prf_t));
            s_dtc_env.conn[i].in_use = true;
            s_dtc_env.conn[i].head   = *prf;
            return &s_dtc_env.conn[i];
        }
    }
    return NULL;
}

static void dtc_free_prf(dtc_prf_t *prf)
{
    memset(prf, 0, sizeof(dtc_prf_t));
}

/* -----------------------------------------------------------------------
 * Callback dispatch
 * --------------------------------------------------------------------- */
static void dtc_cb_discovered(uint16_t connhdl, const app_dtc_peer_info_t *info)
{
    if (s_dtc_env.p_cb != NULL && s_dtc_env.p_cb->cb_discovered != NULL)
    {
        s_dtc_env.p_cb->cb_discovered(connhdl, info);
    }
}

static void dtc_cb_time_indicated(uint16_t connhdl, const app_dtc_time_t *time)
{
    if (s_dtc_env.p_cb != NULL && s_dtc_env.p_cb->cb_time_indicated != NULL)
    {
        s_dtc_env.p_cb->cb_time_indicated(connhdl, time);
    }
}

static void dtc_cb_update_result(uint16_t connhdl, app_dtc_update_type_e type,
                                 uint8_t resp_value, uint16_t rej_flags)
{
    if (s_dtc_env.p_cb != NULL && s_dtc_env.p_cb->cb_time_update_result != NULL)
    {
        s_dtc_env.p_cb->cb_time_update_result(connhdl, type, resp_value, rej_flags);
    }
}

static void dtc_cb_log_record(uint16_t connhdl, const app_dtc_log_record_t *rec)
{
    if (s_dtc_env.p_cb != NULL && s_dtc_env.p_cb->cb_log_record != NULL)
    {
        s_dtc_env.p_cb->cb_log_record(connhdl, rec);
    }
}

static void dtc_cb_log_done(uint16_t connhdl, uint8_t request_opcode,
                            uint8_t resp_code_value)
{
    if (s_dtc_env.p_cb != NULL && s_dtc_env.p_cb->cb_log_done != NULL)
    {
        s_dtc_env.p_cb->cb_log_done(connhdl, request_opcode, resp_code_value);
    }
}

/* -----------------------------------------------------------------------
 * Characteristic UUID matching
 * --------------------------------------------------------------------- */
static app_ble_dtc_char_type_e dtc_match_char_uuid(const bt_gatt_peer_char_t *c)
{
    bt_gatt_peer_char_uuid_t uuid = {0};

    bta_gattc_get_character_uuid(c, &uuid);

    if (uuid.uuid_le == NULL)
    {
        return APP_DTC_CHAR_MAX_NUM;
    }

    /* 16-bit UUID comparison on the little-endian byte pair */
    if (uuid.uuid_le != uuid.uuid_16_le)
    {
        return APP_DTC_CHAR_MAX_NUM; /* 128-bit UUID: not a DTS char */
    }

    uint16_t uuid16 = (uint16_t)uuid.uuid_16_le[0] |
                      ((uint16_t)uuid.uuid_16_le[1] << 8);

    switch (uuid16)
    {
        case APP_DTC_CHAR_FEATURE_UUID:
            return APP_DTC_CHAR_FEATURE;
        case APP_DTC_CHAR_PARAMS_UUID:
            return APP_DTC_CHAR_PARAMS;
        case APP_DTC_CHAR_TIME_UUID:
            return APP_DTC_CHAR_TIME;
        case APP_DTC_CHAR_CTRL_POINT_UUID:
            return APP_DTC_CHAR_CTRL_POINT;
        case APP_DTC_CHAR_LOG_DATA_UUID:
            return APP_DTC_CHAR_LOG_DATA;
        case APP_DTC_CHAR_RACP_UUID:
            return APP_DTC_CHAR_RACP;
        default:
            return APP_DTC_CHAR_MAX_NUM;
    }
}

/* -----------------------------------------------------------------------
 * CCCD handling (DTP 4.9/4.10: indications for DTCP/RACP, notifications
 * for the Time Change Log Data characteristic)
 * --------------------------------------------------------------------- */
static int dtc_write_cccd(dtc_prf_t *dtc, bt_gatt_peer_char_t *c, uint16_t value)
{
    return bta_gattc_write_descriptor_value(&dtc->head, c,
                                            APP_DTC_GATT_UUID_CCCD,
                                            (uint8_t *)&value, sizeof(value));
}

/* After characteristics have been discovered, enable all needed CCCDs.
 * The DTCP indication CCCD is mandatory before any DTCP procedure
 * (DTP 4.9); the log notify + RACP indication CCCDs precede RACP use
 * (DTP 4.8/4.10). */
static void dtc_cccd_next(dtc_prf_t *dtc);

static void dtc_start_cccd_config(dtc_prf_t *dtc)
{
    if (dtc->cccd_done)
    {
        return;
    }

    if (dtc->peer_char[APP_DTC_CHAR_TIME] != NULL)
    {
        dtc_write_cccd(dtc, dtc->peer_char[APP_DTC_CHAR_TIME],
                       BT_GATT_CCCD_INDICATION);
        return;
    }

    dtc_cccd_next(dtc);
}

/* Sequential CCCD state machine: TIME -> DTCP -> LOG -> RACP */
static void dtc_cccd_next(dtc_prf_t *dtc)
{
    if (!dtc->ctrl_ind_done && dtc->peer_char[APP_DTC_CHAR_CTRL_POINT] != NULL)
    {
        dtc_write_cccd(dtc, dtc->peer_char[APP_DTC_CHAR_CTRL_POINT],
                       BT_GATT_CCCD_INDICATION);
        return;
    }

    if (!dtc->log_ntf_done && dtc->peer_char[APP_DTC_CHAR_LOG_DATA] != NULL)
    {
        dtc_write_cccd(dtc, dtc->peer_char[APP_DTC_CHAR_LOG_DATA],
                       BT_GATT_CCCD_NOTIFICATION);
        return;
    }

    if (!dtc->racp_ind_done && dtc->peer_char[APP_DTC_CHAR_RACP] != NULL)
    {
        dtc_write_cccd(dtc, dtc->peer_char[APP_DTC_CHAR_RACP],
                       BT_GATT_CCCD_INDICATION);
        return;
    }

    /* All CCCDs written: discovery phase fully complete */
    dtc->cccd_done = true;
    dtc_cb_discovered(dtc->head.connhdl, &dtc->info);
}

/* -----------------------------------------------------------------------
 * Value parsing
 * --------------------------------------------------------------------- */

/* DT Feature: [E2E_CRC u16][DT_Features u16] (DTS Table 3.2) */
static void dtc_parse_feature(dtc_prf_t *dtc, const uint8_t *value, uint16_t len)
{
    if (len < 4)
    {
        return;
    }

    dtc->info.dt_features = dtc_get_u16_le(&value[2]);

    TRACE(1, "DTC: peer DT_Features=0x%04x", dtc->info.dt_features);
}

/* DT Parameters (DTS Table 3.4):
 * [RTC_Resolution u16][Max_RTC_Drift_Limit u16][Max_Days_Until_Sync_Loss u16]
 * [Non_Logged_Time_Adjustment_Limit u16] -- fields present per features */
static void dtc_parse_params(dtc_prf_t *dtc, const uint8_t *value, uint16_t len)
{
    uint16_t idx = 0;

    if (len < 2)
    {
        return;
    }

    dtc->info.rtc_resolution = dtc_get_u16_le(&value[idx]);
    idx += 2;

    if ((dtc->info.dt_features & APP_DTC_FEATURE_RTC_DRIFT_TRACKING_BIT) &&
            len >= idx + 4)
    {
        dtc->info.max_drift_limit    = dtc_get_u16_le(&value[idx]);
        idx += 2;
        dtc->info.max_days_sync_loss = dtc_get_u16_le(&value[idx]);
        idx += 2;
    }

    if ((dtc->info.dt_features & APP_DTC_FEATURE_TIME_CHANGE_LOGGING_BIT) &&
            len >= idx + 2)
    {
        dtc->info.nlog_adj_limit = dtc_get_u16_le(&value[idx]);
        idx += 2;
    }
}

/* DT characteristic: [Base_Time u32][Time_Zone s8][DST_Offset u8]
 * [DT_Status u16] (DTS Table 3.6, 8 octets) */
static void dtc_parse_time(dtc_prf_t *dtc, const uint8_t *value, uint16_t len)
{
    app_dtc_time_t time = {0};

    if (len < 8)
    {
        return;
    }

    time.base_time  = dtc_get_u32_le(&value[0]);
    time.time_zone  = (int8_t)value[4];
    time.dst_offset = value[5];
    time.dt_status  = dtc_get_u16_le(&value[6]);

    TRACE(1, "DTC: DT ind status=0x%04x", time.dt_status);
    dtc_cb_time_indicated(dtc->head.connhdl, &time);
}

/* -----------------------------------------------------------------------
 * Time Change Log notification reassembly (DTS 3.4.1.2)
 *
 * Notification: [Segmentation_Header u8][record data...]
 * Segmentation_Header: bit0 First, bit1 Last, bits2..7 rolling number.
 * This implementation parses a single-segment record directly and
 * buffers multi-segment records until the Last Segment bit arrives.
 * --------------------------------------------------------------------- */
static void dtc_parse_log_record(dtc_prf_t *dtc, const uint8_t *rec, uint16_t len)
{
    app_dtc_log_record_t log = {0};

    /* Record layout for the mandatory fields (DTS Table 3.10):
     * [Sequence_Number u16][Event_Log_Type u8][Event_Log_Flags 3B]
     * [DT_Status u16][DT_Status_Old u16][RTC_Time_Fault_Counter u16]
     * [Time_Zone s8][DST_Offset u8][Time_Source u8][Time_Accuracy u8]
     * [Base_Time u32][Base_Time_Old u32] = 24 octets minimum */
    if (len < 24)
    {
        TRACE(1, "DTC: log record too short %d", len);
        return;
    }

    log.sequence_number        = dtc_get_u16_le(&rec[0]);
    log.event_log_type         = rec[2];
    /* rec[3..5] = Event_Log_Flags (optional fields, not parsed here) */
    log.dt_status              = dtc_get_u16_le(&rec[6]);
    log.rtc_time_fault_counter = dtc_get_u16_le(&rec[10]);
    log.time_zone              = (int8_t)rec[12];
    log.dst_offset             = rec[13];
    log.time_source            = rec[14];
    log.time_accuracy          = rec[15];
    log.base_time              = dtc_get_u32_le(&rec[16]);
    log.base_time_old          = dtc_get_u32_le(&rec[20]);

    dtc_cb_log_record(dtc->head.connhdl, &log);
}

static void dtc_handle_log_notification(dtc_prf_t *dtc,
                                        const uint8_t *value, uint16_t len)
{
    if (len < 1)
    {
        return;
    }

    uint8_t seg_hdr = value[0];
    bool first = (seg_hdr & 0x01) != 0;
    bool last  = (seg_hdr & 0x02) != 0;
    const uint8_t *payload = &value[1];
    uint16_t payload_len = len - 1;

    if (first && last)
    {
        dtc_parse_log_record(dtc, payload, payload_len);
        return;
    }

    /* multi-segment reassembly */
    if (first)
    {
        dtc->seg_len = 0;
    }

    if (dtc->seg_len + payload_len > sizeof(dtc->seg_buf))
    {
        TRACE(0, "DTC: seg buffer overflow");
        dtc->seg_len = 0;
        return;
    }

    memcpy(&dtc->seg_buf[dtc->seg_len], payload, payload_len);
    dtc->seg_len += payload_len;

    if (last)
    {
        dtc_parse_log_record(dtc, dtc->seg_buf, dtc->seg_len);
        dtc->seg_len = 0;
    }
}

/* -----------------------------------------------------------------------
 * DTCP response handling (DTP 4.9.6)
 *
 * DTCP Response: [Opcode=0x09][Request_Opcode u8][Response_Value u8]
 * [Rejection_Flags u16 when Response_Value == Procedure Rejected] */
static void dtc_handle_dtcp_indication(dtc_prf_t *dtc,
                                       const uint8_t *value, uint16_t len)
{
    if (len < 3 || value[0] != APP_DTC_DTCP_RSP_RESPONSE)
    {
        /* Report Active Time Adjustments (0x07) is not requested by this
         * implementation; ignore unknown response opcodes. */
        return;
    }

    uint8_t request_opcode = value[1];
    uint8_t resp_value     = value[2];
    uint16_t rej_flags      = 0;
    app_dtc_update_type_e type = APP_DTC_UPDATE_PROPOSE;

    if (request_opcode == APP_DTC_DTCP_REQ_FORCE_UPDATE)
    {
        type = APP_DTC_UPDATE_FORCE;
    }

    if (resp_value == APP_DTC_DTCP_RESP_PROCEDURE_REJECTED && len >= 5)
    {
        rej_flags = dtc_get_u16_le(&value[3]);
    }

    TRACE(2, "DTC: DTCP rsp op=0x%02x val=0x%02x flags=0x%04x",
          request_opcode, resp_value, rej_flags);

    dtc_cb_update_result(dtc->head.connhdl, type, resp_value, rej_flags);
}

/* RACP responses (DTP 4.10):
 * [Opcode][Operator=Null][payload...] */
static void dtc_handle_racp_indication(dtc_prf_t *dtc,
                                       const uint8_t *value, uint16_t len)
{
    if (len < 4)
    {
        /* Response Code payload needs [Opcode][Operator][ReqOpcode][Value]:
         * guard against reading beyond the received buffer. */
        return;
    }

    uint8_t opcode = value[0];

    switch (opcode)
    {
        case APP_DTC_RACP_RSP_NUM_STORED_RECORDS:
            /* [Number of Records u16] */
            if (len >= 4)
            {
                TRACE(1, "DTC: %d log records stored",
                      dtc_get_u16_le(&value[2]));
            }
            break;

        case APP_DTC_RACP_RSP_COMBINED_REPORT:
            /* operand = number of records sent; 0 means no records */
            if (len >= 4)
            {
                TRACE(1, "DTC: combined report, %d records",
                      dtc_get_u16_le(&value[2]));
            }
            break;

        case APP_DTC_RACP_RSP_RESPONSE_CODE:
            /* [Request Opcode u8][Response_Code_Value u8] */
            dtc_cb_log_done(dtc->head.connhdl, value[2], value[3]);
            break;

        default:
            break;
    }
}

/* -----------------------------------------------------------------------
 * GATT client callback (event state machine, DTP 4.2~4.10)
 * --------------------------------------------------------------------- */
static void dtc_on_opened(bt_gatt_prf_t *prf)
{
    dtc_prf_t *dtc = dtc_alloc_prf(prf);

    if (dtc == NULL)
    {
        TRACE(0, "DTC: no free slot for connhdl=0x%04x", prf->connhdl);
        return;
    }

    /* DTP 4.2.1: discover the Device Time Service */
    bta_gattc_discover_service(&dtc->head, APP_DTC_SVC_UUID, NULL);
}

static void dtc_on_service(dtc_prf_t *dtc, bt_gattc_service_t *p)
{
    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "DTC: DTS discovery error=0x%02x", p->error_code);
        return;
    }

    dtc->peer_service = p->service;
    /* DTP 4.3.1: discover all characteristics of the service */
    bta_gattc_discover_all_characters(&dtc->head, p->service);
}

static void dtc_on_character(dtc_prf_t *dtc, bt_gattc_character_t *p)
{
    bt_gatt_peer_char_t *c = p->character;

    if (p->error_code == BT_ATT_ERR_NO_ERROR && c != NULL)
    {
        app_ble_dtc_char_type_e type = dtc_match_char_uuid(c);

        if (type < APP_DTC_CHAR_MAX_NUM)
        {
            dtc->peer_char[type] = c;
        }
    }

    if (p->discover_cmpl)
    {
        /* Read DT Feature first (DTP 4.3.1: the client should evaluate the
         * feature bits before reading other characteristics). The
         * remaining reads are chained in the read-rsp handler. */
        if (dtc->peer_char[APP_DTC_CHAR_FEATURE] != NULL)
        {
            bta_gattc_read_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_FEATURE]);
        }
        else
        {
            /* No DT Feature char: start CCCD configuration directly */
            dtc_start_cccd_config(dtc);
        }
    }
}

static void dtc_on_char_read_rsp(dtc_prf_t *dtc, bt_gattc_char_read_rsp_t *p)
{
    /* Explicit application reads (app_ble_dtc_read_time/read_features/
     * read_params) issued after discovery must not re-enter the CCCD
     * configuration phase. They are detected by the discovery phase being
     * already complete. */
    bool discovery_phase = !dtc->cccd_done;

    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "DTC: read rsp error=0x%02x", p->error_code);
        if (discovery_phase)
        {
            dtc_start_cccd_config(dtc);
        }
        return;
    }

    /* Identify which characteristic was read and chain the next one.
     * Application-issued explicit reads (discovery already complete) are
     * parsed and reported, then return immediately - they must neither
     * chain further discovery reads nor re-enter the CCCD configuration
     * phase. */
    if (p->character == dtc->peer_char[APP_DTC_CHAR_FEATURE])
    {
        dtc_parse_feature(dtc, p->value, p->value_len);

        if (!discovery_phase)
        {
            /* Application-issued read_features: nothing else to do */
            return;
        }

        if (dtc->peer_char[APP_DTC_CHAR_PARAMS] != NULL)
        {
            bta_gattc_read_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_PARAMS]);
            return;
        }
    }
    else if (p->character == dtc->peer_char[APP_DTC_CHAR_PARAMS])
    {
        dtc_parse_params(dtc, p->value, p->value_len);

        if (!discovery_phase)
        {
            /* Application-issued read_params: nothing else to do */
            return;
        }
    }
    else if (p->character == dtc->peer_char[APP_DTC_CHAR_TIME])
    {
        /* Explicit read of the Device Time characteristic
         * (app_ble_dtc_read_time): report it the same way as an
         * indication so the application gets a uniform callback. */
        dtc_parse_time(dtc, p->value, p->value_len);

        if (!discovery_phase)
        {
            /* Application-issued read_time: nothing else to do */
            return;
        }
    }
    else
    {
        /* Unrelated characteristic read: nothing to do */
        return;
    }

    /* Initial discovery chain finished: continue with the CCCD
     * configuration phase (only reached from FEATURE/PARAMS discovery
     * reads) */
    dtc_start_cccd_config(dtc);
}

static void dtc_on_desc_write_rsp(dtc_prf_t *dtc, bt_gattc_desc_write_rsp_t *p)
{
    if (p->error_code != BT_ATT_ERR_NO_ERROR)
    {
        TRACE(1, "DTC: CCCD write error=0x%02x", p->error_code);
        if (p->error_code == BT_ATT_ERR_INSUFF_AUTHEN ||
                p->error_code == BT_ATT_ERR_INSUFF_ENCRYPT)
        {
            /* Retry after the link becomes encrypted (BT_GATTC_EVENT_CONN_-
             * ENCRYPTED triggers dtc_cccd_next again via cccd_done reset) */
        }
        return;
    }

    if (p->character == dtc->peer_char[APP_DTC_CHAR_TIME])
    {
        dtc_cccd_next(dtc);
    }
    else if (p->character == dtc->peer_char[APP_DTC_CHAR_CTRL_POINT])
    {
        dtc->ctrl_ind_done = true;
        dtc_cccd_next(dtc);
    }
    else if (p->character == dtc->peer_char[APP_DTC_CHAR_LOG_DATA])
    {
        dtc->log_ntf_done = true;
        dtc_cccd_next(dtc);
    }
    else if (p->character == dtc->peer_char[APP_DTC_CHAR_RACP])
    {
        dtc->racp_ind_done = true;
        dtc_cccd_next(dtc);
    }
}

static bool dtc_gattc_callback(bt_gatt_prf_t *prf, bt_gattc_event_t event,
                               bt_gattc_callback_param_t param)
{
    if (event == BT_GATTC_EVENT_OPENED)
    {
        dtc_on_opened(prf);
        return true;
    }

    dtc_prf_t *dtc = dtc_get_prf(prf->connhdl);
    if (dtc == NULL)
    {
        return false;
    }

    switch (event)
    {
        case BT_GATTC_EVENT_CLOSED:
            dtc_free_prf(dtc);
            break;
        case BT_GATTC_EVENT_SERVICE:
            dtc_on_service(dtc, param.service);
            break;
        case BT_GATTC_EVENT_CHARACTER:
            dtc_on_character(dtc, param.character);
            break;
        case BT_GATTC_EVENT_CHAR_READ_RSP:
            dtc_on_char_read_rsp(dtc, param.char_read_rsp);
            break;
        case BT_GATTC_EVENT_DESC_WRITE_RSP:
            dtc_on_desc_write_rsp(dtc, param.desc_write_rsp);
            break;
        case BT_GATTC_EVENT_NOTIFY:
        {
            /* bt_gattc_recv_notify_t covers both notifications and
             * indications (is_indicate flag). */
            bt_gattc_recv_notify_t *p = param.notify;

            if (p->is_indicate)
            {
                if (p->character == dtc->peer_char[APP_DTC_CHAR_TIME])
                {
                    dtc_parse_time(dtc, p->value, p->value_len);
                }
                else if (p->character == dtc->peer_char[APP_DTC_CHAR_CTRL_POINT])
                {
                    dtc_handle_dtcp_indication(dtc, p->value, p->value_len);
                }
                else if (p->character == dtc->peer_char[APP_DTC_CHAR_RACP])
                {
                    dtc_handle_racp_indication(dtc, p->value, p->value_len);
                }
            }
            else
            {
                if (p->character == dtc->peer_char[APP_DTC_CHAR_LOG_DATA])
                {
                    dtc_handle_log_notification(dtc, p->value, p->value_len);
                }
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
int app_ble_dtc_discover(uint16_t connhdl)
{
    bt_gatt_prf_t *prf = bta_gattc_get_profile(s_dtc_env.prf_id, connhdl);

    if (prf == NULL)
    {
        return -1;
    }

    dtc_prf_t *dtc = dtc_alloc_prf(prf);
    if (dtc == NULL)
    {
        return -1;
    }

    return bta_gattc_discover_service(&dtc->head, APP_DTC_SVC_UUID, NULL);
}

int app_ble_dtc_read_time(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_TIME] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&dtc->head,
                                          dtc->peer_char[APP_DTC_CHAR_TIME]);
}

int app_ble_dtc_read_features(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_FEATURE] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&dtc->head,
                                          dtc->peer_char[APP_DTC_CHAR_FEATURE]);
}

int app_ble_dtc_read_params(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_PARAMS] == NULL)
    {
        return -1;
    }

    return bta_gattc_read_character_value(&dtc->head,
                                          dtc->peer_char[APP_DTC_CHAR_PARAMS]);
}

int app_ble_dtc_time_update(uint16_t connhdl, app_dtc_update_type_e type,
                            uint16_t flags, uint32_t base_time,
                            int8_t time_zone, uint8_t dst_offset,
                            uint8_t time_source, uint8_t time_accuracy)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);
    uint8_t buf[11]; /* opcode(1) + Time Update operand (10, DTS Table 3.16) */

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_CTRL_POINT] == NULL)
    {
        return -1;
    }

    if (!dtc->ctrl_ind_done)
    {
        /* DTCP CCCD must be configured for indications before any DTCP
         * procedure (DTP 4.9). */
        TRACE(0, "DTC: DTCP CCCD not configured");
        return -2;
    }

    /* DTP 4.9.3.1: never claim UTC alignment for a manual source */
    if (time_source == APP_DTC_TIME_SOURCE_MANUAL)
    {
        flags &= ~APP_DTC_UPDATE_FLAG_UTC_ALIGNED;
        flags &= ~APP_DTC_UPDATE_FLAG_QUALIFIED_LOCAL;
    }

    buf[0] = (type == APP_DTC_UPDATE_FORCE) ? APP_DTC_DTCP_REQ_FORCE_UPDATE
             : APP_DTC_DTCP_REQ_PROPOSE_UPDATE;
    dtc_put_u16_le(&buf[1], flags);
    dtc_put_u32_le(&buf[3], base_time);
    buf[7]  = (uint8_t)time_zone;
    buf[8]  = dst_offset;
    buf[9]  = time_source;
    buf[10] = time_accuracy;

    return bta_gattc_write_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_CTRL_POINT],
                                           buf, sizeof(buf));
}

int app_ble_dtc_log_get_all(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);
    uint8_t buf[2];

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_RACP] == NULL)
    {
        return -1;
    }

    if (!dtc->racp_ind_done || !dtc->log_ntf_done)
    {
        /* RACP indication CCCD and log notification CCCD must both be
         * configured before an RACP procedure (DTP 4.8/4.10). */
        TRACE(0, "DTC: RACP/log CCCD not configured");
        return -2;
    }

    buf[0] = APP_DTC_RACP_OP_REPORT_STORED_RECORDS;
    buf[1] = APP_DTC_RACP_OPERATOR_ALL_RECORDS;

    return bta_gattc_write_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_RACP],
                                           buf, sizeof(buf));
}

int app_ble_dtc_log_get_count(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);
    uint8_t buf[2];

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_RACP] == NULL)
    {
        return -1;
    }

    if (!dtc->racp_ind_done || !dtc->log_ntf_done)
    {
        return -2;
    }

    buf[0] = APP_DTC_RACP_OP_REPORT_NUM_RECORDS;
    buf[1] = APP_DTC_RACP_OPERATOR_ALL_RECORDS;

    return bta_gattc_write_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_RACP],
                                           buf, sizeof(buf));
}

int app_ble_dtc_log_abort(uint16_t connhdl)
{
    dtc_prf_t *dtc = dtc_get_prf(connhdl);
    uint8_t buf[2];

    if (dtc == NULL || dtc->peer_char[APP_DTC_CHAR_RACP] == NULL)
    {
        return -1;
    }

    buf[0] = APP_DTC_RACP_OP_ABORT_OPERATION;
    buf[1] = APP_DTC_RACP_OPERATOR_NULL;

    return bta_gattc_write_character_value(&dtc->head,
                                           dtc->peer_char[APP_DTC_CHAR_RACP],
                                           buf, sizeof(buf));
}

int app_ble_dtc_init(void)
{
    bt_gattc_cfg_t cfg = {0};

    /* Keep a callback registered before init() so that the common
     * "register callbacks first, then init" sequence keeps working. */
    const app_dtc_cb_t *saved_cb = s_dtc_env.p_cb;

    memset(&s_dtc_env, 0, sizeof(s_dtc_env));
    s_dtc_env.p_cb = saved_cb;

    s_dtc_env.prf_id = bta_gattc_register_profile(dtc_gattc_callback, &cfg);

    TRACE(1, "DTC: client registered prf_id=%d", s_dtc_env.prf_id);

    return 0;
}

int app_ble_dtc_deinit(void)
{
    bta_gattc_unregister_profile(s_dtc_env.prf_id);
    memset(&s_dtc_env, 0, sizeof(s_dtc_env));
    return 0;
}

void app_ble_dtc_event_reg(const app_dtc_cb_t *cb)
{
    s_dtc_env.p_cb = cb;
}

#endif /* BLE_DTC_ENABLED */
