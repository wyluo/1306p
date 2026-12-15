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

#include "arm_math.h"

namespace besnet {
namespace kernel {

template <besnet_data_type data_type>
besnet_status besnet_transpose2d(
                const uint8_t *input,
                uint8_t *output,
                const besnet_transpose2d_params *params)
{
    if constexpr (data_type == BESNET_DATA_S8) {
        arm_matrix_instance_q7 src;
        src.numRows = params->rows;
        src.numCols = params->cols;
        src.pData = (int8_t *)input;

        arm_matrix_instance_q7 dst;
        dst.numRows = params->cols;
        dst.numCols = params->rows;
        dst.pData = (int8_t *)output;

        arm_status res = arm_mat_trans_q7(&src, &dst);
        return (res == ARM_MATH_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    } else if constexpr (data_type == BESNET_DATA_S16) {
        arm_matrix_instance_q15 src;
        src.numRows = params->rows;
        src.numCols = params->cols;
        src.pData = (int16_t *)input;

        arm_matrix_instance_q15 dst;
        dst.numRows = params->cols;
        dst.numCols = params->rows;
        dst.pData = (int16_t *)output;

        arm_status res = arm_mat_trans_q15(&src, &dst);
        return (res == ARM_MATH_SUCCESS) ? BESNET_STATUS_OK : BESNET_STATUS_ERROR;
    }

    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
