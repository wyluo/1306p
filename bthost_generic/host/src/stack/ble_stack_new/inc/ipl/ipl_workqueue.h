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

/*
 * Description: IP Link Protocol - Event-driven work queue
 *   Simple FIFO event queue that runs on the BT thread.
 *   All IP Link operations are event-driven and non-blocking.
 */

#ifndef IPL_WORKQUEUE_H
#define IPL_WORKQUEUE_H

#include "ipl_types.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Event IDs
 * ======================================================================== */

typedef enum
{
    IPL_WQ_EVT_NONE = 0,

    /* TX path */
    IPL_WQ_EVT_TX_REQUEST,          /* Upper layer TX request */
    IPL_WQ_EVT_TX_KEY_DONE,        /* Key derivation completed for TX */
    IPL_WQ_EVT_TX_CCM_DONE,        /* CCM encrypt completed for TX */
    IPL_WQ_EVT_TX_PRIVACY_DONE,    /* Privacy obfuscation completed for TX */
    IPL_WQ_EVT_TX_SEND_DONE,       /* Bearer send completed */

    /* RX path */
    IPL_WQ_EVT_RX_PDU,             /* PDU received from bearer */
    IPL_WQ_EVT_RX_KEY_DONE,        /* Key lookup completed for RX */
    IPL_WQ_EVT_RX_PRIVACY_DONE,    /* Privacy deobfuscation completed for RX */
    IPL_WQ_EVT_RX_CCM_DONE,        /* CCM decrypt completed for RX */

    /* Key management */
    IPL_WQ_EVT_KEY_ADD,            /* Add a key (async derivation) */
    IPL_WQ_EVT_KEY_DERIVE_DONE,    /* Key derivation completed */

    /* Timers */
    IPL_WQ_EVT_RTX_TIMEOUT,        /* Retransmission timeout */
    IPL_WQ_EVT_L2CAP_IDLE,         /* L2CAP idle timeout */

    /* Bearer events */
    IPL_WQ_EVT_L2CAP_CONNECTED,
    IPL_WQ_EVT_L2CAP_DISCONNECTED,

    IPL_WQ_EVT_MAX,
} ipl_wq_evt_id_t;

/* ======================================================================== *
 *  Event Structure
 * ======================================================================== */

typedef struct ipl_wq_event
{
    ipl_wq_evt_id_t     id;
    void               *data;         /* Opaque pointer to event-specific data */
    struct ipl_wq_event *next;        /* Linked list */
} ipl_wq_event_t;

typedef void (*ipl_wq_handler_t)(ipl_wq_event_t *evt);

/* ======================================================================== *
 *  Work Queue API
 * ======================================================================== */

/**
 * @brief Initialize the work queue with dynamic event pool
 * @param max_events  Maximum number of events in the pool (0 = use IPL_CFG_WQ_MAX_EVENTS)
 */
void ipl_workqueue_init(uint8_t max_events);

/**
 * @brief Deinitialize the work queue, free all resources
 */
void ipl_workqueue_deinit(void);

/**
 * @brief Post an event to the work queue (thread-safe)
 * @param id    Event ID
 * @param data  Event-specific data (pointer, must remain valid until processed)
 * @return IPL_OK on success, IPL_ERR_NOMEM if queue is full
 */
int ipl_workqueue_post(ipl_wq_evt_id_t id, void *data);

/**
 * @brief Process all pending events in the queue.
 *        Must be called from the BT thread (main loop or idle hook).
 *        Processes one event per call, returns the number of events remaining.
 * @return Number of events remaining in the queue
 */
int ipl_workqueue_process(void);

/**
 * @brief Get the number of pending events
 */
int ipl_workqueue_pending(void);

/**
 * @brief Flush (discard) all pending events
 */
void ipl_workqueue_flush(void);

#ifdef __cplusplus
}
#endif

#endif /* IPL_WORKQUEUE_H */
