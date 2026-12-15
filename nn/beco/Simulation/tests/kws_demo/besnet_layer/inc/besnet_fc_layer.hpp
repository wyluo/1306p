/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#ifndef __BESNET_FC_LAYER_HPP__
#define __BESNET_FC_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet
{
class BesnetFCLayer : public BesnetBaseLayer
{
public:
    BesnetFCLayer(const uint16_t &batch_dim,
                        const uint16_t &input_dim,
                        const uint16_t &output_dim,
                        const bool &is_bias,
                        const bool &is_relu,
                        const bool &copy_to_history,
                        const uint8_t **network_weights,
                        const uint8_t **quant_data,
                        void *ctx_buffer);
    BesnetFCLayer();
    ~BesnetFCLayer();

    void create(BesnetDataParams *data_params);

    void forward(NetworkState *netState);

private:
    uint16_t        m_batch_dim;
    uint16_t        m_input_dim;
    uint16_t        m_output_dim;
    bool            m_copy_to_history;
    
    int8_t*         m_weight;
    int32_t*        m_bias;

    int32_t         m_input_zp;
    int32_t         m_output_zp;
    int32_t*        m_multiplier;
    int32_t*        m_shift;

    io_data_type*   m_input;
    io_data_type*   m_output;
    io_data_type*   m_history_data;
    uint16_t        m_history_data_len;

    cmsis_nn_context m_ctx;
    cmsis_nn_fc_params m_fc_params;
    cmsis_nn_per_tensor_quant_params m_quant_params;
    cmsis_nn_dims m_input_dims;
    cmsis_nn_dims m_filter_dims;
    cmsis_nn_dims m_bias_dims;
    cmsis_nn_dims m_output_dims;
};

}

#endif
