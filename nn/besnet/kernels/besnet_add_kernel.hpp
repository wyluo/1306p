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

#ifndef __BESNET_ADD_KERNEL_HPP__
#define __BESNET_ADD_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t block_size;
    int32_t input1_offset;
    int32_t input1_mult;
    int32_t input1_shift;
    int32_t input2_offset;
    int32_t input2_mult;
    int32_t input2_shift;
    int32_t left_shift;
    int32_t output_offset;
    int32_t output_mult;
    int32_t output_shift;
    int32_t activation_min;
    int32_t activation_max;
} besnet_add_params;

template <besnet_data_type data_type>
besnet_status besnet_elementwise_add(
                const uint8_t *input1,
                const uint8_t *input2,
                uint8_t *output,
                const besnet_add_params *params);

}  // namespace kernel
}  // namespace besnet

// Add layer has no BECO implementation, use CMSIS instead
#if defined(BESNET_USE_BECO) || defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_add_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_add_kernel.ipp"
#else
#include "besnet_add_kernel.ipp"
#endif

#endif  // __BESNET_ADD_KERNEL_HPP__
