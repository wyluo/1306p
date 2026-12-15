/***************************************************************************
 *
 * Copyright 2015-2021 BES.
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
#ifndef __HAL_RMT_IPC_H__
#define __HAL_RMT_IPC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hal_rmt_ipc_pri.h"
#include "cmsis.h"
#include "hal_sleep.h"

#define HAL_RMT_IPC_MAX_SEND_REC_CNT            3

#define HAL_RMT_IPC_ALL_SEND_SEQ                (~0UL)

#define RMT_IPC_DEFAULT_CHAN_MSG_CNT            5

#if defined(RMT_IPC_API_ENABLE)
#include CHIP_SPECIFIC_HDR(hal_rmt_ipc)
#endif

enum HAL_RMT_IPC_CHAN_T {
    HAL_RMT_IPC_CHAN_0,
    HAL_RMT_IPC_CHAN_1,
    HAL_RMT_IPC_CHAN_2,
    HAL_RMT_IPC_CHAN_3,

    HAL_RMT_IPC_CHAN_QTY
};

enum HAL_RMT_IPC_ID_T {
    HAL_RMT_IPC_ID_0,
    HAL_RMT_IPC_ID_1,
    HAL_RMT_IPC_ID_2,
    HAL_RMT_IPC_ID_3,

    HAL_RMT_IPC_ID_QTY
};

enum HAL_RMT_IPC_DEBUG_TYPE_T {
    HAL_RMT_IPC_DEBUG_TYPE_RX       = (1 << 0),
    HAL_RMT_IPC_DEBUG_TYPE_TX       = (1 << 1),
    HAL_RMT_IPC_DEBUG_TYPE_TX_DONE  = (1 << 2),
};

typedef unsigned int (*HAL_RMT_IPC_RX_IRQ_HANDLER)(const void *data, unsigned int len);
typedef void (*HAL_RMT_IPC_TX_IRQ_HANDLER)(const void *data, unsigned int len);

typedef void (*HAL_RMT_IPC_IRQ_INIT)(uint32_t id);
typedef void (*HAL_RMT_IPC_PEER_TX_IRQ_SET)(uint32_t id);
typedef void (*HAL_RMT_IPC_LOCAL_TX_IRQ_CLEAR)(uint32_t id);
typedef void (*HAL_RMT_IPC_RX_IRQ_SUSPEND)(uint32_t id);
typedef void (*HAL_RMT_IPC_RX_IRQ_RESUME)(uint32_t id);
typedef void (*HAL_RMT_IPC_RX_DONE)(uint32_t id);
typedef int (*HAL_RMT_IPC_IRQ_ACTIVE)(uint32_t id, uint32_t type);
typedef void (*HAL_RMT_IPC_IRQ_ENTRY)(void);
typedef int (*HAL_RMT_IPC_PM_NOTIF_HANDLER)(enum HAL_PM_STATE_T state);

struct HAL_RMT_IPC_SEND_RECORD_T {
    struct HAL_RMT_IPC_MSG_T msg;
    bool in_use;
};

typedef void *HAL_RMT_IPC_EP_T;

int hal_rmt_ipc_open(enum HAL_RMT_IPC_CORE_T core, enum HAL_RMT_IPC_CHAN_T chan,
                     HAL_RMT_IPC_RX_IRQ_HANDLER rxhandler, HAL_RMT_IPC_TX_IRQ_HANDLER txhandler,
                     int manual_rx_done, HAL_RMT_IPC_EP_T *ep_out);

int hal_rmt_ipc_close(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_start_recv(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_stop_recv(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_send(HAL_RMT_IPC_EP_T ep, const void *data, unsigned int len);

int hal_rmt_ipc_send_seq(HAL_RMT_IPC_EP_T ep, const void *data, unsigned int len, unsigned int *seq);

int hal_rmt_ipc_rx_done(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_tx_irq_run(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_tx_any_active(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_tx_active(HAL_RMT_IPC_EP_T ep, unsigned int seq);

int hal_rmt_ipc_opened(HAL_RMT_IPC_EP_T ep);

int hal_rmt_ipc_set_chan_state(const struct HAL_RMT_IPC_CFG_T *cfg, uint32_t id, int opened);

#ifdef __cplusplus
}
#endif

#endif
