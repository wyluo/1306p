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

#include "besnet_add_layer.hpp"
#include "arm_nnfunctions.h"
#include "dsp/basic_math_functions.h"

namespace besnet {

BesnetAddLayer::BesnetAddLayer(const uint16_t &data_len,
                               const bool &is_relu,
                               const uint8_t **network_weights,
                               const uint8_t **quant_data,
                               void *ctx_buffer)
{
    m_data_len = data_len;
    m_is_relu = is_relu;

    uint32_t num_param = 0;
#if defined(DATA_TYPE_S16)
    add_scale_fract_1 = (int16_t*)(*quant_data);
    num_param = sizeof(int16_t);
    *quant_data += num_param;
    add_scale_fract_2 = (int16_t*)(*quant_data);
    num_param = sizeof(int16_t);
    *quant_data += num_param;
#else
    int32_t *zp = (int32_t *)(*quant_data);
    input1_zp = -zp[0];
    input2_zp = -zp[1];
    output_zp = zp[2];
    num_param = 3 * sizeof(int32_t);
    *quant_data += num_param;

    multiplier = (int32_t *)(*quant_data);
    num_param = 3 * sizeof(int32_t);
    *quant_data += num_param;
    shift = (int32_t *)(*quant_data);
    num_param = 3 * sizeof(int32_t);
    *quant_data += num_param;
#endif
}

BesnetAddLayer::BesnetAddLayer() {}

BesnetAddLayer::~BesnetAddLayer() {}

void BesnetAddLayer::create(BesnetDataParams *data_params)
{
    m_history_data = *data_params->history_buffer - m_data_len;
    m_input_1 = data_params->input_buffer;
    m_input_2 = data_params->output_buffer;
    m_output = data_params->output_buffer;
}

void BesnetAddLayer::forward(NetworkState *netState)
{
    memcpy(m_input_1, m_history_data, m_data_len*sizeof(io_data_type));
#if defined(DATA_TYPE_S16)
    if (*add_scale_fract_1 != 32767) {
        arm_scale_q15((int16_t*)m_input_1, *add_scale_fract_1, 0, (int16_t*)m_input_1, m_data_len);
    }
    if (*add_scale_fract_2 != 32767) {
        arm_scale_q15((int16_t*)m_input_2, *add_scale_fract_2, 0, (int16_t*)m_input_2, m_data_len);
    }
    arm_add_q15((int16_t*)m_input_1, (int16_t*)m_input_2, (int16_t*)m_output, m_data_len);
#else
    arm_elementwise_add_s8(m_input_1, m_input_2, input1_zp, multiplier[0], shift[0],
                           input2_zp, multiplier[1], shift[1], 20, m_output, output_zp,
                           multiplier[2], shift[2], -128, 127, m_data_len);
#endif
}

}
