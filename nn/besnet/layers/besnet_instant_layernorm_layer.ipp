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

#include "besnet_instant_layernorm_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
BesnetInstantLayerNormLayer<data_type>::BesnetInstantLayerNormLayer(
                        const int32_t norm_mode,
                        const int32_t dim1,
                        const int32_t dim2,
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    m_norm_mode = norm_mode;
    m_dim1 = dim1;
    m_dim2 = dim2;
    m_data_len = data_params.input_dims.n * data_params.input_dims.h *
                 data_params.input_dims.w * data_params.input_dims.c;

    // weight and bias, float
    uint32_t num_param = (m_norm_mode == 0) ?
                         (m_dim1 * m_dim2) : m_dim2;
    m_weight = (const float *)(*weight_data);
    *weight_data += num_param * sizeof(float);
    m_bias = (const float *)(*weight_data);
    *weight_data += num_param * sizeof(float);

    // scale and zp for input and output
    num_param = 2;
    m_scale = (const float *)(*quant_data);
    *quant_data += num_param * sizeof(float);
    m_zero_point = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);

    // activation_min and activation_max
    if (data_type == BESNET_DATA_S8) {
        m_activation_max = 127;
        m_activation_min = -128;
    } else {
        m_activation_max = 32767;
        m_activation_min = -32768;
    }

    m_input = (uint8_t *)data_params.input;
    m_output = data_params.output;
}

template <besnet_data_type data_type>
BesnetInstantLayerNormLayer<data_type>::~BesnetInstantLayerNormLayer() {}

template <besnet_data_type data_type>
besnet_status BesnetInstantLayerNormLayer<data_type>::forward(besnet_state *state)
{
    (void)state;

    besnet::kernel::besnet_instant_layernorm_params params = {
        .data_len = m_data_len,
        .dim1 = m_dim1,
        .dim2 = m_dim2,
        .norm_mode = m_norm_mode,
        .input_scale = m_scale[0],
        .output_scale = m_scale[1],
        .input_offset = -m_zero_point[0],
        .output_offset = m_zero_point[1],
        .activation_min = m_activation_min,
        .activation_max = m_activation_max,
        .eps = 1e-8f,
    };
    return besnet::kernel::besnet_instant_layernorm<data_type>(
            m_input,
            m_weight,
            m_bias,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
