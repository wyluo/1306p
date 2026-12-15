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

template <besnet_data_type data_type>
besnet_status besnet_elementwise_add(
                const uint8_t *input1,
                const uint8_t *input2,
                uint8_t *output,
                const besnet_add_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in1 = (const int8_t *)input1;
        const int8_t *p_in2 = (const int8_t *)input2;
        int8_t *p_out = (int8_t *)output;

        for (int32_t i = 0; i < params->block_size; i++) {
            int32_t in1 = (p_in1[i] + params->input1_offset) << params->left_shift;
            int32_t in2 = (p_in2[i] + params->input2_offset) << params->left_shift;

            in1 = besnet_requantize_core_s8(in1, params->input1_mult, params->input1_shift);
            in2 = besnet_requantize_core_s8(in2, params->input2_mult, params->input2_shift);

            int32_t sum = in1 + in2;
            sum = besnet_requantize_core_s8(sum, params->output_mult, params->output_shift);
            sum += params->output_offset;
            sum = MAX(sum, params->activation_min);
            sum = MIN(sum, params->activation_max);
            p_out[i] = (int8_t)sum;
        }
        return BESNET_STATUS_OK;

    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in1 = (const int16_t *)input1;
        const int16_t *p_in2 = (const int16_t *)input2;
        int16_t *p_out = (int16_t *)output;

        for (int32_t i = 0; i < params->block_size; i++) {
            int32_t in1 = (int32_t)p_in1[i] << params->left_shift;
            int32_t in2 = (int32_t)p_in2[i] << params->left_shift;

            in1 = besnet_requantize_core_s16(in1, params->input1_mult, params->input1_shift);
            in2 = besnet_requantize_core_s16(in2, params->input2_mult, params->input2_shift);

            int32_t sum = in1 + in2;
            sum = besnet_requantize_core_s16(sum, params->output_mult, params->output_shift);
            sum = MAX(sum, params->activation_min);
            sum = MIN(sum, params->activation_max);
            p_out[i] = (int16_t)sum;
        }
        return BESNET_STATUS_OK;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
