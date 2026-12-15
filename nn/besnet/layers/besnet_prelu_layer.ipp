/***************************************************************************
 *
 * Copyright 2015-2026 BES.
 * All rights reserved. All unpublished rights reserved.
 *
 * No part of this work is governed by a license granted by BES.
 * This work contains confidential and proprietary information of
 * BES. which is protected by copyright, trade secret,
 * trademark and other intellectual property rights.
 *
 ****************************************************************************/

#include "besnet_prelu_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
BesnetPReLULayer<data_type>::BesnetPReLULayer(
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    m_data_len = data_params.input_dims.n * data_params.input_dims.h *
                 data_params.input_dims.w * data_params.input_dims.c;

    uint32_t num_param = 2;
    // multiplier and shift for positive branch and negative branch
    m_multiplier = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_shift = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    // zp for input, output
    num_param = 2;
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
BesnetPReLULayer<data_type>::~BesnetPReLULayer() {}

template <besnet_data_type data_type>
besnet_status BesnetPReLULayer<data_type>::forward(besnet_state *state)
{
    (void)state;

    besnet::kernel::besnet_prelu_params params = {
        .block_size = m_data_len,
        .input_offset = -m_zero_point[0],
        .output_offset = m_zero_point[1],
        .output_mult_1 = m_multiplier[0],
        .output_shift_1 = m_shift[0],
        .output_mult_2 = m_multiplier[1],
        .output_shift_2 = m_shift[1],
        .activation_min = m_activation_min,
        .activation_max = m_activation_max,
    };
    return besnet::kernel::besnet_prelu<data_type>(
            m_input,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
