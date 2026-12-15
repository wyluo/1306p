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

#include "besnet_add_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
BesnetAddLayer<data_type>::BesnetAddLayer(
                        const bool is_relu,
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    (void)weight_data;
    m_data_len = data_params.input_dims.n * data_params.input_dims.h *
                 data_params.input_dims.w * data_params.input_dims.c;

    uint32_t num_param = 3;
    // multiplier, shift and zp for input1, input2 and output
    m_multiplier = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_shift = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);
    m_zero_point = (const int32_t *)(*quant_data);
    *quant_data += num_param * sizeof(int32_t);

    // activation_min and activation_max
    if (data_type == BESNET_DATA_S8) {
        m_activation_max = 127;
        m_activation_min = is_relu ? m_zero_point[2] : -128;
    } else {
        m_activation_max = 32767;
        m_activation_min = is_relu ? 0 : -32768;
    }

    m_input1 = (uint8_t *)data_params.input;
    m_input2 = (uint8_t *)data_params.output;
    m_output = data_params.output;
}

template <besnet_data_type data_type>
BesnetAddLayer<data_type>::~BesnetAddLayer() {}

template <besnet_data_type data_type>
besnet_status BesnetAddLayer<data_type>::forward(besnet_state *state)
{
    (void)state;

    int32_t left_shift = data_type == BESNET_DATA_S8 ? 20 : 15;

    besnet::kernel::besnet_add_params params = {
        .block_size = m_data_len,
        .input1_offset = -m_zero_point[0],
        .input1_mult = m_multiplier[0],
        .input1_shift = m_shift[0],
        .input2_offset = -m_zero_point[1],
        .input2_mult = m_multiplier[1],
        .input2_shift = m_shift[1],
        .left_shift = left_shift,
        .output_offset = m_zero_point[2],
        .output_mult = m_multiplier[2],
        .output_shift = m_shift[2],
        .activation_min = m_activation_min,
        .activation_max = m_activation_max,
    };
    return besnet::kernel::besnet_elementwise_add<data_type>(
            m_input1,
            m_input2,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
