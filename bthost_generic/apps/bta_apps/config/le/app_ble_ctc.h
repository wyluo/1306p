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

#ifdef BLE_CTC_ENABLED

/*****************************************************************************
 * Current Time Client (Client role of the Current Time Service)
 *
 * The client discovers the peer Current Time Service (0x1805), enables
 * the Current Time notification CCCD, reads the optional Local Time
 * Information / Reference Time Information characteristics and reports
 * received time data to the application.
 *****************************************************************************/

/* -----------------------------------------------------------------------
 * Peer CTS UUIDs (16-bit)
 * --------------------------------------------------------------------- */
#define APP_CTC_GATT_UUID_CCCD          (0x2902)

#define APP_CTC_SVC_UUID                (0x1805)
#define APP_CTC_CHAR_CUR_TIME_UUID      (0x2A2B)
#define APP_CTC_CHAR_LOCAL_TIME_UUID    (0x2A0F)
#define APP_CTC_CHAR_REF_TIME_UUID      (0x2A14)

/* -----------------------------------------------------------------------
 * Adjust Reason field bit definitions (CTS 3.1.2)
 * --------------------------------------------------------------------- */
#define APP_CTC_ADJ_NONE                (0x00)
#define APP_CTC_ADJ_MANUAL              (1 << 0)
#define APP_CTC_ADJ_EXTERNAL_REFERENCE  (1 << 1)
#define APP_CTC_ADJ_TIME_ZONE           (1 << 2)
#define APP_CTC_ADJ_DST_OFFSET          (1 << 3)

/* -----------------------------------------------------------------------
 * Public data structures
 * --------------------------------------------------------------------- */

/* Exact Time 256 + Adjust Reason (Current Time characteristic value,
 * 10 octets on air for notifications, 9 octets for reads) */
typedef struct app_ctc_exact_time
{
    uint16_t year;          /* 0 = unknown */
    uint8_t  month;         /* 1..12, 0 = unknown */
    uint8_t  day;           /* 1..31, 0 = unknown */
    uint8_t  hours;         /* 0..23 */
    uint8_t  minutes;       /* 0..59 */
    uint8_t  seconds;       /* 0..59 */
    uint8_t  day_of_week;   /* 1..7 (Mon..Sun), 0 = unknown */
    uint8_t  fractions256;  /* 1/256 second units */
    uint8_t  adjust_reason; /* APP_CTC_ADJ_* (present in notifications) */
} app_ctc_exact_time_t;

/* Local Time Information characteristic value */
typedef struct app_ctc_local_time
{
    int8_t   time_zone;     /* 15 minute units, 0x80 unknown */
    uint8_t  dst_offset;    /* 0x00/0x04/0x08, 0xFF unknown */
} app_ctc_local_time_t;

/* Reference Time Information characteristic value */
typedef struct app_ctc_ref_time
{
    uint8_t  time_source;   /* 0 unknown, 1 NTP, 2 GPS, 3 radio, 4 manual, 5 UTC */
    uint8_t  accuracy;      /* 1/8 second units, 255 unknown */
    uint8_t  days_since_update;   /* 255 = >254 days 23 h */
    uint8_t  hours_since_update;
} app_ctc_ref_time_t;

/* Event callback set */
typedef struct app_ctc_cb
{
    /* Peer Current Time Service discovered and CCCD written: the peer
     * time will now arrive as notifications */
    void (*cb_discovered)(uint16_t connhdl);
    /* Current Time read response or notification received */
    void (*cb_time)(uint16_t connhdl, const app_ctc_exact_time_t *time,
                    bool is_notification);
    /* Local Time Information read response received */
    void (*cb_local_time)(uint16_t connhdl, const app_ctc_local_time_t *local);
    /* Reference Time Information read response received */
    void (*cb_ref_time)(uint16_t connhdl, const app_ctc_ref_time_t *ref);
} app_ctc_cb_t;

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */

/**
 * @brief Register event callbacks (pass NULL to unregister)
 */
void app_ble_ctc_event_reg(const app_ctc_cb_t *cb);

/**
 * @brief Start Current Time Service discovery on a connection
 *        (call after the link is established, central role)
 * @return 0 on success, negative on error
 */
int app_ble_ctc_discover(uint16_t connhdl);

/**
 * @brief Read the peer Current Time characteristic
 * @return 0 on success, negative on error
 */
int app_ble_ctc_read_time(uint16_t connhdl);

/**
 * @brief Read the peer Local Time Information characteristic
 * @return 0 on success, negative on error
 */
int app_ble_ctc_read_local_time(uint16_t connhdl);

/**
 * @brief Read the peer Reference Time Information characteristic
 * @return 0 on success, negative on error
 */
int app_ble_ctc_read_ref_time(uint16_t connhdl);

#endif /* BLE_CTC_ENABLED */

#ifdef __cplusplus
}
#endif
