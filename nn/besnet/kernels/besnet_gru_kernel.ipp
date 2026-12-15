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

static void besnet_gru_naive_fc_s16(const int16_t *p_in, const int8_t *p_wt,
                                    const int64_t *p_bias, int16_t *p_out,
                                    int32_t input_cols, int32_t output_cols,
                                    const int32_t *multiplier, const int32_t *shift,
                                    bool is_per_channel)
{
    for (int32_t o = 0; o < output_cols; o++) {
        int64_t acc = p_bias ? p_bias[o] : 0;
        for (int32_t i = 0; i < input_cols; i++) {
            acc += (int64_t)p_in[i] * p_wt[o * input_cols + i];
        }
        int32_t mul  = is_per_channel ? multiplier[o] : multiplier[0];
        int32_t sft = is_per_channel ? shift[o] : shift[0];
        p_out[o] = besnet_requantize_s16(acc, mul, sft, -32768, 32767);
    }
}

static void besnet_gru_naive_process_per_batch(const int16_t *input_data,
                                               const int8_t *input_weights_0,
                                               const int8_t *input_weights_n,
                                               const int8_t *recurrent_weight,
                                               const uint16_t num_batches,
                                               const uint16_t num_inputs,
                                               const uint16_t num_outputs,
                                               const uint16_t num_layers,
                                               const int64_t *input_bias,
                                               const int64_t *recurrent_bias,
                                               const int32_t *input_multiplier,
                                               const int32_t *input_shift,
                                               const int32_t *recurrent_multiplier,
                                               const int32_t *recurrent_shift,
                                               int16_t *scratch_buffers,
                                               int16_t *hidden_state,
                                               int16_t *output_data,
                                               bool is_per_channel)
{
    int num_of_cols = 3 * num_outputs;
    int16_t *mid_input_i16 = scratch_buffers;
    int16_t *mid_recurrent_i16 = mid_input_i16 + num_of_cols;

    for (int i = 0; i < num_layers; i++) {
        if (i == 0) {
            besnet_gru_naive_fc_s16(input_data, input_weights_0,
                                    input_bias, mid_input_i16,
                                    num_inputs, num_of_cols,
                                    input_multiplier, input_shift,
                                    is_per_channel);
        } else {
            besnet_gru_naive_fc_s16(hidden_state - num_batches*num_outputs, input_weights_n,
                                    input_bias, mid_input_i16,
                                    num_outputs, num_of_cols,
                                    input_multiplier, input_shift,
                                    is_per_channel);
            input_weights_n += num_outputs * num_of_cols;
        }

        besnet_gru_naive_fc_s16(hidden_state, recurrent_weight,
                                recurrent_bias, mid_recurrent_i16,
                                num_outputs, num_of_cols,
                                recurrent_multiplier, recurrent_shift,
                                is_per_channel);

        // updata and reset gate
        int16_t *z_r_i16 = mid_input_i16;
        for (int j = 0; j < 2*num_outputs; j++) {
            z_r_i16[j] = (int16_t)BESNET_SSAT((int32_t)mid_input_i16[j] + mid_recurrent_i16[j], 16);
        }
        besnet_nn_activation_s16(z_r_i16, z_r_i16, 2*num_outputs, 0, true);

        int16_t *r = z_r_i16;
        int16_t *z = r + num_outputs;
        int16_t *h = z + num_outputs;
        int16_t *h_mid_recurrent = mid_recurrent_i16 + 2*num_outputs;
        for (int j = 0; j < num_outputs; j++) {
            h_mid_recurrent[j] = (int16_t)(((int32_t)h_mid_recurrent[j] * r[j]) >> 15);
        }
        for (int j = 0; j < num_outputs; j++) {
            h[j] = (int16_t)BESNET_SSAT((int32_t)h[j] + h_mid_recurrent[j], 16);
        }
        besnet_nn_activation_s16(h, h, num_outputs, 0, false);

        for (int j = 0; j < num_outputs; j++) {
            h_mid_recurrent[j] = (int16_t)(((int32_t)z[j] * hidden_state[j]) >> 15);
        }
        for (int j = 0; j < num_outputs; j++) {
            // offset(-32768) + negate, saturate to 32767 (arm_offset_q15 + arm_negate_q15)
            z[j] = (int16_t)MIN(32768 - z[j], 32767);
        }
        for (int j = 0; j < num_outputs; j++) {
            h[j] = (int16_t)(((int32_t)z[j] * h[j]) >> 15);
        }
        for (int j = 0; j < num_outputs; j++) {
            hidden_state[j] = (int16_t)BESNET_SSAT((int32_t)h[j] + h_mid_recurrent[j], 16);
        }

        recurrent_weight += num_outputs * num_of_cols;
        if (input_bias) input_bias += num_of_cols;
        if (recurrent_bias) recurrent_bias += num_of_cols;
        input_multiplier += is_per_channel ? num_of_cols : 1;
        input_shift += is_per_channel ? num_of_cols : 1;
        recurrent_multiplier += is_per_channel ? num_of_cols : 1;
        recurrent_shift += is_per_channel ? num_of_cols : 1;
        hidden_state += num_batches*num_outputs;
    }

    memcpy(output_data, hidden_state - num_batches*num_outputs, num_outputs*sizeof(int16_t));
}

static void besnet_gru_naive_process_per_frame(const int16_t *input_data,
                                               const int8_t *input_weights_0,
                                               const int8_t *input_weights_n,
                                               const int8_t *recurrent_weight,
                                               const uint16_t num_batches,
                                               const uint16_t num_inputs,
                                               const uint16_t num_outputs,
                                               const uint16_t num_layers,
                                               const int64_t *input_bias,
                                               const int64_t *recurrent_bias,
                                               const int32_t *input_multiplier,
                                               const int32_t *input_shift,
                                               const int32_t *recurrent_multiplier,
                                               const int32_t *recurrent_shift,
                                               int16_t *scratch_buffers,
                                               int16_t *hidden_state,
                                               int16_t *output_data,
                                               bool is_per_channel)
{
    for (int i = 0; i < num_batches; i++) {
        besnet_gru_naive_process_per_batch(input_data + i*num_inputs,
                                           input_weights_0,
                                           input_weights_n,
                                           recurrent_weight,
                                           num_batches,
                                           num_inputs,
                                           num_outputs,
                                           num_layers,
                                           input_bias,
                                           recurrent_bias,
                                           input_multiplier,
                                           input_shift,
                                           recurrent_multiplier,
                                           recurrent_shift,
                                           scratch_buffers,
                                           hidden_state + i*num_outputs,
                                           output_data + i*num_outputs,
                                           is_per_channel);
    }
}

// Input:  [num_times, num_batches, num_inputs]
// Output: [num_times, num_batches, num_outputs]
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_gru(const uint8_t *input,
                         uint8_t *hidden_state,
                         uint8_t *output,
                         const besnet_gru_params *params)
{
    if constexpr (data_type == BESNET_DATA_S16) {
        if (params->num_times <= 0 || params->num_batches <= 0 ||
            params->num_inputs <= 0 || params->num_outputs <= 0) {
            return BESNET_STATUS_ERROR;
        }

        bool is_per_channel = (quant_type == BESNET_QUANT_PER_CHANNEL);
        for (int i = 0; i < params->num_times; i++) {
            besnet_gru_naive_process_per_frame(
                    (const int16_t *)input + i*params->num_batches*params->num_inputs,
                    (const int8_t *)params->input_weights_0,
                    (const int8_t *)params->input_weights_n,
                    (const int8_t *)params->recurrent_weight,
                    params->num_batches,
                    params->num_inputs,
                    params->num_outputs,
                    params->num_layers,
                    (const int64_t *)params->input_bias,
                    (const int64_t *)params->recurrent_bias,
                    params->input_multiplier,
                    params->input_shift,
                    params->recurrent_multiplier,
                    params->recurrent_shift,
                    (int16_t *)params->scratch_buffers,
                    (int16_t *)hidden_state,
                    (int16_t *)output + i*params->num_batches*params->num_outputs,
                    is_per_channel);
        }
        return BESNET_STATUS_OK;
    } else {
        return BESNET_STATUS_ERROR;
    }
}

}  // namespace kernel
}  // namespace besnet
