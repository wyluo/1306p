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

#ifndef IPL_BEARER_L2CAP_H
#define IPL_BEARER_L2CAP_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  L2CAP Bearer State
 * ======================================================================== */

typedef enum
{
    IPL_L2CAP_IDLE,
    IPL_L2CAP_BLE_CONNECTING,   /* BLE connection in progress (via App callback) */
    IPL_L2CAP_BLE_CONNECTED,    /* BLE connected, L2CAP CoC not yet initiated */
    IPL_L2CAP_CONNECTING,       /* L2CAP CoC connection in progress */
    IPL_L2CAP_CONNECTED,        /* L2CAP channel established */
    IPL_L2CAP_DISCONNECTING,    /* Disconnection in progress */
} ipl_l2cap_conn_state_t;

/** L2CAP connection entry */
typedef struct
{
    ipl_l2cap_conn_state_t state;
    uint16_t               conn_handle;     /* BLE connection handle */
    uint32_t               l2cap_handle;    /* L2CAP channel handle (identifies the CoC channel) */
    uint8_t                peer_addr[6];    /* Peer BLE device address */
    uint16_t               peer_short_addr; /* Peer short address */
    uint16_t               nid;             /* Network identifier this connection belongs to */
    uint32_t               last_activity;   /* Last activity timestamp (ms) */
    bool                   used;            /* Entry in use */
} ipl_l2cap_conn_entry_t;

/* ======================================================================== *
 *  L2CAP Bearer API
 * ======================================================================== */

/**
 * @brief Initialize the L2CAP bearer with dynamic connection table
 * @param max_conn  Maximum number of concurrent L2CAP connections
 *                  (0 = use IPL_CFG_MAX_L2CAP_CONN)
 */
void ipl_bearer_l2cap_init(uint8_t max_conn);

/**
 * @brief Deinitialize the L2CAP bearer, free all resources
 */
void ipl_bearer_l2cap_deinit(void);

/**
 * @brief Start a connection to a peer as Central (req-cfm pattern)
 *        Calls ipl_hal_connect() to request BLE connection from app layer.
 *        App layer then drives BLE connection via its own SDK. After BLE
 *        connects, app layer performs a two-step handshake:
 *          1) ipl_notify_connection_status() — slot transitions to LE_CONNECTED
 *          2) ipl_request_l2cap_connect() — slot transitions to CONNECTING,
 *             IP Link stack calls bt_l2cap_le_coc_connect()
 *        On failure, app layer calls ipl_notify_connection_status(..., status!=IPL_OK)
 *        to release the pending slot.
 * @param peer_addr  Peer BLE device address (6 bytes)
 * @param short_addr Peer short address
 * @param nid        Network identifier this connection belongs to
 * @return IPL_OK on success
 */
int ipl_l2cap_connect(const uint8_t peer_addr[6], uint16_t short_addr, uint16_t nid);

/**
 * @brief Start advertising as Peripheral for incoming connections
 * @return IPL_OK on success
 */
int ipl_l2cap_advertise(void);

/**
 * @brief Disconnect an L2CAP channel
 * @param l2cap_handle  L2CAP channel handle
 * @return IPL_OK on success
 */
int ipl_l2cap_disconnect(uint32_t l2cap_handle);

/**
 * @brief Send data via L2CAP bearer
 * @param l2cap_handle  L2CAP channel handle
 * @param pdu_buf       PDU buffer
 * @param pdu_len       PDU length
 * @return IPL_OK on success
 */
int ipl_l2cap_send(uint32_t l2cap_handle, const uint8_t *pdu_buf, uint16_t pdu_len);

/**
 * @brief Find L2CAP connection by peer short address and NID
 * @param short_addr  Peer short address
 * @param nid         Network identifier
 * @return Pointer to connection entry, or NULL if not found
 */
ipl_l2cap_conn_entry_t *ipl_l2cap_find_by_short_addr(uint16_t short_addr, uint16_t nid);

/**
 * @brief Get the connection entry for a given L2CAP handle
 * @param l2cap_handle  L2CAP channel handle
 * @return Pointer to connection entry, or NULL if not found
 */
ipl_l2cap_conn_entry_t *ipl_l2cap_get_conn(uint32_t l2cap_handle);

/**
 * @brief Handle incoming L2CAP connection from Peripheral
 * @param conn_handle  BLE connection handle
 * @param l2cap_handle L2CAP channel handle (for bt_l2cap_send_packet)
 */
void ipl_l2cap_on_connected(uint16_t conn_handle, uint32_t l2cap_handle);

/**
 * @brief Handle L2CAP disconnection
 * @param l2cap_handle  L2CAP channel handle
 */
void ipl_l2cap_on_disconnected(uint32_t l2cap_handle);

/**
 * @brief Handle L2CAP CoC connection request from app layer.
 *        Called by ipl_request_l2cap_connect() in core. The app layer has
 *        successfully established a BLE connection and asks the IP Link stack
 *        to now initiate the L2CAP CoC connection.
 *
 *        This function is REPEATABLE: it may be called multiple times for
 *        retry. On the first call, it transitions the slot from
 *        LE_CONNECTED to CONNECTING, stores ble_conn_handle, and invokes
 *        bt_l2cap_le_coc_connect(). On subsequent calls (slot already in
 *        CONNECTING state), it re-invokes bt_l2cap_le_coc_connect() for
 *        another attempt. On sync failure from bt_l2cap_le_coc_connect(),
 *        the slot is preserved so the app layer can retry or call
 *        ipl_l2cap_on_connect_status(..., status != IPL_OK) to give up.
 *
 *        On async success, the l2cap_port_callback receives
 *        BT_L2CAP_EVENT_CONNECTED and calls ipl_post_l2cap_connected(),
 *        which transitions the slot to CONNECTED and emits
 *        IPL_EVT_CONN_ESTABLISHED.
 *
 * @param ble_conn_handle  BLE connection handle
 * @param peer_addr        Peer BLE device address (6 bytes)
 * @param short_addr       Peer IP-Link short address (0 if unknown)
 * @param nid              Peer IP-Link network identifier (0 if unknown)
 * @return IPL_OK if L2CAP CoC request accepted (async). Returns error if no
 *         matching pending slot, or if bt_l2cap_le_coc_connect failed sync.
 *
 * @note Slot matching priority:
 *         1) If short_addr != 0 and nid != 0: match by (nid, short_addr).
 *            Preferred because the BLE controller may report an RPA instead
 *            of the real bdaddr; the IP-Link identity is stable.
 *         2) Otherwise: match by bdaddr (peer_addr).
 *         Matches slots in BLE_CONNECTING (first L2CAP request) or
 *         CONNECTING (retry) state. Returns IPL_OK without side effects
 *         if the slot is already CONNECTED (idempotent).
 */
int ipl_l2cap_on_request_l2cap_connect(uint16_t ble_conn_handle,
                                       const uint8_t peer_addr[6],
                                       uint16_t short_addr, uint16_t nid);
/**
 * @brief Handle BLE connection status notification from app layer.
 *        Called by ipl_notify_connection_status() in core. The app layer
 *        reports the result of a BLE connection attempt (either outgoing
 *        via ipl_hal_connect, or incoming).
 *
 *        On success (status == IPL_OK):
 *          1) If there is an IPL-initiated pending slot in BLE_CONNECTING
 *             state that matches by (nid, short_addr) or bdaddr, transition
 *             it to LE_CONNECTED and store ble_conn_handle.
 *          2) If no pending BLE_CONNECTING slot matches (incoming BLE
 *             connection from peer), allocate an empty slot, fill in
 *             peer_addr/short_addr/nid/conn_handle, and set state to
 *             LE_CONNECTED. This creates a slot ready for the app layer
 *             to subsequently call ipl_request_l2cap_connect() or for
 *             the Central to initiate L2CAP (matched in ipl_l2cap_on_connected).
 *
 *        On failure (status != IPL_OK):
 *           - Match ANY active slot for this peer (BLE_CONNECTING, LE_CONNECTED,
 *             CONNECTING, CONNECTED, or DISCONNECTING) and release it. This covers
 *             all BLE-loss scenarios: BLE connect attempt failed, BLE dropped
 *             before L2CAP was initiated, BLE dropped during L2CAP setup, BLE
 *             dropped after L2CAP was established. If no slot matches, log a
 *             warning and return (nothing to clean up).
 *
 * @param ble_conn_handle  BLE connection handle (0 if failed)
 * @param peer_addr        Peer BLE device address (6 bytes)
 * @param short_addr       Peer IP-Link short address (0 if unknown)
 * @param nid              Peer IP-Link network identifier (0 if unknown)
 * @param status           IPL_OK for success, error code for failure
 *
 * @note Slot matching priority for outgoing (BLE_CONNECTING state):
 *         1) If short_addr != 0 and nid != 0: match by (nid, short_addr)
 *         2) Otherwise: match by bdaddr (peer_addr)
 *       Idempotent: if a matching slot is already in LE_CONNECTED,
 *       CONNECTING, or CONNECTED state, the status is logged but no
 *       state transition occurs (already past BLE_CONNECTING).
 */
void ipl_l2cap_on_connect_status(uint16_t ble_conn_handle,
                                 const uint8_t peer_addr[6],
                                 uint16_t short_addr, uint16_t nid,
                                 int status);

/**
 * @brief Handle incoming L2CAP data
 * @param l2cap_handle  L2CAP channel handle
 * @param data          Data buffer
 * @param len           Data length
 */
void ipl_l2cap_on_data_received(uint32_t l2cap_handle,
                                const uint8_t *data, uint16_t len);

/**
 * @brief Process idle timeout for L2CAP connections
 * @param current_ms  Current system time (ms)
 */
void ipl_l2cap_process_idle(uint32_t current_ms);

#ifdef __cplusplus
}
#endif

#endif /* IPL_BEARER_L2CAP_H */
