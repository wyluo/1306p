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

#include <math.h>

namespace besnet {
namespace kernel {

template <besnet_data_type data_type>
static inline int32_t besnet_instant_ln_read(const uint8_t *input, int64_t idx)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        return (int32_t)((const int8_t *)input)[idx];
    } else {
        return (int32_t)((const int16_t *)input)[idx];
    }
}

template <besnet_data_type data_type>
static inline void besnet_instant_ln_write(uint8_t *output, int64_t idx, int32_t value)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        ((int8_t *)output)[idx] = (int8_t)value;
    } else {
        ((int16_t *)output)[idx] = (int16_t)value;
    }
}

// norm_mode: 0 - stats over whole block, affine per element (dim1*dim2 w/b)
//            1 - stats per row (dim2), affine shared (dim2 w/b)
//            2 - stats over whole block, affine shared along dim1 (dim2 w/b)
template <besnet_data_type data_type>
besnet_status besnet_instant_layernorm(
                const uint8_t *input,
                const float *weight,
                const float *bias,
                uint8_t *output,
                const besnet_instant_layernorm_params *params)
{
    if constexpr (data_type != BESNET_DATA_S8 && data_type != BESNET_DATA_S16) {
        return BESNET_STATUS_ERROR;
    } else {
        const int32_t data_len = params->data_len;
        const int32_t dim1 = params->dim1;
        const int32_t dim2 = params->dim2;
        const int32_t batch = data_len / (dim1 * dim2);
        // float working buffer right after input data
        float *float_data = (float *)(input + data_len * (data_type == BESNET_DATA_S8 ? 1 : 2));

        // step 1: dequant input to float
        for (int32_t i = 0; i < data_len; i++) {
            float_data[i] = ((float)besnet_instant_ln_read<data_type>(input, i) +
                             params->input_offset) * params->input_scale;
        }

        // step 2: normalize and affine in float
        for (int32_t n = 0; n < batch; n++) {
            const int64_t base_n = (int64_t)n * dim1 * dim2;

            for (int32_t d1 = 0; d1 < dim1; d1++) {
                int32_t norm_num;
                int64_t seg_off;
                if (params->norm_mode == 1) {
                    norm_num = dim2;
                    seg_off = base_n + (int64_t)d1 * dim2;
                } else {
                    if (d1 != 0) {
                        continue;
                    }
                    norm_num = dim1 * dim2;
                    seg_off = base_n;
                }

                // mean
                float mean = 0.f;
                for (int32_t i = 0; i < norm_num; i++) {
                    mean += float_data[seg_off + i];
                }
                mean /= norm_num;

                // var
                float var = 0.f;
                for (int32_t i = 0; i < norm_num; i++) {
                    float diff = float_data[seg_off + i] - mean;
                    var += diff * diff;
                }
                var /= norm_num;
                float inv_std = 1.f / sqrtf(var + params->eps);

                // y = w * xn + b
                // mode 0: wt[i]/bias[i] per element; mode 1: shared per row; mode 2: shared along dim1
                for (int32_t i = 0; i < norm_num; i++) {
                    int32_t w_idx = (params->norm_mode == 2) ? (i % dim2) : i;
                    float_data[seg_off + i] = weight[w_idx] * (float_data[seg_off + i] - mean) * inv_std + bias[w_idx];
                }
            }
        }

        // step 3: quant float to output
        for (int32_t i = 0; i < data_len; i++) {
            int32_t y_q = (int32_t)roundf(float_data[i] / params->output_scale) + params->output_offset;
            y_q = MAX(y_q, params->activation_min);
            y_q = MIN(y_q, params->activation_max);
            besnet_instant_ln_write<data_type>(output, i, y_q);
        }
        return BESNET_STATUS_OK;
    }
}

}  // namespace kernel
}  // namespace besnet
