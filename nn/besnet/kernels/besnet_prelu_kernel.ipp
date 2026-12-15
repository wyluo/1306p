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

#include "besnet_kernel_utils.hpp"

namespace besnet {
namespace kernel {

// y = x          (x >= 0)
// y = w * x      (x < 0, weight fused into multiplier/shift)
template <besnet_data_type data_type>
besnet_status besnet_prelu(
                const uint8_t *input,
                uint8_t *output,
                const besnet_prelu_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in = (const int8_t *)input;
        int8_t *p_out = (int8_t *)output;

        for (int32_t i = 0; i < params->block_size; i++) {
            int32_t input_value = params->input_offset + p_in[i];
            int32_t output_value;
            if (input_value >= 0) {
                output_value = besnet_requantize_core_s8(input_value,
                        params->output_mult_1, params->output_shift_1);
            } else {
                output_value = besnet_requantize_core_s8(input_value,
                        params->output_mult_2, params->output_shift_2);
            }
            output_value += params->output_offset;
            output_value = MAX(output_value, params->activation_min);
            output_value = MIN(output_value, params->activation_max);
            p_out[i] = (int8_t)output_value;
        }
        return BESNET_STATUS_OK;

    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in = (const int16_t *)input;
        int16_t *p_out = (int16_t *)output;

        for (int32_t i = 0; i < params->block_size; i++) {
            int32_t input_value = params->input_offset + p_in[i];
            int32_t output_value;
            if (input_value >= 0) {
                output_value = besnet_requantize_core_s16(input_value,
                        params->output_mult_1, params->output_shift_1);
            } else {
                output_value = besnet_requantize_core_s16(input_value,
                        params->output_mult_2, params->output_shift_2);
            }
            output_value += params->output_offset;
            output_value = MAX(output_value, params->activation_min);
            output_value = MIN(output_value, params->activation_max);
            p_out[i] = (int16_t)output_value;
        }
        return BESNET_STATUS_OK;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
