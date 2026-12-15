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

#include "bta_bt_api.h"

#ifdef __cplusplus
extern "C" {
#endif

bool oppo_adapt_nv_record_get_lea_switch_state(uint8_t *pBdAddr, uint8_t *switch_state);
bool oppo_adapt_nv_record_set_lea_switch_state(uint8_t *pBdAddr, uint8_t switch_state);

#ifdef __cplusplus
}
#endif
