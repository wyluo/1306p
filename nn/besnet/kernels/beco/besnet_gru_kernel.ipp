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

#include "beco_nn/beco_nnfunctions.h"

namespace besnet {
namespace kernel {

// Input:  [num_times, num_batches, num_inputs]
// Output: [num_times, num_batches, num_outputs]
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_gru(const uint8_t *input,
                         uint8_t *hidden_state,
                         uint8_t *output,
                         const besnet_gru_params *params)
{
    if constexpr (data_type == BESNET_DATA_S16) {
        arm_cmsis_nn_status res = ARM_CMSIS_NN_ARG_ERROR;
        BECO_INIT();
        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            res = beco_gru_s16_pt(
                    (const int16_t *)input,
                    (const int8_t *)params->input_weights_0,
                    (const int8_t *)params->input_weights_n,
                    (const int8_t *)params->recurrent_weight,
                    params->num_times,
                    params->num_batches,
                    params->num_inputs,
                    params->num_outputs,
                    params->num_layers,
                    (const int32_t *)params->input_bias,
                    (const int32_t *)params->recurrent_bias,
                    params->input_multiplier,
                    params->input_shift,
                    params->recurrent_multiplier,
                    params->recurrent_shift,
                    (int16_t *)params->scratch_buffers,
                    (int16_t *)hidden_state,
                    (int16_t *)output);
        } else {
            res = beco_gru_s16_pc(
                    (const int16_t *)input,
                    (const int8_t *)params->input_weights_0,
                    (const int8_t *)params->input_weights_n,
                    (const int8_t *)params->recurrent_weight,
                    params->num_times,
                    params->num_batches,
                    params->num_inputs,
                    params->num_outputs,
                    params->num_layers,
                    (const int32_t *)params->input_bias,
                    (const int32_t *)params->recurrent_bias,
                    params->input_multiplier,
                    params->input_shift,
                    params->recurrent_multiplier,
                    params->recurrent_shift,
                    (int16_t *)params->scratch_buffers,
                    (int16_t *)hidden_state,
                    (int16_t *)output);
        }
        BECO_EXIT(0);
        return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    } else {
        return BESNET_STATUS_ERROR;
    }
}

}  // namespace kernel
}  // namespace besnet
