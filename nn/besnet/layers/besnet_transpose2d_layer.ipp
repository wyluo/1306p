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

#include "besnet_transpose2d_kernel.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
BesnetTranspose2dLayer<data_type>::BesnetTranspose2dLayer(
                        const int32_t rows,
                        const int32_t cols,
                        const besnet_data_params &data_params,
                        unsigned char **weight_data,
                        unsigned char **quant_data)
{
    (void)weight_data;
    (void)quant_data;
    m_rows = rows;
    m_cols = cols;

    m_input = (uint8_t *)data_params.input;
    m_output = data_params.output;
}

template <besnet_data_type data_type>
BesnetTranspose2dLayer<data_type>::~BesnetTranspose2dLayer() {}

template <besnet_data_type data_type>
besnet_status BesnetTranspose2dLayer<data_type>::forward(besnet_state *state)
{
    (void)state;

    besnet::kernel::besnet_transpose2d_params params = {
        .rows = m_rows,
        .cols = m_cols,
    };
    return besnet::kernel::besnet_transpose2d<data_type>(
            m_input,
            m_output,
            &params);
}

}  // namespace layer
}  // namespace besnet
