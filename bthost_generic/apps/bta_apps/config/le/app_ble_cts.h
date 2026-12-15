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

#ifdef BLE_CTS_ENABLED

/*****************************************************************************
 * Current Time Service (Server role) - Bluetooth SIG CTS v1.1.0
 *
 * Service UUID   : 0x1805 (primary service, single instance)
 * Characteristics:
 *   Current Time               0x2A2B  Read / Notify / Write (O)  + CCCD
 *   Local Time Information     0x2A0F  Read / Write (O)           (optional)
 *   Reference Time Information 0x2A14  Read                       (optional)
 *****************************************************************************/

/* -----------------------------------------------------------------------
 * Compile-time configuration
 * --------------------------------------------------------------------- */

/* Local Time Information characteristic: write support controlled by the
 * server (characteristic write property is Optional, CTS Table 3.3) */
#ifndef APP_CTS_CFG_LOCAL_TIME_WRITABLE
#define APP_CTS_CFG_LOCAL_TIME_WRITABLE   (1)
#endif

/* Current Time characteristic: write support (Optional, CTS Table 3.3).
 * When enabled, a write adjusts the local time of the server. */
#ifndef APP_CTS_CFG_CUR_TIME_WRITABLE
#define APP_CTS_CFG_CUR_TIME_WRITABLE    (0)
#endif

/* Reference Time Information characteristic (Optional, CTS Table 3.2) */
#ifndef APP_CTS_CFG_REF_TIME_SUPPORTED
#define APP_CTS_CFG_REF_TIME_SUPPORTED   (1)
#endif

/* Notification throttle window for reference time updates (CTS 3.1.2):
 * no notification within 15 minutes from the last notification unless the
 * change exceeds 1 minute or the update was client-caused. */
#ifndef APP_CTS_CFG_NOTIFY_THROTTLE_MS
#define APP_CTS_CFG_NOTIFY_THROTTLE_MS   (15UL * 60UL * 1000UL)
#endif

/* ATT application error code defined by CTS (Table 1.6):
 * returned when one or more written fields are ignored */
#define APP_CTS_ATT_ERR_FIELD_IGNORED    (0x80)

/* -----------------------------------------------------------------------
 * Exact Time 256 field definitions (Assigned Numbers [2])
 * --------------------------------------------------------------------- */

/* Month */
#define APP_CTS_MONTH_UNKNOWN            (0x00)
#define APP_CTS_MONTH_JANUARY            (0x01)
#define APP_CTS_MONTH_DECEMBER           (0x0C)

/* Day of Week: 1..7 = Monday..Sunday, 0 = unknown ([2] definition) */
#define APP_CTS_DOW_UNKNOWN              (0x00)

/* Adjust Reason field bit positions (CTS 3.1.2) */
#define APP_CTS_ADJ_NONE                 (0x00)
#define APP_CTS_ADJ_MANUAL               (1 << 0)
#define APP_CTS_ADJ_EXTERNAL_REFERENCE   (1 << 1)
#define APP_CTS_ADJ_TIME_ZONE            (1 << 2)
#define APP_CTS_ADJ_DST_OFFSET           (1 << 3)

/* -----------------------------------------------------------------------
 * Public data structures
 * --------------------------------------------------------------------- */

/* Exact Time 256 (9 octets on air, little endian) */
typedef struct app_cts_exact_time
{
    uint16_t year;          /* 0 = unknown, else full year (e.g. 2026) */
    uint8_t  month;         /* 1..12, 0 = unknown */
    uint8_t  day;           /* 1..31, 0 = unknown */
    uint8_t  hours;         /* 0..23 */
    uint8_t  minutes;       /* 0..59 */
    uint8_t  seconds;       /* 0..59 */
    uint8_t  day_of_week;   /* 1..7 (Mon..Sun), 0 = unknown */
    uint8_t  fractions256;  /* 1/256 second units */
} app_cts_exact_time_t;

/* Local Time Information (2 octets) */
typedef struct app_cts_local_time
{
    int8_t   time_zone;     /* 15 minute units, -48..56, 0x80 unknown */
    uint8_t  dst_offset;    /* 0x00/0x04/0x08, 0xFF unknown */
} app_cts_local_time_t;

/* Reference Time Information (4 octets) */
typedef struct app_cts_ref_time
{
    uint8_t  time_source;   /* see APP_DTS_TIME_SOURCE_* / GATT spec */
    uint8_t  accuracy;      /* 1/8 second units, 255 unknown */
    uint8_t  days_since_update;   /* 255 = >254 days 23 h (CTS 3.3) */
    uint8_t  hours_since_update;
} app_cts_ref_time_t;

/* Event callback set */
typedef struct app_cts_cb
{
    /* Local date and time was written by a client. The server adjusts its
     * internal time here (CTS 3.1.3). */
    void (*cb_time_write)(uint16_t connhdl, const app_cts_exact_time_t *time);
    /* Local Time Information was written by a client (CTS 3.2.2) */
    void (*cb_local_time_write)(uint16_t connhdl,
                                const app_cts_local_time_t *local);
    /* A Current Time notification was delivered (confirmed by stack) */
    void (*cb_notify_done)(uint16_t connhdl, uint8_t error_code);
} app_cts_cb_t;

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */

/**
 * @brief Register event callbacks (pass NULL to unregister)
 */
void app_ble_cts_event_reg(const app_cts_cb_t *cb);

/**
 * @brief Set the reference time information reported by the server
 *        (time source, accuracy, freshness, CTS 3.3)
 * @return 0 on success, negative on error
 */
int app_ble_cts_set_ref_time(const app_cts_ref_time_t *ref);

/**
 * @brief Set the local time information reported by the server
 *        (time zone and DST offset, CTS 3.2)
 * @return 0 on success, negative on error
 */
int app_ble_cts_set_local_time(const app_cts_local_time_t *local);

/**
 * @brief Notify the Current Time characteristic to a client.
 *
 * The server shall notify this characteristic when its time is adjusted
 * (CTS 3.1.2). The application supplies the adjust reason reflecting the
 * cause of the change.
 *
 * @param[in] connhdl      target connection, BT_INVALID_HANDLE for all
 *                         connections with notifications enabled
 * @param[in] time         current local date and time of the server
 * @param[in] adjust_reason APP_CTS_ADJ_* bit field of the last adjustment
 * @return 0 on success, negative on error
 */
int app_ble_cts_notify_time(uint16_t connhdl,
                            const app_cts_exact_time_t *time,
                            uint8_t adjust_reason);

#endif /* BLE_CTS_ENABLED */

#ifdef __cplusplus
}
#endif
