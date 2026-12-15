/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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
#include "arm_nnsupportfunctions.h"

#if defined(BECO)

static void beco_max_pool_q15_impl(const beco_vec64_in_t *beco_in,
                                   const uint16_t dim_im_in_x,
                                   const uint16_t dim_im_in_y,
                                   const uint16_t ker_x_start,
                                   const uint16_t ker_y_start,
                                   const uint16_t kernel_x_end,
                                   const uint16_t kernel_y_end,
                                   const int ch_stride,
                                   int base_idx_x,
                                   int base_idx_y)
{
    int k_y, k_x;

    beco_move(BECO_REG4, BECO_REG0);

    for (k_y = ker_y_start; k_y < kernel_y_end; k_y++) {
        for (k_x = ker_x_start; k_x < kernel_x_end; k_x++) {
            beco_write_reg(BECO_REG3, \
                beco_in[(k_y + base_idx_y)*dim_im_in_x*ch_stride + (k_x + base_idx_x)*ch_stride]);
            beco_salu_max_16(BECO_REG4, BECO_REG3, BECO_REG4);
        }
    }

    beco_salu_max_16(BECO_REG4, BECO_REG0, BECO_REG4);
    beco_salu_min_16(BECO_REG4, BECO_REG1, BECO_REG4);
}

void beco_max_pool_q15_process(const int16_t *src,
                               const uint16_t dim_im_in_x,
                               const uint16_t dim_im_in_y,
                               const uint16_t ch_im,
                               const uint16_t dim_kernel_x,
                               const uint16_t dim_kernel_y,
                               const uint16_t padding_x,
                               const uint16_t padding_y,
                               const uint16_t stride_x,
                               const uint16_t stride_y,
                               int16_t *dst,
                               const uint16_t dim_im_out_x,
                               const uint16_t dim_im_out_y,
                               const int16_t min,
                               const int16_t max)
{
    const int beco_ch_num = ch_im >> 2;
    const int ch_stride = beco_ch_num;

    const beco_vec64_in_t *beco_in = (const beco_vec64_in_t *)src;
    beco_vec64_out_t *beco_out = (beco_vec64_out_t *)dst;
    beco_vec64_in_t beco_min_val = (beco_vec64_in_t){.i16 = {min,min,min,min}};
    beco_vec64_in_t beco_max_val = (beco_vec64_in_t){.i16 = {max,max,max,max}};
    beco_write_reg(BECO_REG0, beco_min_val);
    beco_write_reg(BECO_REG1, beco_max_val);

    int i_y, i_x, i_ch;
    int base_idx_y, base_idx_x;
    for (i_y = 0, base_idx_y = -padding_y; i_y < dim_im_out_y; base_idx_y += stride_y, i_y++) {
        for (i_x = 0, base_idx_x = -padding_x; i_x < dim_im_out_x; base_idx_x += stride_x, i_x++) {

            const beco_vec64_in_t *cur_beco_in = beco_in;
            const uint16_t ker_y_start = MAX(0, -base_idx_y);
            const uint16_t ker_x_start = MAX(0, -base_idx_x);
            const uint16_t kernel_y_end = MIN(dim_kernel_y, dim_im_in_y - base_idx_y);
            const uint16_t kernel_x_end = MIN(dim_kernel_x, dim_im_in_x - base_idx_x);

            for (i_ch = 0; i_ch < beco_ch_num; i_ch++) {

                beco_max_pool_q15_impl(cur_beco_in, dim_im_in_x, dim_im_in_y,
                                       ker_x_start, ker_y_start, kernel_x_end, kernel_y_end,
                                       ch_stride, base_idx_x, base_idx_y);
                *beco_out++ = beco_read_reg(BECO_REG4);
                cur_beco_in++;
            }
        }
    }
}

void beco_max_pool_q15(const int16_t *src,
                       const uint16_t dim_im_in_x,
                       const uint16_t dim_im_in_y,
                       const uint16_t ch_im,
                       const uint16_t dim_kernel_x,
                       const uint16_t dim_kernel_y,
                       const uint16_t padding_x,
                       const uint16_t padding_y,
                       const uint16_t stride_x,
                       const uint16_t stride_y,
                       int16_t *dst,
                       const uint16_t dim_im_out_x,
                       const uint16_t dim_im_out_y,
                       const int16_t min,
                       const int16_t max)
{
    beco_max_pool_q15_process(src, dim_im_in_x, dim_im_in_y, ch_im,
                              dim_kernel_x, dim_kernel_y, padding_x, padding_y, stride_x, stride_y,
                              dst, dim_im_out_x, dim_im_out_y, min, max);
}

#else

static void compare_and_replace_if_larger(int16_t *base, const int16_t *target, int32_t length)
{
#if defined(ARM_MATH_MVEI)
    int32_t loop_count = (length + 7) / 8;
    for (int i = 0; i < loop_count; i++)
    {
        mve_pred16_t p = vctp16q((uint32_t)length);
        const int16x8_t op_1 = vldrhq_z_s16(base, p);
        const int16x8_t op_2 = vldrhq_z_s16(target, p);
        const int16x8_t max = vmaxq_s16(op_1, op_2);
        vstrhq_p_s16(base, max, p);
        base += 8;
        target += 8;
        length -= 8;
    }
#else
    int16_t *dst = base;
    const int16_t *src = target;
    union arm_nnword ref_max;
    union arm_nnword comp_max;
    int32_t cnt = length >> 1;

    while (cnt > 0l)
    {
        ref_max.word = arm_nn_read_s16x2(dst);
        comp_max.word = arm_nn_read_q15x2_ia(&src);

        if (comp_max.half_words[0] > ref_max.half_words[0])
        {
            ref_max.half_words[0] = comp_max.half_words[0];
        }
        if (comp_max.half_words[1] > ref_max.half_words[1])
        {
            ref_max.half_words[1] = comp_max.half_words[1];
        }

        arm_nn_write_q15x2_ia(&dst, ref_max.word);

        cnt--;
    }

    if (length & 0x1)
    {
        if (*src > *dst)
        {
            *dst = *src;
        }
    }
#endif
}

static void clamp_output(int16_t *source, int32_t length, const int16_t act_min, const int16_t act_max)
{
#if defined(ARM_MATH_MVEI)
    const int16x8_t min = vdupq_n_s16((int16_t)act_min);
    const int16x8_t max = vdupq_n_s16((int16_t)act_max);

    int32_t loop_count = (length + 7) / 8;
    for (int i = 0; i < loop_count; i++)
    {
        mve_pred16_t p = vctp16q((uint32_t)length);
        length -= 8;
        const int16x8_t src = vldrhq_z_s16(source, p);
        int16x8_t res = vmaxq_x_s16(src, min, p);
        res = vminq_x_s16(res, max, p);
        vstrhq_p_s16(source, res, p);
        source += 8;
    }
#else
    union arm_nnword in;
    int32_t cnt = length >> 1;

    while (cnt > 0l)
    {
        in.word = arm_nn_read_s16x2(source);

        in.half_words[0] = MAX(in.half_words[0], act_min);
        in.half_words[0] = MIN(in.half_words[0], act_max);
        in.half_words[1] = MAX(in.half_words[1], act_min);
        in.half_words[1] = MIN(in.half_words[1], act_max);

        arm_nn_write_q15x2_ia(&source, in.word);
        cnt--;
    }

    if (length & 0x1)
    {
        int16_t comp = *source;
        comp = MAX(comp, act_min);
        comp = MIN(comp, act_max);
        *source = comp;
    }
#endif
}


void beco_max_pool_q15(const int16_t *src,
                       const uint16_t dim_im_in_x,
                       const uint16_t dim_im_in_y,
                       const uint16_t ch_im,
                       const uint16_t dim_kernel_x,
                       const uint16_t dim_kernel_y,
                       const uint16_t padding_x,
                       const uint16_t padding_y,
                       const uint16_t stride_x,
                       const uint16_t stride_y,
                       int16_t *dst,
                       const uint16_t dim_im_out_x,
                       const uint16_t dim_im_out_y,
                       const int16_t min,
                       const int16_t max)
{
    int16_t *dst_base = dst;

    for (int i_y = 0, base_idx_y = -padding_y; i_y < dim_im_out_y; base_idx_y += stride_y, i_y++) {
        for (int i_x = 0, base_idx_x = -padding_x; i_x < dim_im_out_x; base_idx_x += stride_x, i_x++) {
            /* Condition for kernel start dimension: (base_idx_<x,y> + kernel_<x,y>_start) >= 0 */
            const int32_t ker_y_start = MAX(0, -base_idx_y);
            const int32_t ker_x_start = MAX(0, -base_idx_x);

            /* Condition for kernel end dimension: (base_idx_<x,y> + kernel_<x,y>_end) < dim_src_<width,height> */
            const int32_t kernel_y_end = MIN(dim_kernel_y, dim_im_in_y - base_idx_y);
            const int32_t kernel_x_end = MIN(dim_kernel_x, dim_im_in_x - base_idx_x);

            int count = 0;

            for (int k_y = ker_y_start; k_y < kernel_y_end; k_y++) {
                for (int k_x = ker_x_start; k_x < kernel_x_end; k_x++) {
                    const int16_t *start = src + ch_im * (k_x + base_idx_x + (k_y + base_idx_y) * dim_im_in_x);

                    if (count == 0) {
                        memcpy(dst, start, ch_im * sizeof(int16_t));
                        count++;
                    }
                    else {
                        compare_and_replace_if_larger(dst, start, ch_im);
                    }
                }
            }
            /* 'count' is expected to be non-zero here. */
            dst += ch_im;
        }
    }

    clamp_output(dst_base, dim_im_out_x * dim_im_out_y * ch_im, min, max);
}

#endif
