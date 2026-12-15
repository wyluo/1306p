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

#include "plat_addr_map.h"

#if defined(SENS_CMU_BASE) && !defined(CHIP_ROLE_CP)

#include "cmsis_nvic.h"
#include "hal_rmt_ipc_pri.h"

#define MCU2SENS_BIT_OFFSET                  0

#define MCU2SENS_IPC_NAME                    mcuc0_2_sensc0
#define MCU2SENS_IPC_NAME_STR                "MCUC0-SENSC0"

#ifndef MCU2SENS_CHAN_MSG_CNT
#define MCU2SENS_CHAN_MSG_CNT                8
#endif

#define MCU_CFG_PTR_LOC                     (SENS_MAILBOX_BASE + 0)
#define SENS_CFG_PTR_LOC                    (MCU_CFG_PTR_LOC + sizeof(struct HAL_RMT_IPC_CFG_T *))

STATIC_ASSERT((2 * sizeof(struct HAL_RMT_IPC_CFG_T *)) <= SENS_MAILBOX_SIZE, "SENS_MAILBOX_SIZE too small");

#include CHIP_SPECIFIC_HDR(hal_mcu2sens_pri)

static const IRQn_Type rx_irq_id[MCU2SENS_CHAN_QTY] = {
    SENS2MCU_DATA_IRQn,
    SENS2MCU_DATA1_IRQn,
};

static const IRQn_Type tx_irq_id[MCU2SENS_CHAN_QTY] = {
    MCU2SENS_DONE_IRQn,
    MCU2SENS_DONE1_IRQn,
};

#endif
