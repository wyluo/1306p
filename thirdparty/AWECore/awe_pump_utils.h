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
#ifndef __AWE_PUMP_UTILS_H__
#define __AWE_PUMP_UTILS_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct _AWEInstance;

enum AWE_PUMP_RESULT_T {
    AWE_PUMP_OK = 0,
    AWE_PUMP_E_PARAM = -1,
    AWE_PUMP_E_DEFERRED_LIMIT = -2,
};

/* Pump the layouts indicated by ready_mask.
 * Returns AWE_PUMP_OK (0) on success. Negative values other than the
 * AWE_PUMP_E_* codes above are AWE-internal error codes passed through
 * from awe_audioPump()/awe_deferredSetCall(). */
int awe_pump_layout_mask(struct _AWEInstance *instance, uint32_t ready_mask);

/* Pump all currently ready layouts for the given instance.
 * Returns AWE_PUMP_OK (0) on success, pump error codes on failure
 * (see awe_pump_layout_mask()). */
int awe_pump_all_ready(struct _AWEInstance *instance);

#ifdef __cplusplus
}
#endif

#endif
