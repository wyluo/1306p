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

#include "besnet_fc_layer.hpp"
#include "arm_nnfunctions.h"
#include "beco_nn/beco_nnfunctions.h"

namespace besnet {

BesnetFCLayer::BesnetFCLayer(const uint16_t &batch_dim,
                             const uint16_t &input_dim,
                             const uint16_t &output_dim,
                             const bool &is_bias,
                             const bool &is_relu,
                             const bool &copy_to_history,
                             const uint8_t **network_weights,
                             const uint8_t **quant_data,
                             void *ctx_buffer)
{
    m_batch_dim = batch_dim;
    m_input_dim = input_dim;
    m_output_dim = output_dim;
    m_copy_to_history = copy_to_history;

    uint32_t num_param = 0;
    // fc weight and bias
    m_weight = (int8_t*)(*network_weights);
    num_param = input_dim * output_dim * sizeof(int8_t);
#if defined(DATA_TYPE_S4)
    *network_weights += num_param / 2;
#else
    *network_weights += num_param;
#endif

    if (is_bias) {
        m_bias = (int32_t*)(*network_weights);
        num_param = output_dim * sizeof(int32_t);
        *network_weights += num_param;
    } else {
        m_bias = nullptr;
    }

    // quant data
    m_multiplier = (int32_t*)(*quant_data);
    num_param = 1 * sizeof(int32_t);
    *quant_data += num_param;

    m_shift = (int32_t*)(*quant_data);
    num_param = 1 * sizeof(int32_t);
    *quant_data += num_param;

#if !defined(DATA_TYPE_S16)
    // input_zp, output_zp
    int32_t *zp = (int32_t*)(*quant_data);
    m_input_zp = -zp[0];
    m_output_zp = zp[1];
    num_param = 2 * sizeof(int32_t);
    *quant_data += num_param;
#else
    m_input_zp = 0;
    m_output_zp = 0;
#endif

    // init fc params
    m_filter_dims.n = m_input_dim;
    m_filter_dims.c = m_output_dim;
    m_fc_params.input_offset = m_input_zp;
    m_fc_params.filter_offset = 0;
    m_fc_params.output_offset = m_output_zp;
#if defined(DATA_TYPE_S16)
    if (is_relu) {
        m_fc_params.activation.min = 0;
    } else {
        m_fc_params.activation.min = NN_Q15_MIN;
    }
    m_fc_params.activation.max = NN_Q15_MAX;
#else
    if (is_relu) {
        m_fc_params.activation.min = m_output_zp;
    } else {
        m_fc_params.activation.min = NN_Q7_MIN;
    }
    m_fc_params.activation.max = NN_Q7_MAX;
#endif

    m_quant_params.multiplier = *m_multiplier;
    m_quant_params.shift = *m_shift;
    m_ctx.buf = ctx_buffer;
}

BesnetFCLayer::BesnetFCLayer() {}

BesnetFCLayer::~BesnetFCLayer() {}

void BesnetFCLayer::create(BesnetDataParams *data_params)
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
    if (m_copy_to_history) {
        m_history_data_len = (m_input_dims.w - m_output_dims.w) * m_input_dims.c;
        m_history_data = *data_params->history_buffer;
        *data_params->history_buffer += m_history_data_len;
    }
}

void BesnetFCLayer::forward(NetworkState *netState)
{
    if (m_copy_to_history) {
        // update history data
        uint16_t cur_input_len = m_output_dims.w * m_input_dims.c;
        uint16_t history_update_len = m_history_data_len - cur_input_len;
        memcpy(m_input, m_history_data, m_history_data_len*sizeof(io_data_type));
        memcpy(m_input + m_history_data_len, m_output, cur_input_len*sizeof(io_data_type));
        memmove(m_history_data, m_history_data+cur_input_len, history_update_len*sizeof(io_data_type));
        memcpy(m_history_data+history_update_len, m_output, cur_input_len*sizeof(io_data_type));
    }

#if defined(DATA_TYPE_S8)
#if defined(ARM_MATH_MVEI)
        int32_t *buf = (int32_t *)m_ctx.buf;
        arm_vector_sum_s8(buf,
                          m_filter_dims.n,
                          m_filter_dims.c,
                          m_weight,
                          m_fc_params.input_offset,
                          m_fc_params.filter_offset,
                          m_bias);
#endif
#endif

    for (int i = 0; i < m_batch_dim; i++) {
#if defined(DATA_TYPE_S16)
        beco_fully_connected_s16(
                &m_ctx, &m_fc_params, &m_quant_params, &m_input_dims,
                (int16_t*)m_input + i*m_input_dim, &m_filter_dims, m_weight,
                &m_bias_dims, m_bias, &m_output_dims, (int16_t*)m_output + i*m_output_dim);
#elif defined(DATA_TYPE_S8)
        arm_fully_connected_s8(
                &m_ctx, &m_fc_params, &m_quant_params, &m_input_dims,
                (int8_t*)m_input + i*m_input_dim, &m_filter_dims, m_weight,
                &m_bias_dims, m_bias, &m_output_dims, (int8_t*)m_output + i*m_output_dim);
#else
        arm_fully_connected_s4(
                &m_ctx, &m_fc_params, &m_quant_params, &m_input_dims,
                (int8_t*)m_input + i*m_input_dim, &m_filter_dims, m_weight,
                &m_bias_dims, m_bias, &m_output_dims, (int8_t*)m_output + i*m_output_dim);
#endif
    }
}

}
