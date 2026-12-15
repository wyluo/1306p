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

#include "besnet_dwconv_layer.hpp"
#include "arm_nnfunctions.h"
#include "beco_nn/beco_nnfunctions.h"
#include "dsp/matrix_functions.h"

namespace besnet {

BesnetDWConvLayer::BesnetDWConvLayer(const uint16_t &kernel_x,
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
                                     void *ctx_buffer)
{
    m_kernel_x = kernel_x;
    m_kernel_y = kernel_y;
    m_kernel_ich = kernel_ich;
    m_kernel_och = kernel_och;
    m_stride_x = stride_x;
    m_stride_y = stride_y;
    m_dilation_x = dilation_x;
    m_dilation_y = dilation_y;
    m_padding_x = padding_x;
    m_padding_y = padding_y;

    uint32_t num_param = 0;
    // conv weight and bias
    m_weight = (int8_t*)(*network_weights);
    num_param = kernel_ich * kernel_y * kernel_x * sizeof(int8_t);
    *network_weights += num_param;

    if (is_bias) {
        m_bias = (int32_t*)(*network_weights);
        num_param = kernel_och * sizeof(int32_t);
        *network_weights += num_param;
    } else {
        m_bias = nullptr;
    }

    // conv quant data
    m_multiplier = (int32_t*)(*quant_data);
    num_param = kernel_och * sizeof(int32_t);
    *quant_data += num_param;

    m_shift = (int32_t*)(*quant_data);
    num_param = kernel_och * sizeof(int32_t);
    *quant_data += num_param;

    // init conv params
    m_filter_dims.n = 1;
    m_filter_dims.h = kernel_y;
    m_filter_dims.w = kernel_x;
    m_conv_params.padding.h = padding_y;
    m_conv_params.padding.w = padding_x;
    m_conv_params.stride.h = stride_y;
    m_conv_params.stride.w = stride_x;
    m_conv_params.dilation.h = dilation_y;
    m_conv_params.dilation.w = dilation_x;
    m_conv_params.ch_mult = 1;
    m_conv_params.input_offset = 0;
    m_conv_params.output_offset = 0;
    if (is_relu) {
        m_conv_params.activation.min = m_output_zp;
    } else {
        m_conv_params.activation.min = NN_Q15_MIN;
    }
    m_conv_params.activation.max = NN_Q15_MAX;

    m_quant_params.multiplier = m_multiplier;
    m_quant_params.shift = m_shift;
    m_ctx.buf = ctx_buffer;
}

BesnetDWConvLayer::BesnetDWConvLayer() {}

BesnetDWConvLayer::~BesnetDWConvLayer() {}

void BesnetDWConvLayer::create(BesnetDataParams *data_params)
{
    m_input_dims.n = 1;
    m_input_dims.h = data_params->input_dims.h;
    m_input_dims.w = data_params->input_dims.w;
    m_input_dims.c = data_params->input_dims.c;
    m_output_dims.n = 1;
    m_output_dims.h = data_params->output_dims.h;
    m_output_dims.w = data_params->output_dims.w;
    m_output_dims.c = data_params->output_dims.c;
    m_input = data_params->input_buffer;
    m_output = data_params->output_buffer;

    m_history_data_len = (m_input_dims.w - m_output_dims.w) * m_input_dims.c;
    m_history_data = *data_params->history_buffer;
    *data_params->history_buffer += m_history_data_len;
}

void BesnetDWConvLayer::forward(NetworkState *netState)
{
    // update history data
    uint16_t cur_input_len = m_output_dims.w * m_input_dims.c;
    uint16_t history_update_len = m_history_data_len - cur_input_len;
    memcpy(m_input, m_history_data, m_history_data_len*sizeof(io_data_type));
    memcpy(m_input + m_history_data_len, m_output, cur_input_len*sizeof(io_data_type));
    memmove(m_history_data, m_history_data+cur_input_len, history_update_len*sizeof(io_data_type));
    memcpy(m_history_data+history_update_len, m_output, cur_input_len*sizeof(io_data_type));

    // hwc -> chw
    int16_t *transpose_buffer = (int16_t *)netState->buffer;
    arm_matrix_instance_q15 pISrc;
    pISrc.numRows = m_input_dims.h * m_input_dims.w;
    pISrc.numCols = m_input_dims.c;
    pISrc.pData = (int16_t*)m_input;
    arm_matrix_instance_q15 pIDst;
    pIDst.numRows = m_input_dims.c;
    pIDst.numCols = m_input_dims.h * m_input_dims.w;
    pIDst.pData = transpose_buffer;
    arm_mat_trans_q15(&pISrc, &pIDst);

    beco_depthwise_conv_s16(
        &m_ctx, &m_conv_params, &m_quant_params, &m_input_dims, transpose_buffer,
        &m_filter_dims, m_weight, &m_bias_dims, m_bias, &m_output_dims, (int16_t*)m_input);

    // chw -> hwc
    pISrc.numRows = m_output_dims.c;
    pISrc.numCols = m_output_dims.h * m_output_dims.w;
    pISrc.pData = (int16_t*)m_input;
    pIDst.numRows = m_output_dims.h * m_output_dims.w;
    pIDst.numCols = m_output_dims.c;
    pIDst.pData = (int16_t*)m_output;
    arm_mat_trans_q15(&pISrc, &pIDst);
}

}
