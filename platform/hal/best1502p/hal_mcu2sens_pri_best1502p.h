/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#ifndef __HAL_MCU2SENS_PRI_BEST1502P_H__
#define __HAL_MCU2SENS_PRI_BEST1502P_H__

#include "plat_addr_map.h"

#if defined(SENS_CMU_BASE)

#include "cmsis_nvic.h"
#include "hal_ipc_notify_api.h"
#include "hal_ipc_notify.h"
#include "hal_location.h"
#include "hal_rmt_ipc_pri.h"
#include "hal_trace.h"
#include "hal_mcu2sens.h"
#include CHIP_SPECIFIC_HDR(reg_cmu)
#include CHIP_SPECIFIC_HDR(reg_senscmu)

#define MCU2SENS_CHAN_QTY                   (HAL_RMT_IPC_CHAN_1 + 1)

#ifndef MCU2SENS_CHAN_MSG_CNT
#define MCU2SENS_CHAN_MSG_CNT               RMT_IPC_DEFAULT_CHAN_MSG_CNT
#endif

#define _MCU2SENS_FUNC_API0(stem, name)      hal_ ## stem ## _ ## name
#define _MCU2SENS_FUNC_API1(stem, name)      _MCU2SENS_FUNC_API0(stem, name)

#define MCU2SENS_FUNC_API(name)              _MCU2SENS_FUNC_API1(MCU2SENS_IPC_NAME, name)

#define _MCU2SENS_CFG_NAME(stem)             stem ## _cfg
#define MCU2SENS_CFG_NAME(stem)              _MCU2SENS_CFG_NAME(stem)

#ifndef MCU2SENS_CHAN_RECORD_LOC
#define MCU2SENS_CHAN_RECORD_LOC             SYNC_FLAGS_LOC
#endif

static struct CMU_T * const cmu = (struct CMU_T *)CMU_BASE;
static struct SENSCMU_T * const senscmu = (struct SENSCMU_T *)SENS_CMU_BASE;

static const IRQn_Type rx_irq_id[MCU2SENS_CHAN_QTY];
static const IRQn_Type tx_irq_id[MCU2SENS_CHAN_QTY];

static const uint16_t chan_msg_num[MCU2SENS_CHAN_QTY] = {
    MCU2SENS_CHAN_MSG_CNT,
    RMT_IPC_DEFAULT_CHAN_MSG_CNT,
};

static const struct HAL_IPC_NOTIFY_CFG_T mcu2sens_ipc_notify_cfg;

static struct HAL_IPC_NOTIFY_CH_CFG_T mcu2sens_ipc_notify_chan_cfg[MCU2SENS_CHAN_QTY];

static struct HAL_RMT_IPC_CH_CTRL_T mcu2sens_chan_ctrl[MCU2SENS_CHAN_QTY];
MCU2SENS_CHAN_RECORD_LOC
static struct HAL_RMT_IPC_CH_CFG_T mcu2sens_chan_cfg[MCU2SENS_CHAN_QTY];
MCU2SENS_CHAN_RECORD_LOC
static struct HAL_RMT_IPC_MSG_T mcu2sens_send_msg[MCU2SENS_CHAN_MSG_CNT + RMT_IPC_DEFAULT_CHAN_MSG_CNT];

const struct HAL_RMT_IPC_CFG_T MCU2SENS_CFG_NAME(MCU2SENS_IPC_NAME);

static int hal_mcu2sens_peer_irq_set(enum HAL_RMT_IPC_CHAN_T id, enum HAL_RMT_IPC_IRQ_TYPE_T type)
{
    uint32_t value;

    if (id >= MCU2SENS_CHAN_QTY) {
        return 1;
    }

    if (type != HAL_RMT_IPC_IRQ_DATA_IND) {
        return 2;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        value = SENS_CMU_SENS2MCU_DATA_IND_SET;
    } else {
        value = SENS_CMU_SENS2MCU_DATA1_IND_SET;
    }
    value <<= MCU2SENS_BIT_OFFSET;

    senscmu->SENS2MCU_IRQ_SET = value;
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        value = CMU_MCU2SENS_DATA_IND_SET;
    } else {
        value = CMU_MCU2SENS_DATA1_IND_SET;
    }
    value <<= MCU2SENS_BIT_OFFSET;

    cmu->MCU2SENS_IRQ_SET = value;
#endif

    return 0;
}

static int hal_mcu2sens_local_irq_clear(enum HAL_RMT_IPC_CHAN_T id, enum HAL_RMT_IPC_IRQ_TYPE_T type)
{
    uint32_t value;

    if (id >= MCU2SENS_CHAN_QTY) {
        return 1;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_MCU2SENS_DATA_IND_CLR;
        } else {
            value = SENS_CMU_MCU2SENS_DATA_DONE_CLR;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_MCU2SENS_DATA1_IND_CLR;
        } else {
            value = SENS_CMU_MCU2SENS_DATA1_DONE_CLR;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
        cmu->MCU2SENS_IRQ_CLR = value;
        // Flush the clear operation immediately
        __DMB();
        cmu->MCU2SENS_IRQ_CLR;
        __DMB();
    } else {
        senscmu->SENS2MCU_IRQ_CLR = value;
        __DMB();
        senscmu->SENS2MCU_IRQ_CLR;
        __DMB();
    }
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_SENS2MCU_DATA_IND_CLR;
        } else {
            value = CMU_SENS2MCU_DATA_DONE_CLR;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_SENS2MCU_DATA1_IND_CLR;
        } else {
            value = CMU_SENS2MCU_DATA1_DONE_CLR;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
        senscmu->SENS2MCU_IRQ_CLR = value;
        // Flush the clear operation immediately
        __DMB();
        senscmu->SENS2MCU_IRQ_CLR;
        __DMB();
    } else {
        cmu->MCU2SENS_IRQ_CLR = value;
        __DMB();
        cmu->MCU2SENS_IRQ_CLR;
        __DMB();
    }
#endif

    return 0;
}

static int hal_mcu2sens_local_irq_mask_set(enum HAL_RMT_IPC_CHAN_T id, enum HAL_RMT_IPC_IRQ_TYPE_T type)
{
    uint32_t value;

    if (id >= MCU2SENS_CHAN_QTY) {
        return 1;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA_MSK_SET;
        } else {
            value = SENS_CMU_SENS2MCU_DATA_MSK_SET;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA1_MSK_SET;
        } else {
            value = SENS_CMU_SENS2MCU_DATA1_MSK_SET;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    senscmu->SENS2MCU_IRQ_SET = value;
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA_MSK_SET;
        } else {
            value = CMU_MCU2SENS_DATA_MSK_SET;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA1_MSK_SET;
        } else {
            value = CMU_MCU2SENS_DATA1_MSK_SET;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    cmu->MCU2SENS_IRQ_SET = value;
#endif

    return 0;
}

static int hal_mcu2sens_local_irq_mask_clear(enum HAL_RMT_IPC_CHAN_T id, enum HAL_RMT_IPC_IRQ_TYPE_T type)
{
    uint32_t value;

    if (id >= MCU2SENS_CHAN_QTY) {
        return 1;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA_MSK_CLR;
        } else {
            value = SENS_CMU_SENS2MCU_DATA_MSK_CLR;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA1_MSK_CLR;
        } else {
            value = SENS_CMU_SENS2MCU_DATA1_MSK_CLR;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    senscmu->SENS2MCU_IRQ_CLR = value;
    __DMB();
    senscmu->SENS2MCU_IRQ_CLR;
    __DMB();
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA_MSK_CLR;
        } else {
            value = CMU_MCU2SENS_DATA_MSK_CLR;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA1_MSK_CLR;
        } else {
            value = CMU_MCU2SENS_DATA1_MSK_CLR;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    cmu->MCU2SENS_IRQ_CLR = value;
    __DMB();
    cmu->MCU2SENS_IRQ_CLR;
    __DMB();
#endif

    return 0;
}

static int hal_mcu2sens_irq_active(uint32_t id32, uint32_t type)
{
    uint32_t value;
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    if (id >= MCU2SENS_CHAN_QTY) {
        return 1;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA_INTR_MSK;
        } else {
            value = SENS_CMU_SENS2MCU_DATA_INTR_MSK;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = SENS_CMU_MCU2SENS_DATA1_INTR_MSK;
        } else {
            value = SENS_CMU_SENS2MCU_DATA1_INTR_MSK;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    return !!(senscmu->SENS2MCU_IRQ_SET & value);
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA_INTR_MSK;
        } else {
            value = CMU_MCU2SENS_DATA_INTR_MSK;
        }
    } else {
        if (type == HAL_RMT_IPC_IRQ_DATA_IND) {
            value = CMU_SENS2MCU_DATA1_INTR_MSK;
        } else {
            value = CMU_MCU2SENS_DATA1_INTR_MSK;
        }
    }
    value <<= MCU2SENS_BIT_OFFSET;

    return !!(cmu->MCU2SENS_IRQ_SET & value);
#endif
}

static void hal_mcu2sens_irq_init(uint32_t id32)
{
    uint32_t value;
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    if (id >= MCU2SENS_CHAN_QTY) {
        return;
    }

#ifdef CHIP_SUBSYS_SENS
    if (id == HAL_RMT_IPC_CHAN_0) {
        value = SENS_CMU_MCU2SENS_DATA_DONE_CLR | SENS_CMU_SENS2MCU_DATA_IND_CLR;
    } else {
        value = SENS_CMU_MCU2SENS_DATA1_DONE_CLR | SENS_CMU_SENS2MCU_DATA1_IND_CLR;
    }
    value <<= MCU2SENS_BIT_OFFSET;

    senscmu->SENS2MCU_IRQ_CLR = value;
    __DMB();
    senscmu->SENS2MCU_IRQ_CLR;
#else
    if (id == HAL_RMT_IPC_CHAN_0) {
        value = CMU_SENS2MCU_DATA_DONE_CLR | CMU_MCU2SENS_DATA_IND_CLR;
    } else {
        value = CMU_SENS2MCU_DATA1_DONE_CLR | CMU_MCU2SENS_DATA1_IND_CLR;
    }
    value <<= MCU2SENS_BIT_OFFSET;

    cmu->MCU2SENS_IRQ_CLR = value;
    __DMB();
    cmu->MCU2SENS_IRQ_CLR;
#endif

    __DMB();

    hal_mcu2sens_local_irq_mask_set(id, HAL_RMT_IPC_IRQ_DATA_IND);
    hal_mcu2sens_local_irq_mask_set(id, HAL_RMT_IPC_IRQ_DATA_DONE);
}

static void hal_mcu2sens_peer_tx_irq_set(uint32_t id32)
{
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    hal_mcu2sens_peer_irq_set(id, HAL_RMT_IPC_IRQ_DATA_IND);
}

static void hal_mcu2sens_local_tx_irq_clear(uint32_t id32)
{
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    hal_mcu2sens_local_irq_clear(id, HAL_RMT_IPC_IRQ_DATA_DONE);
}

static void hal_mcu2sens_rx_done_id32(uint32_t id32)
{
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    hal_mcu2sens_local_irq_clear(id, HAL_RMT_IPC_IRQ_DATA_IND);
    hal_mcu2sens_local_irq_mask_set(id, HAL_RMT_IPC_IRQ_DATA_IND);
}

static void hal_mcu2sens_rx_irq_suspend(uint32_t id32)
{
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    hal_mcu2sens_local_irq_mask_clear(id, HAL_RMT_IPC_IRQ_DATA_IND);
}

static void hal_mcu2sens_rx_irq_resume(uint32_t id32)
{
    enum HAL_RMT_IPC_CHAN_T id = (enum HAL_RMT_IPC_CHAN_T)id32;

    hal_mcu2sens_local_irq_mask_set(id, HAL_RMT_IPC_IRQ_DATA_IND);
}

static void hal_mcu2sens_rx_irq_handler(void)
{
    hal_rmt_ipc_rx_irq_handler(&MCU2SENS_CFG_NAME(MCU2SENS_IPC_NAME));
}

static void hal_mcu2sens_tx_irq_handler(void)
{
    hal_rmt_ipc_tx_irq_handler(&MCU2SENS_CFG_NAME(MCU2SENS_IPC_NAME));
}

#ifdef CORE_SLEEP_POWER_DOWN
static int hal_mcu2sens_pm_notif_handler(enum HAL_PM_STATE_T state)
{
    return hal_rmt_ipc_pm_notif_handler(&MCU2SENS_CFG_NAME(MCU2SENS_IPC_NAME), state);
}
#endif

const struct HAL_RMT_IPC_CFG_T MCU2SENS_CFG_NAME(MCU2SENS_IPC_NAME) = {
    .name = MCU2SENS_IPC_NAME_STR,
#ifdef CHIP_SUBSYS_SENS
    .peer_chan_cfg_pp = (struct HAL_RMT_IPC_CH_CFG_T **)MCU_CFG_PTR_LOC,
    .local_chan_cfg_pp = (struct HAL_RMT_IPC_CH_CFG_T **)SENS_CFG_PTR_LOC,
#else
    .peer_chan_cfg_pp = (struct HAL_RMT_IPC_CH_CFG_T **)SENS_CFG_PTR_LOC,
    .local_chan_cfg_pp = (struct HAL_RMT_IPC_CH_CFG_T **)MCU_CFG_PTR_LOC,
#endif

    .wake_lock_en = true,
    .chan_num = MCU2SENS_CHAN_QTY,
    .total_msg_num = ARRAY_SIZE(mcu2sens_send_msg),
    .chan_ctrl = &mcu2sens_chan_ctrl[0],
    .chan_cfg = &mcu2sens_chan_cfg[0],
    .send_msg_list = &mcu2sens_send_msg[0],
    .chan_msg_num = &chan_msg_num[0],

    .rx_irq_id = &rx_irq_id[0],
    .tx_irq_id = &tx_irq_id[0],

#ifdef OPENAMP_ENABLE
    .openamp_rsc_start = (uint32_t)__resource_table_start__,
    .openamp_rsc_end = (uint32_t)__resource_table_end__,
#endif

    .irq_init = hal_mcu2sens_irq_init,
    .peer_tx_irq_set = hal_mcu2sens_peer_tx_irq_set,
    .local_tx_irq_clear = hal_mcu2sens_local_tx_irq_clear,
    .rx_done = hal_mcu2sens_rx_done_id32,
    .irq_active = hal_mcu2sens_irq_active,
    .rx_irq_suspend = hal_mcu2sens_rx_irq_suspend,
    .rx_irq_resume = hal_mcu2sens_rx_irq_resume,
    .rx_irq_entry = hal_mcu2sens_rx_irq_handler,
    .tx_irq_entry = hal_mcu2sens_tx_irq_handler,
#ifdef CORE_SLEEP_POWER_DOWN
    .pm_notif_handler = hal_mcu2sens_pm_notif_handler,
#endif
};


// ipc notify api

static void hal_mcu2sens_ipc_notify_rx_irq_handler(void)
{
    hal_ipc_notify_internal_rx_irq_handler(&mcu2sens_ipc_notify_cfg);
}

static void hal_mcu2sens_ipc_notify_tx_irq_handler(void)
{
    hal_ipc_notify_internal_tx_irq_handler(&mcu2sens_ipc_notify_cfg);
}

#ifdef CORE_SLEEP_POWER_DOWN
static int hal_mcu2sens_ipc_pm_notif_handler(enum HAL_PM_STATE_T state)
{
    return hal_ipc_notify_pm_notif_handler(&mcu2sens_ipc_notify_cfg, state);
}
#endif

static const struct HAL_IPC_NOTIFY_CFG_T mcu2sens_ipc_notify_cfg = {
    .name = "MCU2SENS",
    .core = HAL_IPC_NOTIFY_CORE_SYS_SENS,

    .irq_init = hal_mcu2sens_irq_init,
    .peer_tx_irq_set = hal_mcu2sens_peer_tx_irq_set,
    .local_tx_irq_clear = hal_mcu2sens_local_tx_irq_clear,

    .rx_done = hal_mcu2sens_rx_done_id32,
    .irq_active = hal_mcu2sens_irq_active,
    .rx_irq_entry = hal_mcu2sens_ipc_notify_rx_irq_handler,
    .tx_irq_entry = hal_mcu2sens_ipc_notify_tx_irq_handler,
    .chan_num = MCU2SENS_CHAN_QTY,
    .chan_cfg = &mcu2sens_ipc_notify_chan_cfg[0],
#ifdef CORE_SLEEP_POWER_DOWN
    .pm_notif_handler = hal_mcu2sens_ipc_pm_notif_handler,
#endif

    .rx_irq_id = &rx_irq_id[0],
    .tx_irq_id = &tx_irq_id[0],

};

int MCU2SENS_FUNC_API(ipc_notify_open)(enum HAL_RMT_IPC_CHAN_T id, HAL_MCU2SENS_NOTIFY_IRQ_HANDLER rxhandler, HAL_MCU2SENS_NOTIFY_IRQ_HANDLER txhandler)
{
    return hal_ipc_notify_internal_open(&mcu2sens_ipc_notify_cfg, id, rxhandler, txhandler);
}

int MCU2SENS_FUNC_API(ipc_notify_start_recv)(enum HAL_RMT_IPC_CHAN_T id)
{
    return hal_ipc_notify_internal_start_recv(&mcu2sens_ipc_notify_cfg, id);
}

int MCU2SENS_FUNC_API(ipc_notify_interrupt_core)(enum HAL_RMT_IPC_CHAN_T id)
{
    return hal_ipc_notify_internal_peer_irq_set(&mcu2sens_ipc_notify_cfg, (uint32_t)id);
}

int MCU2SENS_FUNC_API(ipc_notify_close)(enum HAL_RMT_IPC_CHAN_T id)
{
    return hal_ipc_notify_internal_close(&mcu2sens_ipc_notify_cfg, (uint32_t)id);
}

#endif // SENS_CMU_BASE
#endif
