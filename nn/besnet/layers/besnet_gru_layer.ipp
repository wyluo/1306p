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

#include "besnet_gru_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type, besnet_quant_type quant_type>
BesnetGRULayer<data_type, quant_type>::BesnetGRULayer(
                        const besnet_gru_attrs &attrs,
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    m_attrs = attrs;

    // dims from attrs: num_times, num_batches, num_inputs, num_outputs, num_layers
    m_input_dims = data_params.input_dims;
    m_output_dims = data_params.output_dims;

    const int32_t num_layers = attrs.num_layers;
    const int32_t num_batches = attrs.num_batches;
    const int32_t num_inputs = attrs.num_inputs;
    const int32_t num_outputs = attrs.num_outputs;
    const int32_t num_gates = 3 * num_outputs;

    uint32_t num_param = 0;
    // input_weights_0, input_weights_n, recurrent_weight
    m_input_weights_0 = (const uint8_t *)(*weight_data);
    *weight_data += num_gates * num_inputs * sizeof(int8_t);
    if (num_layers > 1) {
        m_input_weights_n = (const uint8_t *)(*weight_data);
        *weight_data += (num_layers - 1) * num_gates * num_outputs * sizeof(int8_t);
    } else {
        m_input_weights_n = nullptr;
    }
    m_recurrent_weight = (const uint8_t *)(*weight_data);
    *weight_data += num_layers * num_gates * num_outputs * sizeof(int8_t);

    // input_bias, recurrent_bias
    if (attrs.is_bias) {
        m_input_bias = (const uint8_t *)(*weight_data);
        *weight_data += num_layers * num_gates * sizeof(int64_t);
        m_recurrent_bias = (const uint8_t *)(*weight_data);
        *weight_data += num_layers * num_gates * sizeof(int64_t);
    } else {
        m_input_bias = nullptr;
        m_recurrent_bias = nullptr;
    }

    // multiplier and shift
    num_param = (quant_type == BESNET_QUANT_PER_TENSOR) ? num_layers : num_layers * num_gates;
    m_input_multiplier = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_input_shift = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_recurrent_multiplier = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_recurrent_shift = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);

    m_input = (const uint8_t *)data_params.input;
    m_output = (uint8_t *)data_params.output;
    m_hidden_state = (uint8_t *)(*data_params.history);
    *data_params.history += num_layers * num_batches * num_outputs * sizeof(int16_t);
    m_scratch_buffers = (uint8_t *)data_params.buffer;
}

template <besnet_data_type data_type, besnet_quant_type quant_type>
BesnetGRULayer<data_type, quant_type>::~BesnetGRULayer() {}

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status BesnetGRULayer<data_type, quant_type>::forward(besnet_state *state)
{
    if (m_attrs.reset_state) {
        memset(m_hidden_state, 0, m_attrs.num_layers * m_attrs.num_batches * m_attrs.num_outputs * sizeof(int16_t));
    }

    besnet::kernel::besnet_gru_params params = {
        .num_times = m_attrs.num_times,
        .num_batches = m_attrs.num_batches,
        .num_inputs = m_attrs.num_inputs,
        .num_outputs = m_attrs.num_outputs,
        .num_layers = m_attrs.num_layers,
        .input_weights_0 = m_input_weights_0,
        .input_weights_n = m_input_weights_n,
        .recurrent_weight = m_recurrent_weight,
        .input_bias = m_input_bias,
        .recurrent_bias = m_recurrent_bias,
        .input_multiplier = m_input_multiplier,
        .input_shift = m_input_shift,
        .recurrent_multiplier = m_recurrent_multiplier,
        .recurrent_shift = m_recurrent_shift,
        .scratch_buffers = m_scratch_buffers,
    };
    return besnet::kernel::besnet_gru<data_type, quant_type>(
            m_input,
            m_hidden_state,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
