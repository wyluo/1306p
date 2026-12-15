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

#ifndef __BESNET_PRELU_KERNEL_HPP__
#define __BESNET_PRELU_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t block_size;
    int32_t input_offset;
    int32_t output_offset;
    int32_t output_mult_1;
    int32_t output_shift_1;
    int32_t output_mult_2;
    int32_t output_shift_2;
    int32_t activation_min;
    int32_t activation_max;
} besnet_prelu_params;

// PReLU has only naive implementation
template <besnet_data_type data_type>
besnet_status besnet_prelu(
                const uint8_t *input,
                uint8_t *output,
                const besnet_prelu_params *params);

}  // namespace kernel
}  // namespace besnet

#include "besnet_prelu_kernel.ipp"

#endif  // __BESNET_PRELU_KERNEL_HPP__
