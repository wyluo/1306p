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

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef BLE_DTC_ENABLED

/*****************************************************************************
 * Device Time Profile (Client role) - Bluetooth SIG DTP v1.0
 *
 * The Client interacts with a peer Device Time Server (DTS):
 *  - discovers the DTS service (0x1847) and its characteristics
 *  - reads DT Feature / DT Parameters / Device Time
 *  - performs DTCP procedures (Propose/Force Time Update, ...)
 *  - optionally retrieves time change log records via RACP
 *
 * DTP 4.7.2.1/4.7.2.2: when a DT characteristic indication reports
 * Time Fault or Propose Time Update Request, the Client shall initiate a
 * Propose Time Update procedure.
 *****************************************************************************/

/* -----------------------------------------------------------------------
 * Peer DTS UUIDs (16-bit, little-endian)
 * --------------------------------------------------------------------- */
#define APP_DTC_GATT_UUID_CCCD          (0x2902)

#define APP_DTC_SVC_UUID                (0x1847)
#define APP_DTC_CHAR_FEATURE_UUID       (0x2B8E)
#define APP_DTC_CHAR_PARAMS_UUID        (0x2B8F)
#define APP_DTC_CHAR_TIME_UUID          (0x2B90)
#define APP_DTC_CHAR_CTRL_POINT_UUID    (0x2B91)
#define APP_DTC_CHAR_LOG_DATA_UUID      (0x2B92)
#define APP_DTC_CHAR_RACP_UUID          (0x2B93)

/* -----------------------------------------------------------------------
 * DT_Status flags (DTS Table 3.7)
 * --------------------------------------------------------------------- */
#define APP_DTC_STATUS_TIME_FAULT             (1 << 0)
#define APP_DTC_STATUS_UTC_ALIGNED            (1 << 1)
#define APP_DTC_STATUS_QUALIFIED_LOCAL_SYNC   (1 << 2)
#define APP_DTC_STATUS_PROP_UPDATE_REQ        (1 << 3)
#define APP_DTC_STATUS_EPOCH_2000             (1 << 4)
#define APP_DTC_STATUS_NON_LOGGED_ACTIVE      (1 << 5)
#define APP_DTC_STATUS_LOG_CONSOLIDATION      (1 << 6)

/* -----------------------------------------------------------------------
 * DT_Features bits (DTS Table 3.3)
 * --------------------------------------------------------------------- */
#define APP_DTC_FEATURE_E2E_CRC_BIT              (1 << 0)
#define APP_DTC_FEATURE_TIME_CHANGE_LOGGING_BIT  (1 << 1)
#define APP_DTC_FEATURE_SECOND_FRACTIONS_BIT     (1 << 2)
#define APP_DTC_FEATURE_TIME_DATE_DISPLAYED_BIT  (1 << 3)
#define APP_DTC_FEATURE_DISPLAYED_FORMATS_BIT    (1 << 4)
#define APP_DTC_FEATURE_DISPLAYED_FORMATS_CHG_BIT (1 << 5)
#define APP_DTC_FEATURE_SEPARATE_USER_TIMELINE_BIT (1 << 6)
#define APP_DTC_FEATURE_AUTHORIZATION_REQUIRED_BIT (1 << 7)
#define APP_DTC_FEATURE_RTC_DRIFT_TRACKING_BIT   (1 << 8)
#define APP_DTC_FEATURE_EPOCH_1900_BIT           (1 << 9)
#define APP_DTC_FEATURE_EPOCH_2000_BIT           (1 << 10)
#define APP_DTC_FEATURE_PROP_NLOG_LIMIT_BIT      (1 << 11)
#define APP_DTC_FEATURE_RETRIEVE_ACTIVE_ADJ_BIT  (1 << 12)

/* -----------------------------------------------------------------------
 * Time_Update_Flags bits (DTS Table 3.17)
 * --------------------------------------------------------------------- */
#define APP_DTC_UPDATE_FLAG_UTC_ALIGNED       (1 << 0)
#define APP_DTC_UPDATE_FLAG_QUALIFIED_LOCAL   (1 << 1)
#define APP_DTC_UPDATE_FLAG_ADJ_MANUAL        (1 << 2)
#define APP_DTC_UPDATE_FLAG_ADJ_EXTERNAL      (1 << 3)
#define APP_DTC_UPDATE_FLAG_ADJ_TIME_ZONE     (1 << 4)
#define APP_DTC_UPDATE_FLAG_ADJ_DST           (1 << 5)
#define APP_DTC_UPDATE_FLAG_EPOCH_2000        (1 << 6)
#define APP_DTC_UPDATE_FLAG_FRACTIONS_INVALID (1 << 7)

/* -----------------------------------------------------------------------
 * Time_Source enumerations (GATT Specification Supplement [3])
 * --------------------------------------------------------------------- */
#define APP_DTC_TIME_SOURCE_UNKNOWN           (0x00)
#define APP_DTC_TIME_SOURCE_NTP               (0x01)
#define APP_DTC_TIME_SOURCE_GPS               (0x02)
#define APP_DTC_TIME_SOURCE_RADIO             (0x03)
#define APP_DTC_TIME_SOURCE_MANUAL            (0x04)
#define APP_DTC_TIME_SOURCE_UTC               (0x05)

/* Time_Accuracy field (Time Accuracy characteristic, GATT Spec
 * Supplement [3]): value in 1/8 second units. 0xFF = unknown
 * (DTS 3.4.1.14: logged as Unknown for Manual/Unknown sources). */
#define APP_DTC_TIME_ACCURACY_UNKNOWN         (0xFF)

/* -----------------------------------------------------------------------
 * DTCP opcodes / response values / rejection flags
 * --------------------------------------------------------------------- */
#define APP_DTC_DTCP_REQ_PROPOSE_UPDATE       (0x02)
#define APP_DTC_DTCP_REQ_FORCE_UPDATE         (0x03)
#define APP_DTC_DTCP_REQ_PROP_NLOG_LIMIT      (0x04)
#define APP_DTC_DTCP_REQ_RETRIEVE_ACTIVE_ADJ  (0x05)
#define APP_DTC_DTCP_RSP_REPORT_ACTIVE_ADJ    (0x07)
#define APP_DTC_DTCP_RSP_RESPONSE             (0x09)

#define APP_DTC_DTCP_RESP_RESERVED            (0x00)
#define APP_DTC_DTCP_RESP_SUCCESS             (0x01)
#define APP_DTC_DTCP_RESP_OPCODE_NOT_SUP      (0x02)
#define APP_DTC_DTCP_RESP_INVALID_OPERAND     (0x03)
#define APP_DTC_DTCP_RESP_OPERATION_FAILED    (0x04)
#define APP_DTC_DTCP_RESP_PROCEDURE_REJECTED  (0x05)
#define APP_DTC_DTCP_RESP_DEVICE_BUSY         (0x07)

#define APP_DTC_REJ_BASE_TIME_UNREALISTIC     (1 << 0)
#define APP_DTC_REJ_NOT_AUTHORIZED            (1 << 1)
#define APP_DTC_REJ_FIELD_OUT_OF_RANGE        (1 << 2)
#define APP_DTC_REJ_SRC_NOT_UTC_ALIGNED       (1 << 3)
#define APP_DTC_REJ_ACCURACY_OUT_OF_RANGE     (1 << 4)
#define APP_DTC_REJ_SRC_LOWER_QUALITY         (1 << 5)
#define APP_DTC_REJ_EPOCH_MISMATCH            (1 << 6)
#define APP_DTC_REJ_LACK_OF_PRECISION         (1 << 8)
#define APP_DTC_REJ_BASE_REJ_LOCAL_ACCEPTED   (1 << 9)
#define APP_DTC_REJ_LOCAL_REJ_BASE_ACCEPTED   (1 << 10)

/* -----------------------------------------------------------------------
 * RACP opcodes / operators / response codes (DTS Tables 3.24~3.27)
 * --------------------------------------------------------------------- */
#define APP_DTC_RACP_OP_REPORT_STORED_RECORDS (0x01)
#define APP_DTC_RACP_OP_REPORT_NUM_RECORDS    (0x03)
#define APP_DTC_RACP_OP_ABORT_OPERATION       (0x04)
#define APP_DTC_RACP_RSP_COMBINED_REPORT      (0x05)
#define APP_DTC_RACP_RSP_RESPONSE_CODE        (0x06)
#define APP_DTC_RACP_RSP_NUM_STORED_RECORDS   (0x07)

#define APP_DTC_RACP_OPERATOR_NULL            (0x00)
#define APP_DTC_RACP_OPERATOR_ALL_RECORDS     (0x01)
#define APP_DTC_RACP_OPERATOR_FIRST_RECORD    (0x05)
#define APP_DTC_RACP_OPERATOR_LAST_RECORD     (0x06)

#define APP_DTC_RACP_RESP_SUCCESS             (0x01)
#define APP_DTC_RACP_RESP_OPCODE_NOT_SUP      (0x02)
#define APP_DTC_RACP_RESP_INVALID_OPERATOR    (0x03)
#define APP_DTC_RACP_RESP_OPER_NOT_SUPPORTED  (0x04)
#define APP_DTC_RACP_RESP_INVALID_OPERAND     (0x05)
#define APP_DTC_RACP_RESP_NO_RECORDS_FOUND    (0x06)
#define APP_DTC_RACP_RESP_ABORT_UNSUCCESSFUL  (0x07)
#define APP_DTC_RACP_RESP_PROC_NOT_COMPLETED  (0x08)
#define APP_DTC_RACP_RESP_OPERAND_NOT_SUP     (0x09)

#define APP_DTC_RACP_FILTER_TYPE_SEQ_NUM      (0x01)

/* -----------------------------------------------------------------------
 * Event_Log_Type enumerations (DTS Table 3.12)
 * --------------------------------------------------------------------- */
#define APP_DTC_LOG_TYPE_TIME_FAULT           (0x00)
#define APP_DTC_LOG_TYPE_TIME_UPDATE          (0x01)
#define APP_DTC_LOG_TYPE_USER_TIME_CHANGE     (0x02)
#define APP_DTC_LOG_TYPE_MAX_DRIFT_REACHED    (0x03)
#define APP_DTC_LOG_TYPE_DT_PARAMS_CHANGED    (0x04)

/* CP procedure timeout (DTP 4.11.1), milliseconds */
#ifndef APP_DTC_CFG_PROC_TIMEOUT_MS
#define APP_DTC_CFG_PROC_TIMEOUT_MS           (30000)
#endif

/* -----------------------------------------------------------------------
 * Public data structures
 * --------------------------------------------------------------------- */

/* Device time value read from the peer DT characteristic */
typedef struct app_dtc_time
{
    uint32_t base_time;      /* seconds since epoch (1900 or 2000) */
    int8_t   time_zone;      /* 15 minute units */
    uint8_t  dst_offset;
    uint16_t dt_status;      /* APP_DTC_STATUS_* bit field */
} app_dtc_time_t;

/* Peer DTS capabilities read from DT Feature / DT Parameters */
typedef struct app_dtc_peer_info
{
    uint16_t dt_features;
    uint16_t rtc_resolution;
    uint16_t max_drift_limit;    /* valid only with RTC Drift Tracking */
    uint16_t max_days_sync_loss; /* valid only with RTC Drift Tracking */
    uint16_t nlog_adj_limit;     /* valid only with Time Change Logging */
} app_dtc_peer_info_t;

/* Time change log record parsed from a Time_Change_Log_Data_Record
 * (minimal field set, DTS Table 3.10) */
typedef struct app_dtc_log_record
{
    uint16_t sequence_number;
    uint8_t  event_log_type;
    uint16_t dt_status;
    uint16_t rtc_time_fault_counter;
    int8_t   time_zone;
    uint8_t  dst_offset;
    uint8_t  time_source;
    uint8_t  time_accuracy;
    uint32_t base_time;
    uint32_t base_time_old;
} app_dtc_log_record_t;

typedef enum app_dtc_update_type
{
    APP_DTC_UPDATE_PROPOSE = 0,
    APP_DTC_UPDATE_FORCE,
} app_dtc_update_type_e;

/* Event callback set */
typedef struct app_dtc_cb
{
    /* Peer DTS discovered: feature/parameter info becomes available */
    void (*cb_discovered)(uint16_t connhdl, const app_dtc_peer_info_t *info);
    /* DT characteristic indication received (DTP 4.7.2: the application
     * should trigger a Propose Time Update when Time Fault or
     * Propose Time Update Request is set) */
    void (*cb_time_indicated)(uint16_t connhdl, const app_dtc_time_t *time);
    /* A DTCP procedure completed (DTP 4.9.6) */
    void (*cb_time_update_result)(uint16_t connhdl, app_dtc_update_type_e type,
                                  uint8_t resp_value, uint16_t rej_flags);
    /* A time change log record was received via RACP (DTP 4.10) */
    void (*cb_log_record)(uint16_t connhdl, const app_dtc_log_record_t *rec);
    /* An RACP procedure completed (Response Code indication received) */
    void (*cb_log_done)(uint16_t connhdl, uint8_t request_opcode,
                        uint8_t resp_code_value);
} app_dtc_cb_t;

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */

/**
 * @brief Register event callbacks (pass NULL to unregister)
 */
void app_ble_dtc_event_reg(const app_dtc_cb_t *cb);

/**
 * @brief Start DTS discovery on a connection (call after the link is
 *        established with this device in the Central role, DTP 4.2/4.3)
 * @return 0 on success, negative on error
 */
int app_ble_dtc_discover(uint16_t connhdl);

/**
 * @brief Read the peer Device Time characteristic value
 * @return 0 on success, negative on error
 */
int app_ble_dtc_read_time(uint16_t connhdl);

/**
 * @brief Read the peer DT Feature characteristic value
 * @return 0 on success, negative on error
 */
int app_ble_dtc_read_features(uint16_t connhdl);

/**
 * @brief Read the peer DT Parameters characteristic value
 * @return 0 on success, negative on error
 */
int app_ble_dtc_read_params(uint16_t connhdl);

/**
 * @brief Perform a Time Update procedure (DTP 4.9.4/4.9.5)
 *
 * @param[in] connhdl  target connection
 * @param[in] type     Propose or Force (Force requires authorization)
 * @param[in] flags    APP_DTC_UPDATE_FLAG_* combination
 * @param[in] base_time seconds since epoch (per flags Epoch Year bit)
 * @param[in] time_zone  15 minute units
 * @param[in] dst_offset DST offset value
 * @param[in] time_source APP_DTC_TIME_SOURCE_* value
 * @param[in] time_accuracy 1/8 second units, 0xFF = unknown
 * @return 0 on success (result reported via cb_time_update_result)
 */
int app_ble_dtc_time_update(uint16_t connhdl, app_dtc_update_type_e type,
                            uint16_t flags, uint32_t base_time,
                            int8_t time_zone, uint8_t dst_offset,
                            uint8_t time_source, uint8_t time_accuracy);

/**
 * @brief Retrieve all stored time change log records (DTP 4.10.4.2)
 * @return 0 on success, negative on error
 */
int app_ble_dtc_log_get_all(uint16_t connhdl);

/**
 * @brief Request the number of stored time change log records (DTP 4.10.4.4)
 * @return 0 on success, negative on error
 */
int app_ble_dtc_log_get_count(uint16_t connhdl);

/**
 * @brief Abort a running RACP procedure (DTP 4.10.4.5)
 * @return 0 on success, negative on error
 */
int app_ble_dtc_log_abort(uint16_t connhdl);

#endif /* BLE_DTC_ENABLED */

#ifdef __cplusplus
}
#endif
