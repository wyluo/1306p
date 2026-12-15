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
#include "arm_nnfunctions_ext.h"

namespace besnet {
namespace kernel {

// Input/Output: NxC
// Weight:       s8/s16 -> CinxCout
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_fully_connected(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_fc_params *params)
{
    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_dims input_dims = { params->batch, 1, 1, params->input_cols };
    cmsis_nn_dims filter_dims = { params->input_cols, 1, 1, params->output_cols };
    cmsis_nn_dims bias_dims = { 1, 1, 1, params->output_cols };
    cmsis_nn_dims output_dims = { params->batch, 1, 1, params->output_cols };

    ctx.buf = params->buffer;
    fc_params.input_offset = params->input_offset;
    fc_params.filter_offset = 0;
    fc_params.output_offset = params->output_offset;
    fc_params.activation.min = params->activation_min;
    fc_params.activation.max = params->activation_max;

    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in = (const int8_t *)input;
        const int8_t *p_wt = (const int8_t *)weight;
        const int32_t *p_bias = (const int32_t *)bias;
        int8_t *p_out = (int8_t *)output;

        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            cmsis_nn_per_tensor_quant_params quant_params = { params->multiplier[0], params->shift[0] };
            BECO_INIT();
            arm_cmsis_nn_status res = ARM_CMSIS_NN_ARG_ERROR;
            for (int i = 0; i < params->batch; i++) {
                res = beco_fully_connected_s8(
                    &ctx, &fc_params, &quant_params, &input_dims, &p_in[i*params->input_cols],
                    &filter_dims, p_wt, &bias_dims, p_bias, &output_dims, &p_out[i*params->output_cols]);
            }
            BECO_EXIT(0);
            return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        } else {
            cmsis_nn_per_channel_quant_params quant_params = { (int32_t *)params->multiplier, (int32_t *)params->shift };
            BECO_INIT();
            arm_cmsis_nn_status res = ARM_CMSIS_NN_ARG_ERROR;
            for (int i = 0; i < params->batch; i++) {
                res = beco_fully_connected_s8_pc(
                    &ctx, &fc_params, &quant_params, &input_dims, &p_in[i*params->input_cols],
                    &filter_dims, p_wt, &bias_dims, p_bias, &output_dims, &p_out[i*params->output_cols]);
            }
            BECO_EXIT(0);
            return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        }
    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in = (const int16_t *)input;
        const int8_t *p_wt = (const int8_t *)weight;
        const int32_t *p_bias = (const int32_t *)bias;
        int16_t *p_out = (int16_t *)output;

        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            cmsis_nn_per_tensor_quant_params quant_params = { params->multiplier[0], params->shift[0] };
            BECO_INIT();
            arm_cmsis_nn_status res = ARM_CMSIS_NN_ARG_ERROR;
            for (int i = 0; i < params->batch; i++) {
                res = beco_fully_connected_s16(
                    &ctx, &fc_params, &quant_params, &input_dims, &p_in[i*params->input_cols],
                    &filter_dims, p_wt, &bias_dims, p_bias, &output_dims, &p_out[i*params->output_cols]);
            }
            BECO_EXIT(0);
            return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        } else {
            cmsis_nn_per_channel_quant_params quant_params = { (int32_t *)params->multiplier, (int32_t *)params->shift };
            BECO_INIT();
            arm_cmsis_nn_status res = ARM_CMSIS_NN_ARG_ERROR;
            for (int i = 0; i < params->batch; i++) {
                res = beco_fully_connected_s16_pc(
                    &ctx, &fc_params, &quant_params, &input_dims, &p_in[i*params->input_cols],
                    &filter_dims, p_wt, &bias_dims, p_bias, &output_dims, &p_out[i*params->output_cols]);
            }
            BECO_EXIT(0);
            return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        }
    } else if constexpr (data_type == BESNET_DATA_S16S16) {
        const int16_t *p_in = (const int16_t *)input;
        const int16_t *p_wt = (const int16_t *)weight;
        const int64_t *p_bias = (const int64_t *)bias;
        int16_t *p_out = (int16_t *)output;

        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            cmsis_nn_per_tensor_quant_params quant_params = { params->multiplier[0], params->shift[0] };
            arm_cmsis_nn_status res = arm_fully_connected_ext_s16s16(
                &ctx, &fc_params, &quant_params, &input_dims, p_in, &filter_dims, p_wt,
                &bias_dims, p_bias, &output_dims, p_out);
            return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        } else {
            return BESNET_STATUS_ERROR;
        }
    } else {
        return BESNET_STATUS_ERROR;
    }
}

}  // namespace kernel
}  // namespace besnet
