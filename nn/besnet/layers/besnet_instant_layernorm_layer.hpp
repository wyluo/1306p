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

#ifndef __BESNET_INSTANT_LAYERNORM_LAYER_HPP__
#define __BESNET_INSTANT_LAYERNORM_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
class BesnetInstantLayerNormLayer : public BesnetBaseLayer {
public:
    BesnetInstantLayerNormLayer(const int32_t norm_mode,
                                const int32_t dim1,
                                const int32_t dim2,
                                const besnet_data_params &data_params,
                                unsigned char **weight_data,
                                unsigned char **quant_data);

    ~BesnetInstantLayerNormLayer();

    virtual besnet_status forward(besnet_state *state) override;

private:
    int32_t                 m_data_len;
    int32_t                 m_dim1;
    int32_t                 m_dim2;
    int32_t                 m_norm_mode;

    const float             *m_scale;
    const int32_t           *m_zero_point;

    int32_t                 m_activation_min;
    int32_t                 m_activation_max;

    const float             *m_weight;
    const float             *m_bias;
    uint8_t                 *m_input;
    uint8_t                 *m_output;
};

}  // namespace layer
}  // namespace besnet

#include "besnet_instant_layernorm_layer.ipp"

#endif  // __BESNET_INSTANT_LAYERNORM_LAYER_HPP__
