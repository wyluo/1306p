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

#include "besnet_conv_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type, besnet_quant_type quant_type>
BesnetConvLayer<data_type, quant_type>::BesnetConvLayer(
                        const besnet_conv_attrs &attrs,
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    m_attrs = attrs;
    m_is_history = (data_params.history != NULL);

    m_input_dims = data_params.input_dims;
    m_output_dims = data_params.output_dims;

    const int32_t input_ch = m_input_dims.c;
    const int32_t output_ch = m_output_dims.c;
    const int32_t in_ch_per_group = input_ch / attrs.groups;

    uint32_t num_param = 0;
    // weight and bias
    m_weight = (const uint8_t *)(*weight_data);
    num_param = output_ch * attrs.kernel_h * attrs.kernel_w * in_ch_per_group;
    *weight_data += num_param * sizeof(int8_t);

    if (attrs.is_bias) {
        m_bias = (const uint8_t *)(*weight_data);
        num_param = output_ch;
        if (data_type == BESNET_DATA_S8) {
            *weight_data += num_param * sizeof(int32_t);
        } else {
            *weight_data += num_param * sizeof(int64_t);
        }
    } else {
        m_bias = nullptr;
    }

    // multiplier and shift
    if (quant_type == BESNET_QUANT_PER_TENSOR) {
        num_param = 1;
    } else {
        num_param = output_ch;
    }
    m_multiplier = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_shift = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);

    // input_offset and output_offset
    if (data_type == BESNET_DATA_S8) {
        int32_t *data_offset = (int32_t *)(*quant_data);
        m_input_offset = -data_offset[0];
        m_output_offset = data_offset[1];
        *quant_data += 2 * sizeof(int32_t);
    } else {
        m_input_offset = 0;
        m_output_offset = 0;
    }

    // activation_min and activation_max
    if (data_type == BESNET_DATA_S8) {
        m_activation_max = 127;
        m_activation_min = attrs.is_relu ? m_output_offset : -128;
    } else {
        m_activation_max = 32767;
        m_activation_min = attrs.is_relu ? 0 : -32768;
    }

    m_data_bytes = (data_type == BESNET_DATA_S8) ? sizeof(int8_t) : sizeof(int16_t);
    m_input = (uint8_t *)data_params.input;
    m_output = data_params.output;
    if (m_is_history) {
        m_history = *data_params.history;
        *data_params.history += (m_input_dims.h - m_output_dims.h) *
                                m_input_dims.w * m_input_dims.c * m_data_bytes;
    }
    m_ctx_buffer = data_params.buffer;
}

template <besnet_data_type data_type, besnet_quant_type quant_type>
BesnetConvLayer<data_type, quant_type>::~BesnetConvLayer() {}

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status BesnetConvLayer<data_type, quant_type>::forward(besnet_state *state)
{
    if (m_is_history) {
        // update history
        int history_data_len = (m_input_dims.h - m_output_dims.h) *
                               m_input_dims.w * m_input_dims.c * m_data_bytes;
        int cur_input_len = m_output_dims.h * m_input_dims.w * m_input_dims.c * m_data_bytes;
        int history_update_len = history_data_len - cur_input_len;
        memcpy(m_input, m_history, history_data_len);
        memcpy(m_input + history_data_len, m_output, cur_input_len);
        memmove(m_history, m_history+cur_input_len, history_update_len);
        memcpy(m_history + history_update_len, m_output, cur_input_len);
    }

    besnet::kernel::besnet_conv_params params = {
        .batch = m_input_dims.n,
        .input_ch = m_input_dims.c,
        .input_h = m_input_dims.h,
        .input_w = m_input_dims.w,
        .output_ch = m_output_dims.c,
        .output_h = m_output_dims.h,
        .output_w = m_output_dims.w,
        .kernel_h = m_attrs.kernel_h,
        .kernel_w = m_attrs.kernel_w,
        .groups = m_attrs.groups,
        .stride_h = m_attrs.stride_h,
        .stride_w = m_attrs.stride_w,
        .pad_h = m_attrs.pad_h,
        .pad_w = m_attrs.pad_w,
        .dilation_h = m_attrs.dilation_h,
        .dilation_w = m_attrs.dilation_w,
        .input_offset = m_input_offset,
        .output_offset = m_output_offset,
        .multiplier = m_multiplier,
        .shift = m_shift,
        .activation_min = m_activation_min,
        .activation_max = m_activation_max,
        .buffer = m_ctx_buffer,
    };
    return besnet::kernel::besnet_conv2d<data_type, quant_type>(
            m_input,
            m_weight,
            m_bias,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
