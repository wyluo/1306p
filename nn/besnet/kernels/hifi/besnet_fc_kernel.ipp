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

#include "xa_nnlib_api.h"

namespace besnet {
namespace kernel {

// Input/Output: NxC
// Weight:       CoutxCin
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_fully_connected(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_fc_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in = (const int8_t *)input;
        const int8_t *p_wt = (const int8_t *)weight;
        const int32_t *p_bias = (const int32_t *)bias;
        int8_t *p_out = (int8_t *)output;

        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            int32_t res = -1;
            for (int i = 0; i < params->batch; i++) {
                res = xa_nn_fully_connected_v2_asym8sxasym8s_asym8s(
                    &p_out[i*params->output_cols], p_wt, &p_in[i*params->input_cols],
                    p_bias, params->input_cols, params->output_cols,
                    params->input_offset, 0, params->multiplier[0], params->shift[0],
                    params->output_offset, params->activation_min, params->activation_max, NULL);
            }
            return (res == 0) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        } else {
            return BESNET_STATUS_ERROR;
        }
    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in = (const int16_t *)input;
        const int8_t *p_wt = (const int8_t *)weight;
        const int64_t *p_bias = (const int64_t *)bias;
        int16_t *p_out = (int16_t *)output;

        if constexpr (quant_type == BESNET_QUANT_PER_TENSOR) {
            int32_t res = -1;
            for (int i = 0; i < params->batch; i++) {
                res = xa_nn_fully_connected_v2_sym8sxsym16s_sym16s(
                    &p_out[i*params->output_cols], p_wt, &p_in[i*params->input_cols],
                    p_bias, params->input_cols, params->output_cols,
                    params->multiplier[0], params->shift[0],
                    params->activation_min, params->activation_max, NULL);
            }
            return (res == 0) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
        } else {
            return BESNET_STATUS_ERROR;
        }
    } else {
        return BESNET_STATUS_ERROR;
    }
}

}  // namespace kernel
}  // namespace besnet
