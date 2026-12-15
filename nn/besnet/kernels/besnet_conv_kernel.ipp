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

// Input/Output: NHWC
// Weight:       CoutHWCin
template <typename Ti, typename Tw, typename T_acc,
          besnet_data_type data_type, besnet_quant_type quant_type>
void besnet_conv_loop(
                const Ti *p_in,
                const Tw *p_wt,
                const uint8_t *bias,
                Ti *p_out,
                const besnet_conv_params *params)
{
    const int32_t in_ch_per_group = params->input_ch / params->groups;
    const int32_t out_ch_per_group = params->output_ch / params->groups;
    const int32_t in_hw = params->input_h * params->input_w;
    const int32_t out_hw = params->output_h * params->output_w;
    const T_acc *p_bias = (const T_acc *)bias;
    const bool is_per_channel = (quant_type == BESNET_QUANT_PER_CHANNEL);

    for (int32_t b = 0; b < params->batch; b++) {
        for (int32_t g = 0; g < params->groups; g++) {
            for (int32_t oc = 0; oc < out_ch_per_group; oc++) {
                const int32_t out_ch = g * out_ch_per_group + oc;
                for (int32_t oh = 0; oh < params->output_h; oh++) {
                    for (int32_t ow = 0; ow < params->output_w; ow++) {
                        T_acc acc = p_bias ? p_bias[out_ch] : 0;
                        for (int32_t kh = 0; kh < params->kernel_h; kh++) {
                            const int32_t ih = oh * params->stride_h - params->pad_h +
                                               kh * params->dilation_h;
                            if (ih < 0 || ih >= params->input_h) {
                                continue;
                            }
                            for (int32_t kw = 0; kw < params->kernel_w; kw++) {
                                const int32_t iw = ow * params->stride_w - params->pad_w +
                                                   kw * params->dilation_w;
                                if (iw < 0 || iw >= params->input_w) {
                                    continue;
                                }
                                for (int32_t ic = 0; ic < in_ch_per_group; ic++) {
                                    const int32_t in_idx =
                                        b * in_hw * params->input_ch +
                                        (ih * params->input_w + iw) * params->input_ch +
                                        g * in_ch_per_group + ic;
                                    const int32_t wt_idx =
                                        out_ch * params->kernel_h * params->kernel_w * in_ch_per_group +
                                        (kh * params->kernel_w + kw) * in_ch_per_group + ic;
                                    acc += (T_acc)(p_in[in_idx] + params->input_offset) * p_wt[wt_idx];
                                }
                            }
                        }
                        const int32_t out_idx =
                            b * out_hw * params->output_ch +
                            (oh * params->output_w + ow) * params->output_ch + out_ch;
                        const int32_t mult = is_per_channel ? params->multiplier[out_ch] : params->multiplier[0];
                        const int32_t shift = is_per_channel ? params->shift[out_ch] : params->shift[0];
                        if constexpr (data_type == BESNET_DATA_S8) {
                            p_out[out_idx] = besnet_requantize_s8(
                                (int32_t)acc, mult, shift, params->output_offset,
                                params->activation_min, params->activation_max);
                        } else {
                            p_out[out_idx] = besnet_requantize_s16(
                                acc, mult, shift, params->activation_min, params->activation_max);
                        }
                    }
                }
            }
        }
    }
}

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_conv2d(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_conv_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        besnet_conv_loop<int8_t, int8_t, int32_t, BESNET_DATA_S8, quant_type>(
            (const int8_t *)input, (const int8_t *)weight, bias,
            (int8_t *)output, params);
    } else if constexpr (data_type == BESNET_DATA_S16) {
        besnet_conv_loop<int16_t, int8_t, int64_t, BESNET_DATA_S16, quant_type>(
            (const int16_t *)input, (const int8_t *)weight, bias,
            (int16_t *)output, params);
    } else {
        return BESNET_STATUS_ERROR;
    }

    return BESNET_STATUS_OK;
}

}  // namespace kernel
}  // namespace besnet
