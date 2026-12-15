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

namespace besnet {
namespace kernel {

// Input:  rows x cols
// Output: cols x rows
template <besnet_data_type data_type>
besnet_status besnet_transpose2d(
                const uint8_t *input,
                uint8_t *output,
                const besnet_transpose2d_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        const int8_t *p_in = (const int8_t *)input;
        int8_t *p_out = (int8_t *)output;

        for (int32_t r = 0; r < params->rows; r++) {
            for (int32_t c = 0; c < params->cols; c++) {
                p_out[c * params->rows + r] = p_in[r * params->cols + c];
            }
        }
        return BESNET_STATUS_OK;

    } else if constexpr (data_type == BESNET_DATA_S16) {
        const int16_t *p_in = (const int16_t *)input;
        int16_t *p_out = (int16_t *)output;

        for (int32_t r = 0; r < params->rows; r++) {
            for (int32_t c = 0; c < params->cols; c++) {
                p_out[c * params->rows + r] = p_in[r * params->cols + c];
            }
        }
        return BESNET_STATUS_OK;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
