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

#ifndef __BESNET_TEST_H__
#define __BESNET_TEST_H__

#include <math.h>
#include <stdint.h>
#include <string.h>
#include "custom_allocator.h"
#include "besnet_kernel_utils.hpp"

#include "hal_timer.h"
#include "hal_trace.h"
#include "dwt.h"

#define BESNET_GET_TIME_ENTER(id) \
    static uint32_t s_time##id, e_time##id, n_cycle##id, lock##id; \
    dwt_enable();   \
    TRACE_FLUSH();  \
    hal_sys_timer_delay(16);    \
    s_time##id = hal_fast_sys_timer_get();  \
    lock##id = int_lock();  \
    dwt_reset_cycle_cnt();

#define BESNET_GET_TIME_EXIT(id, func)    \
    n_cycle##id = dwt_read_cycle_cnt(); \
    int_unlock(lock##id);   \
    e_time##id = hal_fast_sys_timer_get();  \
    TRACE_FLUSH();  \
    hal_sys_timer_delay(16);    \
    TRACE(3, "[%s] cost %dus cycle: %d at sysfreq %d", \
        func, \
        FAST_TICKS_TO_US(e_time##id - s_time##id), \
        n_cycle##id, \
        hal_sys_timer_calc_cpu_freq(5, 0));

#ifdef __cplusplus
extern "C" {
#endif

static inline void quant_data_s8(const float *input, float scale, int zp, int len, int8_t *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (int8_t)BESNET_SSAT(((int16_t)roundf(input[i] / scale + zp)), 8);
    }
}

static inline void dequant_data_s8(const int8_t *input, float scale, int zp, int len, float *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = ((float)input[i] - zp) * scale;
    }
}

static inline void quant_data_s16(const float *input, float scale, int len, int16_t *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (int16_t)BESNET_SSAT(((int16_t)roundf(input[i] / scale)), 16);
    }
}

static inline void dequant_data_s16(const int16_t *input, float scale, int len, float *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (float)input[i] * scale;
    }
}

void besnet_test_fc_layer(custom_allocator *allocator);
void besnet_test_conv_layer(custom_allocator *allocator);
void besnet_test_dwconv_layer(custom_allocator *allocator);
void besnet_test_add_layer(custom_allocator *allocator);
void besnet_test_mul_layer(custom_allocator *allocator);
void besnet_test_prelu_layer(custom_allocator *allocator);
void besnet_test_instant_layernorm_layer(custom_allocator *allocator);
void besnet_test_gru_layer(custom_allocator *allocator);

#ifdef __cplusplus
}
#endif

#endif  // __BESNET_TEST_H__
