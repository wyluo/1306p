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

#ifdef BLE_DTS_ENABLED

/*****************************************************************************
 * Device Time Service (Server role) - Bluetooth SIG DTS v1.0
 *
 * Service UUID   : 0x1847 (primary service, single instance)
 * Characteristics:
 *   Device Time Feature      0x2B8E  Read / Indicate
 *   Device Time Parameters   0x2B8F  Read / Indicate
 *   Device Time              0x2B90  Read / Indicate
 *   Device Time Control Point 0x2B91 Write / Indicate
 *   Time Change Log Data     0x2B92  Notify          (optional feature)
 *   Record Access Control Pt 0x2B93  Write / Indicate(optional feature)
 *****************************************************************************/

/* -----------------------------------------------------------------------
 * Compile-time feature configuration (DT_Features bit positions, Table 3.3)
 * --------------------------------------------------------------------- */
#define APP_DTS_FEATURE_E2E_CRC_BIT              (1 << 0)
#define APP_DTS_FEATURE_TIME_CHANGE_LOGGING_BIT  (1 << 1)
#define APP_DTS_FEATURE_SECOND_FRACTIONS_BIT     (1 << 2)
#define APP_DTS_FEATURE_TIME_DATE_DISPLAYED_BIT  (1 << 3)
#define APP_DTS_FEATURE_DISPLAYED_FORMATS_BIT    (1 << 4)
#define APP_DTS_FEATURE_DISPLAYED_FORMATS_CHG_BIT (1 << 5)
#define APP_DTS_FEATURE_SEPARATE_USER_TIMELINE_BIT (1 << 6)
#define APP_DTS_FEATURE_AUTHORIZATION_REQUIRED_BIT (1 << 7)
#define APP_DTS_FEATURE_RTC_DRIFT_TRACKING_BIT   (1 << 8)
#define APP_DTS_FEATURE_EPOCH_1900_BIT           (1 << 9)
#define APP_DTS_FEATURE_EPOCH_2000_BIT           (1 << 10)
#define APP_DTS_FEATURE_PROP_NLOG_LIMIT_BIT      (1 << 11)
#define APP_DTS_FEATURE_RETRIEVE_ACTIVE_ADJ_BIT  (1 << 12)

/* Default server feature set: Time Change Logging + both epoch years.
 * At least one epoch year feature is mandatory (DTS 3.1.1.2.10).
 * Non-Logged/consolidated adjustments are not implemented, therefore
 * Non_Logged_Time_Adjustment_Limit defaults to 0 (log everything),
 * which is compliant with DTS 3.1.1.2.12 / 3.2.1.5. */
#ifndef APP_DTS_CFG_FEATURES
#define APP_DTS_CFG_FEATURES \
    (APP_DTS_FEATURE_TIME_CHANGE_LOGGING_BIT | \
     APP_DTS_FEATURE_EPOCH_1900_BIT | \
     APP_DTS_FEATURE_EPOCH_2000_BIT)
#endif

/* Default RTC resolution in 1/65536 second units (0xFFFF ~= 1 second) */
#ifndef APP_DTS_CFG_RTC_RESOLUTION
#define APP_DTS_CFG_RTC_RESOLUTION       (0xFFFF)
#endif

/* Maximum number of stored time change log records (DTS 3.6 recommends >= 30) */
#ifndef APP_DTS_CFG_LOG_RECORDS_MAX
#define APP_DTS_CFG_LOG_RECORDS_MAX      (30)
#endif

/* Control Point procedure timeout (DTS 3.5.2), milliseconds */
#ifndef APP_DTS_CFG_PROC_TIMEOUT_MS
#define APP_DTS_CFG_PROC_TIMEOUT_MS      (30000)
#endif

/* -----------------------------------------------------------------------
 * DT_Status field bit definitions (DTS Table 3.7)
 * --------------------------------------------------------------------- */
#define APP_DTS_STATUS_TIME_FAULT             (1 << 0)
#define APP_DTS_STATUS_UTC_ALIGNED            (1 << 1)
#define APP_DTS_STATUS_QUALIFIED_LOCAL_SYNC   (1 << 2)
#define APP_DTS_STATUS_PROP_UPDATE_REQ        (1 << 3)
#define APP_DTS_STATUS_EPOCH_2000             (1 << 4)
#define APP_DTS_STATUS_NON_LOGGED_ACTIVE      (1 << 5)
#define APP_DTS_STATUS_LOG_CONSOLIDATION      (1 << 6)

/* -----------------------------------------------------------------------
 * Time_Update_Flags field bit definitions (DTS Table 3.17)
 * --------------------------------------------------------------------- */
#define APP_DTS_UPDATE_FLAG_UTC_ALIGNED       (1 << 0)
#define APP_DTS_UPDATE_FLAG_QUALIFIED_LOCAL   (1 << 1)
#define APP_DTS_UPDATE_FLAG_ADJ_MANUAL        (1 << 2)
#define APP_DTS_UPDATE_FLAG_ADJ_EXTERNAL      (1 << 3)
#define APP_DTS_UPDATE_FLAG_ADJ_TIME_ZONE     (1 << 4)
#define APP_DTS_UPDATE_FLAG_ADJ_DST           (1 << 5)
#define APP_DTS_UPDATE_FLAG_EPOCH_2000        (1 << 6)
#define APP_DTS_UPDATE_FLAG_FRACTIONS_INVALID (1 << 7)

/* -----------------------------------------------------------------------
 * Event_Log_Type enumerations (DTS Table 3.12)
 * --------------------------------------------------------------------- */
#define APP_DTS_LOG_TYPE_TIME_FAULT           (0x00)
#define APP_DTS_LOG_TYPE_TIME_UPDATE          (0x01)
#define APP_DTS_LOG_TYPE_USER_TIME_CHANGE     (0x02)
#define APP_DTS_LOG_TYPE_MAX_DRIFT_REACHED    (0x03)
#define APP_DTS_LOG_TYPE_DT_PARAMS_CHANGED    (0x04)

/* -----------------------------------------------------------------------
 * Time_Source enumerations (GATT Specification Supplement [3])
 * --------------------------------------------------------------------- */
#define APP_DTS_TIME_SOURCE_UNKNOWN           (0x00)
#define APP_DTS_TIME_SOURCE_NTP               (0x01)
#define APP_DTS_TIME_SOURCE_GPS               (0x02)
#define APP_DTS_TIME_SOURCE_RADIO             (0x03)
#define APP_DTS_TIME_SOURCE_MANUAL            (0x04)
#define APP_DTS_TIME_SOURCE_UTC               (0x05)

/* Time_Accuracy field (Time Accuracy characteristic, GATT Spec
 * Supplement [3]): value in 1/8 second units. 0xFF = unknown
 * (DTS 3.4.1.14: logged as Unknown for Manual/Unknown sources). */
#define APP_DTS_TIME_ACCURACY_UNKNOWN         (0xFF)

/* Time_Zone: sint8 in 15 minute units, valid range -48..+56 */
#define APP_DTS_TIME_ZONE_UNKNOWN             ((int8_t)0x80)
#define APP_DTS_TIME_ZONE_MIN                 ((int8_t)(-48))
#define APP_DTS_TIME_ZONE_MAX                 ((int8_t)56)

/* DST_Offset: uint8, 0x00 standard / 0x04 +1h / 0x08 +2h / 0xFF unknown */
#define APP_DTS_DST_OFFSET_UNKNOWN            (0xFF)

/* -----------------------------------------------------------------------
 * DTCP opcodes / response values / rejection flags (DTS Tables 3.15/3.21/3.22)
 * --------------------------------------------------------------------- */
#define APP_DTS_DTCP_REQ_PROPOSE_UPDATE       (0x02)
#define APP_DTS_DTCP_REQ_FORCE_UPDATE         (0x03)
#define APP_DTS_DTCP_REQ_PROP_NLOG_LIMIT      (0x04)
#define APP_DTS_DTCP_REQ_RETRIEVE_ACTIVE_ADJ  (0x05)
#define APP_DTS_DTCP_RSP_REPORT_ACTIVE_ADJ    (0x07)
#define APP_DTS_DTCP_RSP_RESPONSE             (0x09)

#define APP_DTS_DTCP_RESP_RESERVED            (0x00)
#define APP_DTS_DTCP_RESP_SUCCESS             (0x01)
#define APP_DTS_DTCP_RESP_OPCODE_NOT_SUP      (0x02)
#define APP_DTS_DTCP_RESP_INVALID_OPERAND     (0x03)
#define APP_DTS_DTCP_RESP_OPERATION_FAILED    (0x04)
#define APP_DTS_DTCP_RESP_PROCEDURE_REJECTED  (0x05)
#define APP_DTS_DTCP_RESP_DEVICE_BUSY         (0x07)

/* Rejection_Flags (Table 3.22) */
#define APP_DTS_REJ_BASE_TIME_UNREALISTIC     (1 << 0)
#define APP_DTS_REJ_NOT_AUTHORIZED            (1 << 1)
#define APP_DTS_REJ_FIELD_OUT_OF_RANGE        (1 << 2)
#define APP_DTS_REJ_SRC_NOT_UTC_ALIGNED       (1 << 3)
#define APP_DTS_REJ_ACCURACY_OUT_OF_RANGE     (1 << 4)
#define APP_DTS_REJ_SRC_LOWER_QUALITY         (1 << 5)
#define APP_DTS_REJ_EPOCH_MISMATCH            (1 << 6)
#define APP_DTS_REJ_LACK_OF_PRECISION         (1 << 8)
#define APP_DTS_REJ_BASE_REJ_LOCAL_ACCEPTED   (1 << 9)
#define APP_DTS_REJ_LOCAL_REJ_BASE_ACCEPTED   (1 << 10)

/* -----------------------------------------------------------------------
 * ATT application error code defined by DTS (Table 1.2)
 * --------------------------------------------------------------------- */
#define APP_DTS_ATT_ERR_INVALID_CRC           (0x80)

/* -----------------------------------------------------------------------
 * Public data structures
 * --------------------------------------------------------------------- */

/* Device time value reported / set through the Device Time characteristic */
typedef struct app_dts_time
{
    uint32_t base_time;      /* seconds since epoch (1900 or 2000) */
    int8_t   time_zone;      /* 15 minute units, -48..56 */
    uint8_t  dst_offset;     /* see APP_DTS_DST_OFFSET_* */
    uint8_t  time_source;    /* see APP_DTS_TIME_SOURCE_* */
    uint8_t  time_accuracy;  /* 1/8 second units, 0xFF unknown */
    bool     utc_aligned;    /* DT_Status UTC Aligned flag */
    bool     qualified_local;/* DT_Status Qualified Local Time flag */
    bool     epoch_2000;     /* DT_Status Epoch Year 2000 flag */
} app_dts_time_t;

/* Time Update operand as received from a Client (DTS Table 3.16) */
typedef struct app_dts_time_update
{
    uint16_t flags;          /* APP_DTS_UPDATE_FLAG_* */
    uint32_t base_time;
    int8_t   time_zone;
    uint8_t  dst_offset;
    uint8_t  time_source;
    uint8_t  time_accuracy;
} app_dts_time_update_t;

/* Event callback set */
typedef struct app_dts_cb
{
    /* A Client Time Update has been processed.
     * resp_value: APP_DTS_DTCP_RESP_*, rej_flags valid when rejected. */
    void (*cb_time_update)(uint16_t connhdl, bool force, uint8_t resp_value,
                           uint16_t rej_flags);
    /* The Server entered a time faulted state (application may become
     * connectable to let a Client repair the fault, DTS 3.3.1) */
    void (*cb_time_fault)(void);
} app_dts_cb_t;

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */

/**
 * @brief Register event callbacks (pass NULL to unregister)
 */
void app_ble_dts_event_reg(const app_dts_cb_t *cb);

/**
 * @brief Set the device time (e.g. after RTC re-initialization or an
 *        internal sync source like GPS/NTP).
 *
 * Applies the values to the Device Time characteristic, creates a
 * Time_Update log entry and indicates the DT characteristic to all
 * bonded clients that enabled indications.
 *
 * @return 0 on success, negative on error
 */
int app_ble_dts_set_time(const app_dts_time_t *time);

/**
 * @brief Read the current device time
 */
int app_ble_dts_get_time(app_dts_time_t *time);

/**
 * @brief Declare a time fault: the RTC is no longer on a continuous
 *        timeline (e.g. power loss with RTC reset).
 *
 * Sets the Time Fault + Propose Time Update Request status bits, clears
 * the UTC Aligned / Qualified Local Time bits, creates a Time_Fault log
 * entry and indicates the DT characteristic to all clients.
 *
 * @return 0 on success, negative on error
 */
int app_ble_dts_time_fault(void);

/**
 * @brief Indicate the Device Time characteristic value.
 *
 * @param[in] connhdl target connection, BT_INVALID_HANDLE for all
 *                    connections with indications enabled
 * @return 0 on success, negative on error
 */
int app_ble_dts_indicate_time(uint16_t connhdl);

#endif /* BLE_DTS_ENABLED */

#ifdef __cplusplus
}
#endif
