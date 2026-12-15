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

#ifndef __BESNET_DWCONV_LAYER_HPP__
#define __BESNET_DWCONV_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type, besnet_quant_type quant_type>
class BesnetDWConvLayer : public BesnetBaseLayer {
public:
    BesnetDWConvLayer(const besnet_conv_attrs &attrs,
                      const besnet_data_params &data_params,
                      unsigned char **weight_data,
                      unsigned char **quant_data);

    ~BesnetDWConvLayer();

    virtual besnet_status forward(besnet_state *state) override;

private:
    bool                    m_is_history;
    besnet_conv_attrs       m_attrs;
    besnet_nn_dims          m_input_dims;
    besnet_nn_dims          m_output_dims;
    int32_t                 m_data_bytes;

    const uint8_t           *m_weight;
    const uint8_t           *m_bias;
    const int32_t           *m_multiplier;
    const int32_t           *m_shift;

    int32_t                 m_input_offset;
    int32_t                 m_output_offset;
    int32_t                 m_activation_min;
    int32_t                 m_activation_max;

    uint8_t                 *m_input;
    uint8_t                 *m_output;
    uint8_t                 *m_history;
    uint8_t                 *m_ctx_buffer;
};

}  // namespace layer
}  // namespace besnet

#include "besnet_dwconv_layer.ipp"

#endif  // __BESNET_DWCONV_LAYER_HPP__
