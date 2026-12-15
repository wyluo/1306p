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

#ifndef __BESNET_COMMON_HPP__
#define __BESNET_COMMON_HPP__

#include "besnet_types.hpp"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct besnet_state {
    uint8_t *data;
    uint32_t size;
} besnet_state;

typedef struct besnet_data_params {
    besnet_nn_dims input_dims;
    besnet_nn_dims output_dims;
    const uint8_t *input;
    uint8_t *output;
    uint8_t **history;
    uint8_t *buffer;
} besnet_data_params;

void besnet_data_params_init(const int32_t input_n,
                             const int32_t input_h,
                             const int32_t input_w,
                             const int32_t input_c,
                             const int32_t output_n,
                             const int32_t output_h,
                             const int32_t output_w,
                             const int32_t output_c,
                             const uint8_t *input,
                             uint8_t *output,
                             uint8_t **history,
                             uint8_t *buffer,
                             besnet_data_params *params);

#ifdef __cplusplus
}
#endif

#endif  // __BESNET_COMMON_HPP__
