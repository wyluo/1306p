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

#include "besnet_kernel_utils.hpp"

namespace besnet {
namespace kernel {

// Input/Output: NxC
// Weight:       CoutxCin
template <typename Ti, typename Tw, typename To, typename T_acc, besnet_data_type data_type>
void besnet_fc_loop(
    const Ti *p_in, const Tw *p_wt, const T_acc *p_bias, To *p_out,
    const besnet_fc_params *params,
    bool is_per_channel)
{
    for (int32_t b = 0; b < params->batch; b++) {
        for (int32_t o = 0; o < params->output_cols; o++) {
            T_acc acc = p_bias ? p_bias[o] : 0;
            for (int32_t i = 0; i < params->input_cols; i++) {
                if constexpr (data_type == BESNET_DATA_S8) {
                    acc += (T_acc)(p_in[b * params->input_cols + i] + params->input_offset)
                           * p_wt[o * params->input_cols + i];
                } else if constexpr (data_type == BESNET_DATA_S16 || data_type == BESNET_DATA_S16S16) {
                    acc += (T_acc)p_in[b * params->input_cols + i]
                           * p_wt[o * params->input_cols + i];
                }
            }
            int32_t mult  = is_per_channel ? params->multiplier[o] : params->multiplier[0];
            int32_t shift = is_per_channel ? params->shift[o] : params->shift[0];
            if constexpr (data_type == BESNET_DATA_S8) {
                p_out[b * params->output_cols + o] = besnet_requantize_s8(
                    acc, mult, shift, params->output_offset,
                    params->activation_min, params->activation_max);
            } else if constexpr (data_type == BESNET_DATA_S16 || data_type == BESNET_DATA_S16S16) {
                p_out[b * params->output_cols + o] = besnet_requantize_s16(
                    acc, mult, shift, params->activation_min, params->activation_max);
            }
        }
    }
}

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_fully_connected(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_fc_params *params)
{
    const bool is_per_channel = (quant_type == BESNET_QUANT_PER_CHANNEL);

    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t  *p_in   = (const int8_t *)input;
        const int8_t  *p_wt   = (const int8_t *)weight;
        const int32_t *p_bias = (const int32_t *)bias;
        int8_t        *p_out  = (int8_t *)output;

        besnet_fc_loop<int8_t, int8_t, int8_t, int32_t, BESNET_DATA_S8>(
            p_in, p_wt, p_bias, p_out, params, is_per_channel);
        return BESNET_STATUS_OK;

    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in   = (const int16_t *)input;
        const int8_t  *p_wt   = (const int8_t *)weight;
        const int64_t *p_bias = (const int64_t *)bias;
        int16_t       *p_out  = (int16_t *)output;

        besnet_fc_loop<int16_t, int8_t, int16_t, int64_t, BESNET_DATA_S16>(
            p_in, p_wt, p_bias, p_out, params, is_per_channel);
        return BESNET_STATUS_OK;
    } else if constexpr (data_type == BESNET_DATA_S16S16) {
        const int16_t *p_in   = (const int16_t *)input;
        const int16_t *p_wt   = (const int16_t *)weight;
        const int64_t *p_bias = (const int64_t *)bias;
        int16_t       *p_out  = (int16_t *)output;

        besnet_fc_loop<int16_t, int16_t, int16_t, int64_t, BESNET_DATA_S16S16>(
            p_in, p_wt, p_bias, p_out, params, is_per_channel);
        return BESNET_STATUS_OK;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
