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

/* ----------------------------------------------------------------------
 * Title:        arm_fully_connected_ext_s16s16
 * Description:  Extension fully connected function: s16 input, s16 kernel,
 *               s16 output, int64 bias, per-tensor quantization.
 *
 * -------------------------------------------------------------------- */

#include "arm_nnfunctions_ext.h"
#include "arm_nnsupportfunctions.h"

/**
 *  @ingroup Public
 */

/**
 * @addtogroup FC
 * @{
 */

/*
 * S16 basic fully-connected layer function with s16 kernel.
 *
 * Refer header file for details.
 *
 */
arm_cmsis_nn_status arm_fully_connected_ext_s16s16(const cmsis_nn_context *ctx,
                                                   const cmsis_nn_fc_params *fc_params,
                                                   const cmsis_nn_per_tensor_quant_params *quant_params,
                                                   const cmsis_nn_dims *input_dims,
                                                   const int16_t *input_data,
                                                   const cmsis_nn_dims *filter_dims,
                                                   const int16_t *filter_data,
                                                   const cmsis_nn_dims *bias_dims,
                                                   const int64_t *bias_data,
                                                   const cmsis_nn_dims *output_dims,
                                                   int16_t *output_data)
{
    (void)ctx;
    (void)fc_params->input_offset;
    (void)fc_params->filter_offset;
    (void)fc_params->output_offset;
    (void)bias_dims;

    int32_t batch_cnt = input_dims->n;

    const int32_t reduced_multiplier = REDUCE_MULTIPLIER(quant_params->multiplier);

    while (batch_cnt)
    {
        arm_nn_vec_mat_mult_t_s16_s16(input_data,
                                      filter_data,
                                      bias_data,
                                      output_data,
                                      reduced_multiplier,
                                      quant_params->shift,
                                      filter_dims->n, /* col_dim or accum_depth */
                                      output_dims->c, /* row_dim or output_depth */
                                      fc_params->activation.min,
                                      fc_params->activation.max);
        input_data += filter_dims->n;
        output_data += output_dims->c;
        batch_cnt--;
    }

    return (ARM_CMSIS_NN_SUCCESS);
}

/**
 * @} end of FC group
 */
