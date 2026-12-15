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

#ifndef IPL_RETRANSMIT_H
#define IPL_RETRANSMIT_H

#include "ipl_types.h"
#include "ipl_config.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Retransmission state */
typedef enum
{
    IPL_RTX_IDLE,               /* Entry is free */
    IPL_RTX_WAITING_ACK,        /* Waiting for ACK */
    IPL_RTX_RETRYING,           /* Retransmitting */
    IPL_RTX_COMPLETE,           /* ACK received */
    IPL_RTX_FAILED,             /* Max retries reached */
} ipl_rtx_state_t;

/** Retransmission entry */
typedef struct
{
    ipl_rtx_state_t  state;
    uint8_t          fid;              /* Frame identifier */
    uint16_t         nid;              /* Network identifier */
    uint64_t         dst;              /* Destination address */
    uint32_t         seq;              /* Sequence number */
    uint8_t          retry_count;      /* Current retry count */
    uint32_t         timeout_ms;       /* Current timeout */
    uint32_t         last_tx_ms;       /* Timestamp of last (re)transmission */

    /* Cached encoded PDU for retransmission */
    uint8_t          pdu_buf[IPL_CFG_MAX_PDU];
    uint16_t         pdu_len;

    /* Opaque upper-layer token, reported back in TX_COMPLETE / TX_FAILED /
     * ACK_TIMEOUT events so the caller can correlate them with the
     * original ipl_send() request. */
    uint32_t         user_token;
} ipl_rtx_entry_t;

/* ======================================================================== *
 *  Retransmission Manager API
 * ======================================================================== */

/**
 * @brief Initialize the retransmission manager with dynamic table
 * @param max_entries  Maximum number of concurrent retransmission entries
 *                     (0 = use IPL_CFG_MAX_RETRANSMIT)
 * @param event_cb    Upper layer event callback for ACK_TIMEOUT/TX_FAILED/
 *                     TX_COMPLETE events. May be NULL if upper layer does not
 *                     wish to receive retransmission-related events.
 *                     The callback receives per-request
 *                     context is carried via user_token in tx_event.
 */
void ipl_rtx_init(uint8_t max_entries, ipl_event_cb event_cb);

/**
 * @brief Deinitialize the retransmission manager, free all resources
 */
void ipl_rtx_deinit(void);

/**
 * @brief Start tracking a new transmission
 * @param fid        Frame identifier
 * @param nid        Network identifier
 * @param dst        Destination address
 * @param seq        Sequence number
 * @param pdu_buf    Encoded PDU buffer (copied internally)
 * @param pdu_len    PDU length
 * @param user_token 32-bit opaque token from the original ipl_send() call;
 *                   reported back in TX_COMPLETE / TX_FAILED / ACK_TIMEOUT
 *                   events so the upper layer can correlate them.
 * @return IPL_OK on success, IPL_ERR_NOMEM if table full
 */
int ipl_rtx_start(uint8_t fid, uint16_t nid, uint64_t dst, uint32_t seq,
                  const uint8_t *pdu_buf, uint16_t pdu_len, uint32_t user_token);

/**
 * @brief Cancel a retransmission entry by FID
 * @param fid  Frame identifier
 * @return IPL_OK if found and cancelled
 */
int ipl_rtx_cancel(uint8_t fid);

/**
 * @brief Handle ACK reception: mark matching entry as complete
 * @param fid  Frame identifier from ACK
 * @param dst  Source address of the ACK (original DST)
 * @return IPL_OK if ACK matched, IPL_ERR_NOT_FOUND if no match
 */
int ipl_rtx_ack_received(uint8_t fid, uint64_t dst);

/**
 * @brief Process retransmission timeouts. Call this periodically.
 *        Calculates timeout using exponential backoff:
 *        timeout = IPL_ACK_TIMEOUT × (IPL_BACKOFF_BASE)^retry × (1.0 + random(0,1) × IPL_BACKOFF_JITTER)
 *
 *        Fires the following events via the event_cb registered in ipl_rtx_init():
 *          - IPL_EVT_ACK_TIMEOUT  when a retransmission timeout expires
 *          - IPL_EVT_TX_FAILED    when max retries reached without ACK
 *
 * @param current_ms  Current system time in milliseconds
 */
void ipl_rtx_process(uint32_t current_ms);

/**
 * @brief Get the number of active retransmission entries
 */
uint8_t ipl_rtx_active_count(void);

/**
 * @brief Get an active retransmission entry by index
 * @param index  Entry index
 * @return Pointer to entry, or NULL if invalid
 */
ipl_rtx_entry_t *ipl_rtx_get_entry(uint8_t index);

/**
 * @brief Get the next FID value (increments modulo 256)
 */
uint8_t ipl_rtx_next_fid(void);

/**
 * @brief Set the starting FID value (for sample-data verification)
 * @param fid  Starting FID. Subsequent ipl_rtx_next_fid() returns will
 *             begin from this value.
 */
void ipl_rtx_set_fid(uint8_t fid);

#ifdef __cplusplus
}
#endif

#endif /* IPL_RETRANSMIT_H */
