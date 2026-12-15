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

#ifndef __BESNET_FC_KERNEL_HPP__
#define __BESNET_FC_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t batch;
    int32_t input_cols;
    int32_t output_cols;
    int32_t input_offset;
    int32_t output_offset;
    const int32_t *multiplier;
    const int32_t *shift;
    int32_t activation_min;
    int32_t activation_max;
    uint8_t *buffer;
} besnet_fc_params;

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_fully_connected(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_fc_params *params);

}  // namespace kernel
}  // namespace besnet

#if defined(BESNET_USE_BECO)
#include "beco/besnet_fc_kernel.ipp"
#elif defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_fc_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_fc_kernel.ipp"
#else
#include "besnet_fc_kernel.ipp"
#endif

#endif  // __BESNET_FC_KERNEL_HPP__
