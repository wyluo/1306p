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

#ifndef __BESNET_GRU_LAYER_HPP__
#define __BESNET_GRU_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type, besnet_quant_type quant_type>
class BesnetGRULayer : public BesnetBaseLayer {
public:
    BesnetGRULayer(const besnet_gru_attrs &attrs,
                   const besnet_data_params &data_params,
                   unsigned char **weight_data,
                   unsigned char **quant_data);

    ~BesnetGRULayer();

    virtual besnet_status forward(besnet_state *state) override;

private:
    besnet_gru_attrs        m_attrs;
    besnet_nn_dims          m_input_dims;
    besnet_nn_dims          m_output_dims;

    const uint8_t           *m_input_weights_0;
    const uint8_t           *m_input_weights_n;
    const uint8_t           *m_recurrent_weight;
    const uint8_t           *m_input_bias;
    const uint8_t           *m_recurrent_bias;
    const int32_t           *m_input_multiplier;
    const int32_t           *m_input_shift;
    const int32_t           *m_recurrent_multiplier;
    const int32_t           *m_recurrent_shift;

    const uint8_t           *m_input;
    uint8_t                 *m_output;
    uint8_t                 *m_hidden_state;
    uint8_t                 *m_scratch_buffers;
};

}  // namespace layer
}  // namespace besnet

#include "besnet_gru_layer.ipp"

#endif  // __BESNET_GRU_LAYER_HPP__
