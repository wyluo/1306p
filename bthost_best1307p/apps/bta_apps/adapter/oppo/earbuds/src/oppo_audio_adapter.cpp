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

#include "oppo_audio_types.h"
#include "oppo_audio_adapter.h"
#include "app_audio_focus_control.h"
#ifdef __cplusplus
extern "C" {
#endif

static sdk_custom_allow_focus_switch oppo_custom_allow_focus_switch = NULL;

static bool custom_audio_allow_switch_req_handle(bt_bdaddr_t* addr)
{
    if(oppo_custom_allow_focus_switch)
    {
        return oppo_custom_allow_focus_switch(addr);
    }
    else
    {
        return true;
    }
}

void custom_audio_allow_switch_focus_request_callback(void *function)
{
    oppo_custom_allow_focus_switch = (sdk_custom_allow_focus_switch)function;
    app_audio_allow_switch_focus_request_callback(custom_audio_allow_switch_req_handle);
}

#ifdef __cplusplus
}
#endif
