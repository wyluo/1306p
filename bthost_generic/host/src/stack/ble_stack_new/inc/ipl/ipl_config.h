/***************************************************************************
 *
 * Copyright (c) 2015-2026 BES Technic
 *
 * Authored by BES CD team (Blueelf Prj).
 *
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

#ifndef IPL_CONFIG_H
#define IPL_CONFIG_H

#include "ipl_types.h"
#include "hal_trace.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Compile-time configuration
 *  Override these via compiler flags or a custom ipl_config_overrides.h
 * ======================================================================== */

/**
 * Maximum number of key records in the key table.
 */
#ifndef IPL_CFG_MAX_KEYS
#define IPL_CFG_MAX_KEYS                8
#endif

/**
 * Maximum number of entries in the neighbor table.
 */
#ifndef IPL_CFG_NEIGHBOR_TABLE_SIZE
#define IPL_CFG_NEIGHBOR_TABLE_SIZE     32
#endif

/**
 * Maximum number of concurrent retransmission tracking entries.
 */
#ifndef IPL_CFG_MAX_RETRANSMIT
#define IPL_CFG_MAX_RETRANSMIT          4
#endif

/**
 * Maximum number of IRT entries registered with the controller.
 */
#ifndef IPL_CFG_MAX_IRT
#define IPL_CFG_MAX_IRT                 8
#endif

/**
 * Maximum number of concurrent L2CAP connections.
 */
#ifndef IPL_CFG_MAX_L2CAP_CONN
#define IPL_CFG_MAX_L2CAP_CONN          8
#endif

/**
 * Maximum number of events in the workqueue pool.
 */
#ifndef IPL_CFG_WQ_MAX_EVENTS
#define IPL_CFG_WQ_MAX_EVENTS           16
#endif

/**
 * Maximum PDU buffer size (including headers + payload + MIC).
 * IPL_MAX_PDU = 249 bytes per spec Table 4.2.
 */
#ifndef IPL_CFG_MAX_PDU
#define IPL_CFG_MAX_PDU                 249
#endif

/**
 * Maximum payload size within a PDU (PDU size minus fixed headers).
 * Worst-case header overhead: FCTL(2) + NID(2) + KEYID8(1) + FID(1) + SEQ(4) + SRC(8) + DST(8) + MIC(8) = 34
 * So payload max ≈ 249 - 34 = 215; but we can leave room.
 */
#ifndef IPL_CFG_MAX_PAYLOAD
#define IPL_CFG_MAX_PAYLOAD             215
#endif

/**
 * Enable/disable debug logging.
 */
#ifndef IPL_CFG_DEBUG
#define IPL_CFG_DEBUG                   0
#endif

/* ======================================================================== *
 *  Protocol Parameters (spec Table 4.1)
 * ======================================================================== */

/**
 * IPL_RETRY_COUNT: Number of retransmissions before a sender drops
 * an acknowledged, outbound PDU. Default: 3
 */
#ifndef IPL_RETRY_COUNT
#define IPL_RETRY_COUNT                 3
#endif

/**
 * IPL_ACK_TIMEOUT: Baseline time for ACK timeout calculation (ms).
 * Default: 1000 ms
 */
#ifndef IPL_ACK_TIMEOUT
#define IPL_ACK_TIMEOUT                 1000
#endif

/**
 * IPL_BACKOFF_BASE: Base multiple for exponential backoff of ACK timeout.
 * Default: 1.6
 */
#ifndef IPL_BACKOFF_BASE
#define IPL_BACKOFF_BASE                1.6f
#endif

/**
 * IPL_BACKOFF_JITTER: Variation parameter for ACK timeout.
 * Default: 0.25
 */
#ifndef IPL_BACKOFF_JITTER
#define IPL_BACKOFF_JITTER              0.25f
#endif

/**
 * IPL_ADV_INTERVAL: Advertisement interval for initiating L2CAP transport (ms).
 * Default: 20 ms
 */
#ifndef IPL_ADV_INTERVAL
#define IPL_ADV_INTERVAL                20
#endif

/**
 * IPL_CONN_INTERVAL: Connection interval for L2CAP transport (ms).
 * Default: 30 ms
 */
#ifndef IPL_CONN_INTERVAL
#define IPL_CONN_INTERVAL               30
#endif

/**
 * IPL_SCAN_INTERVAL: Scan interval for establishing L2CAP transport (ms).
 * Default: 45 ms
 */
#ifndef IPL_SCAN_INTERVAL
#define IPL_SCAN_INTERVAL               45
#endif

/**
 * IPL_SCAN_WINDOW: Scan window for establishing L2CAP transport (ms).
 * Default: 30 ms
 */
#ifndef IPL_SCAN_WINDOW
#define IPL_SCAN_WINDOW                 30
#endif

/**
 * IPL_C_CONN_TIMEOUT: Maximum time the Central waits for a connection (ms).
 * Default: IPL_ACK_TIMEOUT
 */
#ifndef IPL_C_CONN_TIMEOUT
#define IPL_C_CONN_TIMEOUT              IPL_ACK_TIMEOUT
#endif

/**
 * IPL_P_CONN_TIMEOUT: Maximum time the Peripheral waits for a connection (ms).
 * Default: IPL_ACK_TIMEOUT
 */
#ifndef IPL_P_CONN_TIMEOUT
#define IPL_P_CONN_TIMEOUT              IPL_ACK_TIMEOUT
#endif

/**
 * L2CAP idle timeout: Close connection after this period of inactivity (ms).
 * Spec recommends 3 seconds.
 */
#ifndef IPL_L2CAP_IDLE_TIMEOUT
#define IPL_L2CAP_IDLE_TIMEOUT          3000
#endif

/**
 * L2CAP CoC parameters for bt_l2cap_set_rx_expected().
 * These are used during L2CAP channel negotiation.
 */
#ifndef IPL_L2CAP_MTU
#define IPL_L2CAP_MTU                   249     /* Maximum L2CAP CoC MTU */
#endif
#ifndef IPL_L2CAP_MPS
#define IPL_L2CAP_MPS                   249     /* Maximum L2CAP CoC PDU size */
#endif
#ifndef IPL_L2CAP_INIT_CREDITS
#define IPL_L2CAP_INIT_CREDITS          8       /* Initial L2CAP credits */
#endif
#ifndef IPL_L2CAP_CREDIT_STEP
#define IPL_L2CAP_CREDIT_STEP           4       /* Credits to give when threshold reached */
#endif

/**
 * BLE connection timeout (default 5s).
 * If the app layer does not confirm BLE connection within this time,
 * the L2CAP bearer will abort the connection attempt.
 */
#ifndef IPL_BLE_CONNECT_TIMEOUT
#define IPL_BLE_CONNECT_TIMEOUT         5000
#endif

/**
 * Duplicate suppression timeout (per spec Section 3.1.3.2).
 * Calculated as: IPL_ACK_TIMEOUT × (1 + (1 + IPL_BACKOFF_JITTER) × IPL_RETRY_COUNT^2)
 */
#ifndef IPL_DUP_TIMEOUT
#define IPL_DUP_TIMEOUT \
    (uint32_t)(IPL_ACK_TIMEOUT * (1 + (1 + IPL_BACKOFF_JITTER) * IPL_RETRY_COUNT * IPL_RETRY_COUNT))
#endif

/* ======================================================================== *
 *  Protocol Constants (spec Table 4.2)
 * ======================================================================== */

/**
 * IPL_MAX_PDU: Maximum size of an IP Link PDU.
 * 249 bytes per spec.
 */
#define IPL_MAX_PDU                     249

/**
 * IPL_MAX_PAYLOAD: Maximum payload size.
 * Derived from IPL_MAX_PDU minus max header overhead.
 */
#define IPL_MAX_PAYLOAD                 IPL_CFG_MAX_PAYLOAD

/* ======================================================================== *
 *  Config Resolution Helpers
 *  Resolve a runtime config field with its compile-time default.
 *  Usage: IPL_CFG_RESOLVE(config, max_keys, IPL_CFG_MAX_KEYS)
 *  Returns config->max_keys if > 0, otherwise IPL_CFG_MAX_KEYS.
 * ======================================================================== */

#define IPL_CFG_RESOLVE(cfg, field, default_val) \
    (((cfg) && (cfg)->field > 0) ? (cfg)->field : (default_val))

#define IPL_CFG_RESOLVE_FLOAT(cfg, field, default_val) \
    (((cfg) && (cfg)->field > 0.0f) ? (cfg)->field : (default_val))

/* ======================================================================== *
 *  Resolved Runtime Configuration
 *  Populated by ipl_init() from ipl_config_t + compile-time defaults.
 *  All sub-modules reference this global instead of macros directly.
 * ======================================================================== */

typedef struct
{
    /* Table sizes */
    uint16_t max_keys;
    uint16_t neighbor_table_size;
    uint8_t  max_retransmit;
    uint8_t  max_irt;
    uint8_t  max_l2cap_conn;
    uint8_t  wq_max_events;
    uint16_t max_pdu;
    uint16_t max_payload;

    /* Protocol parameters */
    uint8_t  retry_count;
    uint32_t ack_timeout_ms;
    float    backoff_base;
    float    backoff_jitter;

    /* L2CAP CoC parameters */
    uint16_t l2cap_mtu;
    uint16_t l2cap_mps;
    uint16_t l2cap_init_credits;
    uint16_t l2cap_credit_step;
    uint32_t l2cap_idle_timeout_ms;

    /* Derived values */
    uint32_t dup_timeout_ms;
} ipl_config_resolved_t;

/** Global resolved config - populated by ipl_init() */
extern ipl_config_resolved_t g_ipl_config;

/* ======================================================================== *
 *  Debug logging macro
 * ======================================================================== */

#if IPL_CFG_DEBUG
#define IPL_LOG_DBG(fmt, ...)  TRACE(0, "[IPL-DBG] " fmt "\n", ##__VA_ARGS__)
#else
#define IPL_LOG_DBG(fmt, ...)  ((void)0)
#endif

#define IPL_LOG_INFO(fmt, ...) TRACE(0, "[IPL-INF] " fmt "\n", ##__VA_ARGS__)
#define IPL_LOG_WARN(fmt, ...) TRACE(0, "[IPL-WRN] " fmt "\n", ##__VA_ARGS__)
#define IPL_LOG_ERR(fmt, ...)  TRACE(0, "[IPL-ERR] " fmt "\n", ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* IPL_CONFIG_H */
