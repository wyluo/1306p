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

#ifndef __BESNET_INSTANT_LAYERNORM_KERNEL_HPP__
#define __BESNET_INSTANT_LAYERNORM_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t data_len;
    int32_t dim1;
    int32_t dim2;
    int32_t norm_mode;
    float   input_scale;
    float   output_scale;
    int32_t input_offset;
    int32_t output_offset;
    int32_t activation_min;
    int32_t activation_max;
    float   eps;
} besnet_instant_layernorm_params;

// InstantLayerNorm has only naive implementation
// y = w * (x - mean) / sqrt(var + eps) + b
template <besnet_data_type data_type>
besnet_status besnet_instant_layernorm(
                const uint8_t *input,
                const float *weight,
                const float *bias,
                uint8_t *output,
                const besnet_instant_layernorm_params *params);

}  // namespace kernel
}  // namespace besnet

#include "besnet_instant_layernorm_kernel.ipp"

#endif  // __BESNET_INSTANT_LAYERNORM_KERNEL_HPP__
