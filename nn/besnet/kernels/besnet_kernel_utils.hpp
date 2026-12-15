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

#ifndef __BESNET_KERNEL_UTILS_HPP__
#define __BESNET_KERNEL_UTILS_HPP__

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BESNET_ROUND
#define BESNET_ROUND(x) ((0x1 << x) >> 1)
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef REDUCE_MULTIPLIER
#define REDUCE_MULTIPLIER(_mult) ((_mult < 0x7FFF0000) ? ((_mult + (1 << 15)) >> 16) : 0x7FFF)
#endif

static inline int32_t BESNET_SSAT(int32_t val, uint32_t sat)
{
    if ((sat >= 1U) && (sat <= 32U)) {
        const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
        const int32_t min = -1 - max ;
        if (val > max) {
            return (max);
        }
        else if (val < min) {
            return (min);
        }
    }
    return (val);
}

static inline int32_t besnet_requantize_core_s8(int32_t val, int32_t mult,
                                                int32_t shift)
{
    int64_t long_long = 1 << 30;
    int32_t out = (int32_t)(((int64_t)val * mult + long_long) >> 31);
    if (shift >= 0) {
        out <<= shift;
    } else {
        out = (out + BESNET_ROUND(-shift)) >> -shift;
    }
    return out;
}

static inline int32_t besnet_requantize_core_s16(int32_t val, int32_t mult,
                                                 int32_t shift)
{
    mult = REDUCE_MULTIPLIER(mult);
    int64_t new_val = (int64_t)val * mult;

    int32_t out = new_val >> (14 - shift);
    return (out + 1) >> 1;
}

static inline int8_t besnet_requantize_s8(int32_t val, int32_t mult,
                                          int32_t shift, int32_t out_offset,
                                          int32_t min, int32_t max)
{
    int32_t out = besnet_requantize_core_s8(val, mult, shift);

    out += out_offset;
    out = MAX(out, min);
    out = MIN(out, max);
    return (int8_t)out;
}

static inline int16_t besnet_requantize_s16(int64_t val, int32_t mult,
                                            int32_t shift, int32_t min, int32_t max)
{
    mult = REDUCE_MULTIPLIER(mult);
    int64_t new_val = val * mult;

    int32_t out = new_val >> (14 - shift);
    out = (out + 1) >> 1;

    out = MAX(out, min);
    out = MIN(out, max);
    return (int16_t)out;
}

extern const uint16_t besnet_sigmoid_table_uint16[256];

void besnet_nn_activation_s16(const int16_t *input,
                              int16_t *output,
                              const int32_t size,
                              const int32_t left_shift,
                              const bool is_sigmoid);

#ifdef __cplusplus
}
#endif

#endif
