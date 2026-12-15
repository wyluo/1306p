/***************************************************************************
 *
 * Copyright 2015-2023 BES.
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
#include "cmsis.h"
#include "plat_types.h"
#include "mcpp_cmd.h"
#include "mcpp_core.h"

#ifdef RTOS
#include "cmsis_os.h"
#include "app_rpc_api.h"
#endif

APP_MCPP_CORE_T g_mcpp_core = APP_MCPP_CORE_BT_HOST;

extern const MCPP_CMD_CFG_T *g_mcpp_cmd_cfg[APP_MCPP_CORE_QTY];

#ifdef APP_MCPP_M55_BT_HOST
#include "rpc_m55_bth.h"
/*****************************BT HOST to M55*****************************/
static const MCPP_CMD_CFG_T g_mcpp_cmd_m55_cfg = {
    .core        = APP_RPC_CORE_BTH_M55,

    .rsp_cmd     = M55_BTH_TASK_CMD_MCPP_RSP,
    .no_rsp_cmd  = M55_BTH_TASK_CMD_MCPP_NO_RSP,
};
#endif

void mcpp_load_core_cmd_cfg(void)
{
#ifdef APP_MCPP_M55_BT_HOST
    g_mcpp_cmd_cfg[APP_MCPP_CORE_M55] = &g_mcpp_cmd_m55_cfg;
#endif
}

#ifdef APP_MCPP_M55_BT_HOST_NO_RTOS
#include "hal_sys2bth.h"
static int mcpp_m55_bt_host_tx_data(const void *data, uint32_t len)
{
    return hal_sys2bth_send(HAL_SYS2BTH_ID_0, data, len);
}
#endif

bool mcpp_target_core_is_baremetal(APP_MCPP_CORE_T server)
{
#ifdef APP_MCPP_M55_BT_HOST_NO_RTOS
    if (server == APP_MCPP_CORE_M55){
        return true;
    } else
#endif
    {
        return false;
    }
}

int32_t mcpp_core_baremetal_send_data(APP_MCPP_CORE_T server, void *data, uint32_t len)
{
#ifdef APP_MCPP_M55_BT_HOST_NO_RTOS
    if (server == APP_MCPP_CORE_M55){
        mcpp_m55_bt_host_tx_data(data, len);
    } else
#endif
    {
        ASSERT(0, "[%s]:target_core:%d is error", __func__, server);
    }
    return 0;
}