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

#ifndef __BESNET_TRANSPOSE2D_LAYER_HPP__
#define __BESNET_TRANSPOSE2D_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet {
namespace layer {

template <besnet_data_type data_type>
class BesnetTranspose2dLayer : public BesnetBaseLayer {
public:
    BesnetTranspose2dLayer(const int32_t rows,
                           const int32_t cols,
                           const besnet_data_params &data_params,
                           unsigned char **weight_data,
                           unsigned char **quant_data);

    ~BesnetTranspose2dLayer();

    virtual besnet_status forward(besnet_state *state) override;

private:
    int32_t                 m_rows;
    int32_t                 m_cols;

    uint8_t                 *m_input;
    uint8_t                 *m_output;
};

}  // namespace layer
}  // namespace besnet

#include "besnet_transpose2d_layer.ipp"

#endif  // __BESNET_TRANSPOSE2D_LAYER_HPP__
