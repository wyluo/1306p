/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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

namespace besnet
{
class BesnetDWConvLayer : public BesnetBaseLayer
{
public:
    BesnetDWConvLayer(const uint16_t &kernel_x,
                      const uint16_t &kernel_y,
                      const uint16_t &kernel_ich,
                      const uint16_t &kernel_och,
                      const uint16_t &stride_x,
                      const uint16_t &stride_y,
                      const uint16_t &dilation_x,
                      const uint16_t &dilation_y,
                      const uint16_t &padding_x,
                      const uint16_t &padding_y,
                      const bool &is_bias,
                      const bool &is_relu,
                      const uint8_t **network_weights,
                      const uint8_t **quant_data,
                      void *ctx_buffer);
    BesnetDWConvLayer();
    ~BesnetDWConvLayer();

    void create(BesnetDataParams *data_params);

    void forward(NetworkState *netState);


private:

    uint16_t        m_kernel_x;
    uint16_t        m_kernel_y;
    uint16_t        m_kernel_ich;
    uint16_t        m_kernel_och;
    uint16_t        m_stride_x;
    uint16_t        m_stride_y;
    uint16_t        m_dilation_x;
    uint16_t        m_dilation_y;
    uint16_t        m_padding_x;
    uint16_t        m_padding_y;

    int8_t*         m_weight;
    int32_t*        m_bias;
    int64_t*        m_bias64;

    int32_t         m_input_zp;
    int32_t         m_output_zp;
    int32_t*        m_multiplier;
    int32_t*        m_shift;

    io_data_type*   m_input;
    io_data_type*   m_output;

    io_data_type*   m_history_data;
    uint16_t        m_history_data_len;

    cmsis_nn_context m_ctx;
    cmsis_nn_dw_conv_params m_conv_params;
    cmsis_nn_per_channel_quant_params m_quant_params;
    cmsis_nn_dims m_input_dims;
    cmsis_nn_dims m_filter_dims;
    cmsis_nn_dims m_bias_dims;
    cmsis_nn_dims m_output_dims;

};

}

#endif
