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

#include "arm_nnfunctions.h"

namespace besnet {
namespace kernel {

template <besnet_data_type data_type>
besnet_status besnet_elementwise_mul(
                const uint8_t *input1,
                const uint8_t *input2,
                uint8_t *output,
                const besnet_mul_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in1 = (const int8_t *)input1;
        const int8_t *p_in2 = (const int8_t *)input2;
        int8_t *p_out = (int8_t *)output;

        arm_cmsis_nn_status res = arm_elementwise_mul_s8(
            p_in1, p_in2,
            params->input1_offset, params->input2_offset,
            p_out,
            params->output_offset, params->output_mult, params->output_shift,
            params->activation_min, params->activation_max,
            params->block_size);
        return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;

    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in1 = (const int16_t *)input1;
        const int16_t *p_in2 = (const int16_t *)input2;
        int16_t *p_out = (int16_t *)output;

        arm_cmsis_nn_status res = arm_elementwise_mul_s16(
            p_in1, p_in2,
            params->input1_offset, params->input2_offset,
            p_out,
            params->output_offset, params->output_mult, params->output_shift,
            params->activation_min, params->activation_max,
            params->block_size);
        return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
