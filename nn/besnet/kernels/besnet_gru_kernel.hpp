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

#ifndef __BESNET_GRU_KERNEL_HPP__
#define __BESNET_GRU_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t num_times;
    int32_t num_batches;
    int32_t num_inputs;
    int32_t num_outputs;
    int32_t num_layers;

    const uint8_t *input_weights_0;
    const uint8_t *input_weights_n;
    const uint8_t *recurrent_weight;

    const uint8_t *input_bias;
    const uint8_t *recurrent_bias;

    const int32_t *input_multiplier;
    const int32_t *input_shift;
    const int32_t *recurrent_multiplier;
    const int32_t *recurrent_shift;

    uint8_t *scratch_buffers;
} besnet_gru_params;

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_gru(const uint8_t *input,
                         uint8_t *hidden_state,
                         uint8_t *output,
                         const besnet_gru_params *params);

}  // namespace kernel
}  // namespace besnet

#if defined(BESNET_USE_BECO)
#include "beco/besnet_gru_kernel.ipp"
#elif defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_gru_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_gru_kernel.ipp"
#else
#include "besnet_gru_kernel.ipp"
#endif

#endif  // __BESNET_GRU_KERNEL_HPP__
