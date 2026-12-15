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
#if defined(AWE_CP_ACCEL_HOST_TEST)
#include "tests/fakes/awe_cp_accel_test_port.h"
#else
#include "AWECore.h"
#include "AWEInstance.h"
#endif

#include "awe_pump_utils.h"

#include <stddef.h>
#include <stdint.h>

#define AWE_DEFERRED_CALL_LIMIT 10u

int awe_pump_layout_mask(AWEInstance *instance, uint32_t ready_mask)
{
    uint32_t valid_mask;

    if (instance == NULL || instance->numThreads == 0u ||
        instance->numThreads >= 32u) {
        return AWE_PUMP_E_PARAM;
    }

    valid_mask = (1u << instance->numThreads) - 1u;
    if ((ready_mask & ~valid_mask) != 0u) {
        return AWE_PUMP_E_PARAM;
    }

    for (uint32_t layout = 0; layout < instance->numThreads; layout++) {
        INT32 ret;

        if ((ready_mask & (1u << layout)) == 0u) {
            continue;
        }

        ret = awe_audioPump(instance, layout);
        if (ret < 0) {
            return ret;
        }
        if (ret > 0) {
            for (uint32_t i = 0; i < AWE_DEFERRED_CALL_LIMIT; i++) {
                ret = awe_deferredSetCall(instance);
                if (ret <= 0) {
                    break;
                }
            }
            if (ret > 0) {
                return AWE_PUMP_E_DEFERRED_LIMIT;
            }
            if (ret < 0) {
                return ret;
            }
        }
    }

    return AWE_PUMP_OK;
}

int awe_pump_all_ready(AWEInstance *instance)
{
    uint32_t valid_mask;

    if (instance == NULL || instance->numThreads == 0u ||
        instance->numThreads >= 32u) {
        return AWE_PUMP_E_PARAM;
    }

    valid_mask = (1u << instance->numThreads) - 1u;
    for (uint32_t pass = 0; pass < instance->numThreads; pass++) {
        INT32 ready_mask = awe_audioGetPumpMask(instance);
        int ret;

        if (ready_mask < 0) {
            return ready_mask;
        }
        if ((ready_mask & (INT32)valid_mask) == 0) {
            break;
        }

        ret = awe_pump_layout_mask(instance,
                                   (uint32_t)ready_mask & valid_mask);
        if (ret < 0) {
            return ret;
        }
    }

    return AWE_PUMP_OK;
}
