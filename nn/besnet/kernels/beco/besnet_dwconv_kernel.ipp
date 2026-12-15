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

// Input/Output: NCHW
// Weight:       CHW
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_dwconv2d(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_conv_params *params)
{
    if constexpr (quant_type != BESNET_QUANT_PER_CHANNEL) {
        return BESNET_STATUS_ERROR;
    }

    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_dims input_dims = { params->batch, params->input_h, params->input_w, params->input_ch };
    cmsis_nn_dims filter_dims = { 1, params->kernel_h, params->kernel_w, 1 };
    cmsis_nn_dims bias_dims = { 1, 1, 1, params->output_ch };
    cmsis_nn_dims output_dims = { params->batch, params->output_h, params->output_w, params->output_ch };

    ctx.buf = params->buffer;
    conv_params.padding.w = params->pad_w;
    conv_params.padding.h = params->pad_h;
    conv_params.stride.w = params->stride_w;
    conv_params.stride.h = params->stride_h;
    conv_params.dilation.w = params->dilation_w;
    conv_params.dilation.h = params->dilation_h;
    conv_params.ch_mult = 1;
    conv_params.input_offset = params->input_offset;
    conv_params.output_offset = params->output_offset;
    conv_params.activation.min = params->activation_min;
    conv_params.activation.max = params->activation_max;
    cmsis_nn_per_channel_quant_params quant_params = { (int32_t *)params->multiplier,
                                                       (int32_t *)params->shift };

    if constexpr (data_type == BESNET_DATA_S8) {
        BECO_INIT();
        arm_cmsis_nn_status res = beco_depthwise_conv_wrapper_s8(
            &ctx,
            &conv_params,
            &quant_params,
            &input_dims,
            (const int8_t *)input,
            &filter_dims,
            (const int8_t *)weight,
            &bias_dims,
            (const int32_t *)bias,
            &output_dims,
            (int8_t *)output);
        BECO_EXIT(0);
        return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    } else if constexpr (data_type == BESNET_DATA_S16) {
        BECO_INIT();
        arm_cmsis_nn_status res = beco_depthwise_conv_wrapper_s16(
            &ctx,
            &conv_params,
            &quant_params,
            &input_dims,
            (const int16_t *)input,
            &filter_dims,
            (const int8_t *)weight,
            &bias_dims,
            (const int32_t *)bias,
            &output_dims,
            (int16_t *)output);
        BECO_EXIT(0);
        return (res == ARM_CMSIS_NN_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    } else {
        return BESNET_STATUS_ERROR;
    }
}

}  // namespace kernel
}  // namespace besnet
