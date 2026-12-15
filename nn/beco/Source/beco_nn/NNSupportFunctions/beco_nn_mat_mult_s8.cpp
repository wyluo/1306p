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

#include "beco_nn/beco_nnfunctions.h"
#include "beco_nn/beco_nnsupportfunctions.h"

int32_t beco_nn_mat_mult_s8_get_buffer_size(void)
{
#if defined(ARM_MATH_MVEI)
    return 64 * sizeof(int32_t);
#else
    return 0;
#endif
}

#if defined(BECO)

void beco_nn_mat_mult_q7_process(
                        const int8_t *lhs,
                        const int8_t *rhs,
                        const int32_t *bias,
                        int8_t *dst,
                        const int32_t multipliers,
                        const int32_t shifts,
                        const int32_t lhs_rows,
                        const int32_t rhs_rows,
                        const int32_t rhs_cols,
                        const int32_t lhs_offset,
                        const int32_t dst_offset,
                        const int32_t activation_min,
                        const int32_t activation_max,
                        void *buffer)
{
    const uint16_t beco_rows_num = lhs_rows >> 3;
    const uint16_t beco_cols_num = rhs_cols >> 3;

    const uint16_t beco_lhs_stride = lhs_rows >> 3;
    const uint16_t beco_rhs_stride = rhs_cols >> 3;

    const beco_vec64_in_t *beco_lhs = (const beco_vec64_in_t *)lhs;
    const beco_vec64_in_t *beco_rhs = (const beco_vec64_in_t *)rhs;
    const beco_vec64_in_t *beco_bias = (const beco_vec64_in_t *)bias;
#if defined(ARM_MATH_MVEI)
    beco_vec32_out_t *beco_out =  (beco_vec32_out_t *)buffer;
#else
    beco_vec32_out_t *beco_out = (beco_vec32_out_t *)dst;
    const uint16_t beco_out_stride = rhs_cols >> 2;
    const uint16_t beco_out_7ch_stride = beco_out_stride * 7;
#endif

    for (int i = 0; i < beco_rows_num; i++) {
        for (int j = 0; j < beco_cols_num; j++) {
            if (bias) {
                beco_convolve_q7_set_bias(&beco_bias[4*j]);
            } else {
                beco_clear_acc(BECO_ACC0);
                beco_clear_acc(BECO_ACC1);
                beco_clear_acc(BECO_ACC2);
                beco_clear_acc(BECO_ACC3);
            }
            beco_matmul_impl(beco_lhs + i, beco_rhs + j,
                             beco_lhs_stride, beco_rhs_stride, rhs_rows);

#if defined(ARM_MATH_MVEI)
            beco_mat_mult_q7_readout32(beco_out);
            beco_mat_mult_q7_requant((int32_t *)beco_out, multipliers, shifts, dst_offset,
                                     activation_min, activation_max, rhs_cols, dst);
            dst += 8;
        }
        dst += 7 * rhs_cols;
#else
            beco_mat_mult_q7_readout(beco_out, beco_out_stride, multipliers, shifts, dst_offset,
                                     activation_min, activation_max);
            beco_out += 2;
        }
        beco_out += beco_out_7ch_stride;
#endif
    }
}

arm_cmsis_nn_status beco_nn_mat_mult_s8(
                                const int8_t *lhs,
                                const int8_t *rhs,
                                const int32_t *bias,
                                int8_t *dst,
                                const int32_t dst_multipliers,
                                const int32_t dst_shifts,
                                const int32_t lhs_rows,
                                const int32_t rhs_rows,
                                const int32_t rhs_cols,
                                const int32_t lhs_offset,
                                const int32_t dst_offset,
                                const int32_t activation_min,
                                const int32_t activation_max,
                                void *buffer)
{
    if (lhs_rows % 8 != 0 || rhs_cols % 8 != 0) {
        return ARM_CMSIS_NN_ARG_ERROR;
    }

    uint32_t config =
        BECO_CONF_AMODE_REP32 | BECO_CONF_BMODE_REP32 |
        BECO_CONF_ATYPE_INT8  | BECO_CONF_BTYPE_INT8  |
        BECO_CONF_RSHIFT(0)   |
        BECO_CONF_PACK_INT32  | BECO_CONF_RD_8x8_ROT90;
    beco_write_config(config);

    beco_nn_mat_mult_q7_process(
                        lhs, rhs, bias, dst,
                        dst_multipliers, dst_shifts,
                        lhs_rows, rhs_rows, rhs_cols,
                        lhs_offset, dst_offset,
                        activation_min, activation_max, buffer);

    return ARM_CMSIS_NN_SUCCESS;
}

#else

arm_cmsis_nn_status beco_nn_mat_mult_s8(
                                const int8_t *lhs,
                                const int8_t *rhs,
                                const int32_t *bias,
                                int8_t *dst,
                                const int32_t dst_multipliers,
                                const int32_t dst_shifts,
                                const int32_t lhs_rows,
                                const int32_t rhs_rows,
                                const int32_t rhs_cols,
                                const int32_t lhs_offset,
                                const int32_t dst_offset,
                                const int32_t activation_min,
                                const int32_t activation_max,
                                void *buffer)
{
    if (lhs_rows % 8 != 0 || rhs_cols % 8 != 0) {
        return ARM_CMSIS_NN_ARG_ERROR;
    }

    int i,j,p;
    int sum;

    for (i = 0; i < lhs_rows; i++) {
        for (j = 0; j < rhs_cols; j++) {
            sum = bias ? bias[j] : 0;
            for (p = 0; p < rhs_rows; p++) {
                sum += lhs[i+p*lhs_rows] * rhs[p*rhs_cols+j];
            }
            dst[i*rhs_cols+j] = beco_requantize_q7(
                sum, dst_multipliers, dst_shifts, dst_offset, activation_min, activation_max);
        }
    }

    return ARM_CMSIS_NN_SUCCESS;
}

#endif
