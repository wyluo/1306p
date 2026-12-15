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

#include "beco_test.h"
#include "beco_rand64.h"
#include "beco_print_matrix.hpp"
#include "dsp/matrix_functions.h"
#include "beco_nn/naive_nnfunctions.h"

#define BECO_TEST_HEAP_BUFF_SIZE 150*1024
static uint8_t beco_test_heap_buff[BECO_TEST_HEAP_BUFF_SIZE];
#include "heap_api.h"

void compare_fully_connected_s8(const int dim_vec,
                                const int dim_col,
                                custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- dim_vec=%d, dim_col=%d", dim_vec, dim_col);
    int8_t *input_data = (int8_t *)allocator->calloc(dim_vec, sizeof(int8_t));
    int8_t *weight_beco = (int8_t *)allocator->calloc(dim_vec*dim_col, sizeof(int8_t));
    int8_t *weight_cmsis = (int8_t *)allocator->calloc(dim_vec*dim_col, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(dim_col, sizeof(int32_t));
    int32_t *bias_cmsis = (int32_t *)allocator->calloc(dim_col, sizeof(int32_t));

    int8_t *output_beco = (int8_t *)allocator->calloc(dim_col, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(dim_col, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_data, dim_vec);
    beco_vec_fill_random_i8(weight_beco, dim_vec*dim_col);
    for (int i = 0; i < dim_col; i++) {
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params = { 0, 0, 0, { NN_Q7_MIN, NN_Q7_MAX } };
    cmsis_nn_per_tensor_quant_params quant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_dims input_dims = { 1, 1, 1, dim_vec };
    cmsis_nn_dims filter_dims = { dim_vec, 1, 1, dim_col };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, 1, 1, dim_col };

    /*------------------------------- beco --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_fully_connected_s8(
        &ctx, &fc_params, &quant_params, &input_dims, input_data, &filter_dims,
        weight_beco, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_fully_connected_s8");
    allocator->free(ctx.buf);

    /*------------------------------- cmsis --------------------------*/
    // weight transpose
    arm_matrix_instance_q7 pISrc;
    pISrc.numRows = dim_vec;
    pISrc.numCols = dim_col;
    pISrc.pData = weight_beco;
    arm_matrix_instance_q7 pIDst;
    pIDst.numRows = dim_col;
    pIDst.numCols = dim_vec;
    pIDst.pData = weight_cmsis;
    arm_mat_trans_q7(&pISrc, &pIDst);
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      weight_cmsis,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      bias_cmsis);
#endif

    arm_fully_connected_s8(
        &ctx, &fc_params, &quant_params, &input_dims, input_data, &filter_dims,
        weight_cmsis, &bias_dims, bias_cmsis, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_fully_connected_s8");
    allocator->free(ctx.buf);

    // Compare results
    bool match = true;
    for (int i = 0; i < dim_col; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_beco);
    allocator->free(weight_cmsis);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_fully_connected_s16(const int dim_vec,
                                 const int dim_col,
                                 custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- dim_vec=%d, dim_col=%d", dim_vec, dim_col);
    int16_t *input_data = (int16_t *)allocator->calloc(dim_vec, sizeof(int16_t));
    int8_t *weight_beco = (int8_t *)allocator->calloc(dim_vec*dim_col, sizeof(int8_t));
    int8_t *weight_cmsis = (int8_t *)allocator->calloc(dim_vec*dim_col, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(dim_col, sizeof(int32_t));
    int64_t *bias_cmsis = (int64_t *)allocator->calloc(dim_col, sizeof(int64_t));

    int16_t *output_beco = (int16_t *)allocator->calloc(dim_col, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(dim_col, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, dim_vec);
    beco_vec_fill_random_i8(weight_beco, dim_vec*dim_col);
    for (int i = 0; i < dim_col; i++) {
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params = { 0, 0, 0, { NN_Q15_MIN, NN_Q15_MAX } };
    cmsis_nn_per_tensor_quant_params quant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_dims input_dims = { 1, 1, 1, dim_vec };
    cmsis_nn_dims filter_dims = { dim_vec, 1, 1, dim_col };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, 1, 1, dim_col };

    /*------------------------------- beco --------------------------*/
    int32_t buf_size = beco_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_fully_connected_s16(
        &ctx, &fc_params, &quant_params, &input_dims, input_data, &filter_dims,
        weight_beco, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_fully_connected_s16");
    allocator->free(ctx.buf);

    /*------------------------------- cmsis --------------------------*/
    // weight transpose
    arm_matrix_instance_q7 pISrc;
    pISrc.numRows = dim_vec;
    pISrc.numCols = dim_col;
    pISrc.pData = weight_beco;
    arm_matrix_instance_q7 pIDst;
    pIDst.numRows = dim_col;
    pIDst.numCols = dim_vec;
    pIDst.pData = weight_cmsis;
    arm_mat_trans_q7(&pISrc, &pIDst);
    buf_size = arm_fully_connected_s16_get_buffer_size(&filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_fully_connected_s16(
        &ctx, &fc_params, &quant_params, &input_dims, input_data, &filter_dims,
        weight_cmsis, &bias_dims, bias_cmsis, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_fully_connected_s16");
    allocator->free(ctx.buf);

    // Compare results
    bool match = true;
    for (int i = 0; i < dim_col; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_beco);
    allocator->free(weight_cmsis);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_convolve_s8(const int input_ch,
                         const int input_h,
                         const int input_w,
                         const int output_ch,
                         const int output_h,
                         const int output_w,
                         const int kernel_x,
                         const int kernel_y,
                         const int padding_x,
                         const int padding_y,
                         const int stride_x,
                         const int stride_y,
                         const int dilation_x,
                         const int dilation_y,
                         custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d), dilation=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x, dilation_y, dilation_x);
    int8_t *input_data = (int8_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int8_t));
    int8_t *weight_data = (int8_t *)allocator->calloc(input_ch*kernel_y*kernel_x*output_ch, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *bias_cmsis = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int8_t *output_beco = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_data, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_data, input_ch*kernel_y*kernel_x*output_ch);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_conv_params conv_params = {
        0, 0,
        { stride_x, stride_y },
        { padding_x, padding_y },
        { dilation_x, dilation_y },
        { NN_Q7_MIN, NN_Q7_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, input_ch };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_convolve_s8_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_convolve_s8(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_convolve_s8");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    CMSIS_Input_Transform(input_data, weight_data, input_ch,
                          input_w, input_h, output_ch, kernel_x, kernel_y);
    buf_size = arm_convolve_s8_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_convolve_s8(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_cmsis, NULL, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_convolve_s8");
    allocator->free(ctx.buf);
    CMSIS_Output_Transform(output_cmsis, output_ch, output_w, output_h);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_data);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_convolve_s16(const int input_ch,
                          const int input_h,
                          const int input_w,
                          const int output_ch,
                          const int output_h,
                          const int output_w,
                          const int kernel_x,
                          const int kernel_y,
                          const int padding_x,
                          const int padding_y,
                          const int stride_x,
                          const int stride_y,
                          const int dilation_x,
                          const int dilation_y,
                          custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d), dilation=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x, dilation_y, dilation_x);
    int16_t *input_data = (int16_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int16_t));
    int8_t *weight_data = (int8_t *)allocator->calloc(input_ch*kernel_y*kernel_x*output_ch, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int64_t *bias_cmsis = (int64_t *)allocator->calloc(output_ch, sizeof(int64_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int16_t *output_beco = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_data, input_ch*kernel_y*kernel_x*output_ch);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_conv_params conv_params = {
        0, 0,
        { stride_x, stride_y },
        { padding_x, padding_y },
        { dilation_x, dilation_y },
        { NN_Q15_MIN, NN_Q15_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, input_ch };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_convolve_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_convolve_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_convolve_s16");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    CMSIS_Input_Transform(input_data, weight_data, input_ch,
                          input_w, input_h, output_ch, kernel_x, kernel_y);
    const cmsis_nn_bias_data bias_data = {bias_cmsis, false};
    buf_size = arm_convolve_s16_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_convolve_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, &bias_data, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_convolve_s16");
    allocator->free(ctx.buf);
    CMSIS_Output_Transform(output_cmsis, output_ch, output_w, output_h);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_data);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_convolve_1x1_s8(const int input_ch,
                             const int input_h,
                             const int input_w,
                             const int output_ch,
                             const int output_h,
                             const int output_w,
                             custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w);
    int8_t *input_data = (int8_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int8_t));
    int8_t *weight_data = (int8_t *)allocator->calloc(input_ch*output_ch, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *bias_cmsis = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int8_t *output_beco = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_data, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_data, input_ch*output_ch);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_conv_params conv_params = {
        0, 0,
        { 1, 1 },
        { 0, 0 },
        { 1, 1 },
        { NN_Q7_MIN, NN_Q7_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, 1, 1, input_ch };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_convolve_1x1_s8_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_convolve_1x1_s8(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_convolve_1x1_s8");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    CMSIS_Input_Transform(input_data, weight_data, input_ch,
                          input_w, input_h, output_ch, 1, 1);
    buf_size = arm_convolve_1x1_s8_fast_get_buffer_size(&input_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_convolve_1x1_s8_fast(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_cmsis, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_convolve_1x1_s8_fast");
    allocator->free(ctx.buf);
    CMSIS_Output_Transform(output_cmsis, output_ch, output_w, output_h);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_data);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_convolve_1x1_s16(const int input_ch,
                              const int input_h,
                              const int input_w,
                              const int output_ch,
                              const int output_h,
                              const int output_w,
                              custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w);
    int16_t *input_data = (int16_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int16_t));
    int8_t *weight_data = (int8_t *)allocator->calloc(input_ch*output_ch, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int64_t *bias_cmsis = (int64_t *)allocator->calloc(output_ch, sizeof(int64_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int16_t *output_beco = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_data, input_ch*output_ch);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_conv_params conv_params = {
        0, 0,
        { 1, 1 },
        { 0, 0 },
        { 1, 1 },
        { NN_Q15_MIN, NN_Q15_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, 1, 1, input_ch };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_convolve_1x1_s16_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_convolve_1x1_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_convolve_1x1_s16");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    CMSIS_Input_Transform(input_data, weight_data, input_ch,
                          input_w, input_h, output_ch, 1, 1);
    const cmsis_nn_bias_data bias_data = {bias_cmsis, false};
    buf_size = arm_convolve_s16_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_convolve_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_data,
        &filter_dims, weight_data, &bias_dims, &bias_data, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_convolve_s16");
    allocator->free(ctx.buf);
    CMSIS_Output_Transform(output_cmsis, output_ch, output_w, output_h);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_data);
    allocator->free(weight_data);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_depthwise_conv_nx3_s8(const int input_ch,
                                   const int input_h,
                                   const int input_w,
                                   const int output_ch,
                                   const int output_h,
                                   const int output_w,
                                   const int kernel_x,
                                   const int kernel_y,
                                   const int padding_x,
                                   const int padding_y,
                                   const int stride_x,
                                   const int stride_y,
                                   custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int8_t *input_beco = (int8_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int8_t));
    int8_t *input_cmsis = (int8_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int8_t));
    int8_t *weight_beco = (int8_t *)allocator->calloc(output_ch*kernel_y*kernel_x, sizeof(int8_t));
    int8_t *weight_cmsis = (int8_t *)allocator->calloc(output_ch*kernel_y*kernel_x, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *bias_cmsis = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int8_t *output_beco = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis_chw = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_beco, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_beco, output_ch*kernel_y*kernel_x);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params = {
        0, 0, 1,
        { stride_x, stride_y },
        { padding_x, padding_y },
        { 1, 1 },
        { NN_Q7_MIN, NN_Q7_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_nx3_s8_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_depthwise_conv_nx3_s8(
        &ctx, &conv_params, &quant_params, &input_dims, input_beco,
        &filter_dims, weight_beco, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_depthwise_conv_nx3_s8");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    chw2hwc(input_beco, input_cmsis, input_w, input_h, input_ch);
    chw2hwc(weight_beco, weight_cmsis, kernel_x, kernel_y, output_ch);

    BECO_GET_TIME_ENTER(2);
    arm_depthwise_conv_3x3_s8(
        &ctx, &conv_params, &quant_params, &input_dims, input_cmsis,
        &filter_dims, weight_cmsis, &bias_dims, bias_cmsis, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_depthwise_conv_3x3_s8");
    hwc2chw(output_cmsis, output_cmsis_chw, output_w, output_h, output_ch);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis_chw[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_beco);
    allocator->free(input_cmsis);
    allocator->free(weight_beco);
    allocator->free(weight_cmsis);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);
    allocator->free(output_cmsis_chw);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_depthwise_conv_nx3_s16(const int input_ch,
                                    const int input_h,
                                    const int input_w,
                                    const int output_ch,
                                    const int output_h,
                                    const int output_w,
                                    const int kernel_x,
                                    const int kernel_y,
                                    const int padding_x,
                                    const int padding_y,
                                    const int stride_x,
                                    const int stride_y,
                                    custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int16_t *input_beco = (int16_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int16_t));
    int16_t *input_cmsis = (int16_t *)allocator->calloc(input_ch*input_h*input_w, sizeof(int16_t));
    int8_t *weight_beco = (int8_t *)allocator->calloc(output_ch*kernel_y*kernel_x, sizeof(int8_t));
    int8_t *weight_cmsis = (int8_t *)allocator->calloc(output_ch*kernel_y*kernel_x, sizeof(int8_t));
    int32_t *bias_beco = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int64_t *bias_cmsis = (int64_t *)allocator->calloc(output_ch, sizeof(int64_t));
    int32_t *multiplier = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));
    int32_t *shift = (int32_t *)allocator->calloc(output_ch, sizeof(int32_t));

    int16_t *output_beco = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis_chw = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_beco, input_ch*input_h*input_w);
    beco_vec_fill_random_i8(weight_beco, output_ch*kernel_y*kernel_x);
    for (int i = 0; i < output_ch; i++) {
        multiplier[i] = NN_Q31_MAX;
        shift[i] = -8;
        bias_beco[i] = 500 * (i % 50 - 25);
        bias_cmsis[i] = 500 * (i % 50 - 25);
    }

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params = {
        0, 0, 1,
        { stride_x, stride_y },
        { padding_x, padding_y },
        { 1, 1 },
        { NN_Q15_MIN, NN_Q15_MAX }
    };
    cmsis_nn_per_channel_quant_params quant_params = { multiplier, shift };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_nx3_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_depthwise_conv_nx3_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_beco,
        &filter_dims, weight_beco, &bias_dims, bias_beco, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_depthwise_conv_nx3_s16");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    chw2hwc(input_beco, input_cmsis, input_w, input_h, input_ch);
    chw2hwc(weight_beco, weight_cmsis, kernel_x, kernel_y, output_ch);
    buf_size = arm_depthwise_conv_fast_s16_get_buffer_size(&input_dims, &filter_dims);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_depthwise_conv_fast_s16(
        &ctx, &conv_params, &quant_params, &input_dims, input_cmsis,
        &filter_dims, weight_cmsis, &bias_dims, bias_cmsis, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_depthwise_conv_fast_s16");
    allocator->free(ctx.buf);
    hwc2chw(output_cmsis, output_cmsis_chw, output_w, output_h, output_ch);

    // Compare reference to beco
    bool match = true;
    for (int i = 0; i < output_ch*output_h*output_w; i++) {
        if (abs(output_beco[i] - output_cmsis_chw[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        TRACE(3, "Beco result MATCH Reference");
    }
    else {
        TRACE(3, "Beco result doesn't match Reference");
    }

    allocator->free(input_beco);
    allocator->free(input_cmsis);
    allocator->free(weight_beco);
    allocator->free(weight_cmsis);
    allocator->free(bias_beco);
    allocator->free(bias_cmsis);
    allocator->free(multiplier);
    allocator->free(shift);
    allocator->free(output_beco);
    allocator->free(output_cmsis);
    allocator->free(output_cmsis_chw);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_avgpool_s8(const int input_ch,
                        const int input_h,
                        const int input_w,
                        const int output_ch,
                        const int output_h,
                        const int output_w,
                        const int kernel_x,
                        const int kernel_y,
                        const int padding_x,
                        const int padding_y,
                        const int stride_x,
                        const int stride_y,
                        custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int8_t *input_data = (int8_t *)allocator->calloc(input_h*input_w*input_ch, sizeof(int8_t));
    int8_t *output_beco = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_data, input_h*input_w*input_ch);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params = {
        { stride_x, stride_y },
        { padding_x, padding_y },
        { NN_Q7_MIN, NN_Q7_MAX }
    };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s8_get_buffer_size(output_w, output_ch);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_avgpool_s8(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_avgpool_s8");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    buf_size = arm_avgpool_s8_get_buffer_size(output_w, output_ch);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_avgpool_s8(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_avgpool_s8");
    allocator->free(ctx.buf);

    // Compare reference to beco
    if (memcmp(output_beco, output_cmsis, output_h*output_w*output_ch*sizeof(int8_t)) != 0) {
        TRACE(3, "Beco result doesn't match Reference");
    } else {
        TRACE(3, "Beco result MATCH Reference");
    }

    allocator->free(input_data);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_avgpool_s16(const int input_ch,
                         const int input_h,
                         const int input_w,
                         const int output_ch,
                         const int output_h,
                         const int output_w,
                         const int kernel_x,
                         const int kernel_y,
                         const int padding_x,
                         const int padding_y,
                         const int stride_x,
                         const int stride_y,
                         custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int16_t *input_data = (int16_t *)allocator->calloc(input_h*input_w*input_ch, sizeof(int16_t));
    int16_t *output_beco = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, input_h*input_w*input_ch);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params = {
        { stride_x, stride_y },
        { padding_x, padding_y },
        { NN_Q15_MIN, NN_Q15_MAX }
    };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s16_get_buffer_size(output_w, output_ch);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(1);
    beco_avgpool_s16(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_avgpool_s16");
    allocator->free(ctx.buf);

    /*-------------------------- cmsis --------------------------*/
    buf_size = arm_avgpool_s16_get_buffer_size(output_w, output_ch);
    ctx.buf = allocator->malloc(buf_size);
    ctx.size = buf_size;

    BECO_GET_TIME_ENTER(2);
    arm_avgpool_s16(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_avgpool_s16");
    allocator->free(ctx.buf);

    // Compare reference to beco
    if (memcmp(output_beco, output_cmsis, output_h*output_w*output_ch*sizeof(int16_t)) != 0) {
        TRACE(3, "Beco result doesn't match Reference");
    } else {
        TRACE(3, "Beco result MATCH Reference");
    }

    allocator->free(input_data);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_maxpool_s8(const int input_ch,
                        const int input_h,
                        const int input_w,
                        const int output_ch,
                        const int output_h,
                        const int output_w,
                        const int kernel_x,
                        const int kernel_y,
                        const int padding_x,
                        const int padding_y,
                        const int stride_x,
                        const int stride_y,
                        custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int8_t *input_data = (int8_t *)allocator->calloc(input_h*input_w*input_ch, sizeof(int8_t));
    int8_t *output_beco = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));
    int8_t *output_cmsis = (int8_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int8_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_data, input_h*input_w*input_ch);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params = {
        { stride_x, stride_y },
        { padding_x, padding_y },
        { NN_Q7_MIN, NN_Q7_MAX }
    };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    BECO_GET_TIME_ENTER(1);
    beco_max_pool_s8(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_max_pool_s8");

    /*-------------------------- cmsis --------------------------*/
    BECO_GET_TIME_ENTER(2);
    arm_max_pool_s8(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_max_pool_s8");

    // Compare reference to beco
    if (memcmp(output_beco, output_cmsis, output_h*output_w*output_ch*sizeof(int8_t)) != 0) {
        TRACE(3, "Beco result doesn't match Reference");
    } else {
        TRACE(3, "Beco result MATCH Reference");
    }

    allocator->free(input_data);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void compare_maxpool_s16(const int input_ch,
                         const int input_h,
                         const int input_w,
                         const int output_ch,
                         const int output_h,
                         const int output_w,
                         const int kernel_x,
                         const int kernel_y,
                         const int padding_x,
                         const int padding_y,
                         const int stride_x,
                         const int stride_y,
                         custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- input=%d*%d*%d, output=%d*%d*%d, kernel=%d*%d",
        input_ch, input_h, input_w, output_ch, output_h, output_w, kernel_y, kernel_x);
    TRACE(3, "---------- padding=(%d,%d), stride=(%d,%d)",
        padding_y, padding_x, stride_y, stride_x);
    int16_t *input_data = (int16_t *)allocator->calloc(input_h*input_w*input_ch, sizeof(int16_t));
    int16_t *output_beco = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));
    int16_t *output_cmsis = (int16_t *)allocator->calloc(output_h*output_w*output_ch, sizeof(int16_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, input_h*input_w*input_ch);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params = {
        { stride_x, stride_y },
        { padding_x, padding_y },
        { NN_Q15_MIN, NN_Q15_MAX }
    };
    cmsis_nn_dims input_dims = { 1, input_h, input_w, input_ch };
    cmsis_nn_dims filter_dims = { 1, kernel_y, kernel_x, 1 };
    cmsis_nn_dims output_dims = { 1, output_h, output_w, output_ch };

    /*-------------------------- beco_nn --------------------------*/
    BECO_GET_TIME_ENTER(1);
    beco_max_pool_s16(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_beco);
    BECO_GET_TIME_EXIT(1, "beco_max_pool_s16");

    /*-------------------------- cmsis --------------------------*/
    BECO_GET_TIME_ENTER(2);
    arm_max_pool_s16(
        &ctx, &pool_params, &input_dims, input_data,
        &filter_dims, &output_dims, output_cmsis);
    BECO_GET_TIME_EXIT(2, "arm_max_pool_s16");

    // Compare reference to beco
    if (memcmp(output_beco, output_cmsis, output_h*output_w*output_ch*sizeof(int16_t)) != 0) {
        TRACE(3, "Beco result doesn't match Reference");
    } else {
        TRACE(3, "Beco result MATCH Reference");
    }

    allocator->free(input_data);
    allocator->free(output_beco);
    allocator->free(output_cmsis);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_gru_s16_performance(const int num_times,
                              const int num_batches,
                              const int num_inputs,
                              const int num_outputs,
                              const int num_layers,
                              const bool is_pertensor,
                              custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- times=%d, batches=%d, inputs=%d, outputs=%d, layers=%d",
        num_times, num_batches, num_inputs, num_outputs, num_layers);
    int16_t *input_data = (int16_t *)allocator->calloc(num_times*num_batches*num_inputs, sizeof(int16_t));
    int16_t *output_data = (int16_t *)allocator->calloc(num_times*num_batches*num_outputs, sizeof(int16_t));
    int16_t *hidden_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int32_t buf_size = beco_gru_s16_get_buffer_size(num_batches, num_inputs, num_outputs);
    int16_t *scratch_buffers = (int16_t *)allocator->malloc(buf_size);

    int8_t *input_weights_0 = (int8_t *)allocator->calloc(num_inputs*3*num_outputs, sizeof(int8_t));
    int8_t *recurrent_weights = (int8_t *)allocator->calloc(num_outputs*3*num_outputs*num_layers, sizeof(int8_t));
    int32_t *input_bias = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));

    int requant_num = is_pertensor ? num_layers : 3*num_outputs*num_layers;
    int32_t *input_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, num_times*num_batches*num_inputs);
    beco_vec_fill_random_i8(input_weights_0, num_inputs*3*num_outputs);
    beco_vec_fill_random_i8(recurrent_weights, num_outputs*3*num_outputs*num_layers);
    for (int i = 0; i < 3*num_outputs*num_layers; i++) {
        input_bias[i] = i % 100 - 50;
        recurrent_bias[i] = i % 100 - 50;
    }
    for (int i = 0; i < requant_num; i++) {
        input_multiplier[i] = NN_Q31_MAX;
        input_shift[i] = -8;
        recurrent_multiplier[i] = NN_Q31_MAX;
        recurrent_shift[i] = -8;
    }

    /*-------------------------- beco_nn --------------------------*/
    if (is_pertensor) {
        BECO_GET_TIME_ENTER(1);
        beco_gru_s16_pt(
            input_data, input_weights_0, NULL, recurrent_weights,
            num_times, num_batches, num_inputs, num_outputs, num_layers,
            input_bias, recurrent_bias,
            input_multiplier, input_shift,
            recurrent_multiplier, recurrent_shift,
            scratch_buffers, hidden_state, output_data);
        BECO_GET_TIME_EXIT(1, "beco_gru_s16_pt");
    } else {
        BECO_GET_TIME_ENTER(1);
        beco_gru_s16_pc(
            input_data, input_weights_0, NULL, recurrent_weights,
            num_times, num_batches, num_inputs, num_outputs, num_layers,
            input_bias, recurrent_bias,
            input_multiplier, input_shift,
            recurrent_multiplier, recurrent_shift,
            scratch_buffers, hidden_state, output_data);
        BECO_GET_TIME_EXIT(1, "beco_gru_s16_pc");
    }

    allocator->free(input_data);
    allocator->free(output_data);
    allocator->free(hidden_state);
    allocator->free(scratch_buffers);
    allocator->free(input_weights_0);
    allocator->free(recurrent_weights);
    allocator->free(input_bias);
    allocator->free(recurrent_bias);
    allocator->free(input_multiplier);
    allocator->free(input_shift);
    allocator->free(recurrent_multiplier);
    allocator->free(recurrent_shift);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_lstm_s16_performance(const int num_times,
                               const int num_batches,
                               const int num_inputs,
                               const int num_outputs,
                               const int num_layers,
                               const bool is_pertensor,
                               custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- times=%d, batches=%d, inputs=%d, outputs=%d, layers=%d",
        num_times, num_batches, num_inputs, num_outputs, num_layers);
    int16_t *input_data = (int16_t *)allocator->calloc(num_times*num_batches*num_inputs, sizeof(int16_t));
    int16_t *output_data = (int16_t *)allocator->calloc(num_times*num_batches*num_outputs, sizeof(int16_t));
    int16_t *hidden_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int16_t *cell_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(num_batches, num_inputs, num_outputs);
    int16_t *scratch_buffers = (int16_t *)allocator->malloc(buf_size);

    int8_t *input_weights_0 = (int8_t *)allocator->calloc(num_inputs*4*num_outputs, sizeof(int8_t));
    int8_t *recurrent_weights = (int8_t *)allocator->calloc(num_outputs*4*num_outputs*num_layers, sizeof(int8_t));
    int32_t *input_bias = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));

    int requant_num = is_pertensor ? num_layers : 4*num_outputs*num_layers;
    int32_t *input_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, num_times*num_batches*num_inputs);
    beco_vec_fill_random_i8(input_weights_0, num_inputs*4*num_outputs);
    beco_vec_fill_random_i8(recurrent_weights, num_outputs*4*num_outputs*num_layers);
    for (int i = 0; i < 4*num_outputs*num_layers; i++) {
        input_bias[i] = i % 100 - 50;
        recurrent_bias[i] = i % 100 - 50;
    }
    for (int i = 0; i < requant_num; i++) {
        input_multiplier[i] = NN_Q31_MAX;
        input_shift[i] = -8;
        recurrent_multiplier[i] = NN_Q31_MAX;
        recurrent_shift[i] = -8;
    }

    /*-------------------------- beco_nn --------------------------*/
    if (is_pertensor) {
        BECO_GET_TIME_ENTER(1);
        beco_lstm_s16_pt(
            input_data, input_weights_0, NULL, recurrent_weights,
            num_times, num_batches, num_inputs, num_outputs, num_layers,
            input_bias, recurrent_bias,
            input_multiplier, input_shift,
            recurrent_multiplier, recurrent_shift,
            scratch_buffers, hidden_state, cell_state, output_data);
        BECO_GET_TIME_EXIT(1, "beco_lstm_s16_pt");
    } else {
        BECO_GET_TIME_ENTER(1);
        beco_lstm_s16_pc(
            input_data, input_weights_0, NULL, recurrent_weights,
            num_times, num_batches, num_inputs, num_outputs, num_layers,
            input_bias, recurrent_bias,
            input_multiplier, input_shift,
            recurrent_multiplier, recurrent_shift,
            scratch_buffers, hidden_state, cell_state, output_data);
        BECO_GET_TIME_EXIT(1, "beco_lstm_s16_pc");
    }

    allocator->free(input_data);
    allocator->free(output_data);
    allocator->free(hidden_state);
    allocator->free(cell_state);
    allocator->free(scratch_buffers);
    allocator->free(input_weights_0);
    allocator->free(recurrent_weights);
    allocator->free(input_bias);
    allocator->free(recurrent_bias);
    allocator->free(input_multiplier);
    allocator->free(input_shift);
    allocator->free(recurrent_multiplier);
    allocator->free(recurrent_shift);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_bi_gru_s16_performance(const int num_times,
                                 const int num_batches,
                                 const int num_inputs,
                                 const int num_outputs,
                                 const int num_layers,
                                 custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- times=%d, batches=%d, inputs=%d, outputs=%d, layers=%d",
        num_times, num_batches, num_inputs, num_outputs, num_layers);
    int16_t *input_data = (int16_t *)allocator->calloc(num_times*num_batches*num_inputs, sizeof(int16_t));
    int16_t *output_data = (int16_t *)allocator->calloc(num_times*num_batches*2*num_outputs, sizeof(int16_t));
    int16_t *hidden_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int16_t *hidden_state_reverse = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int32_t buf_size = beco_bi_gru_s16_get_buffer_size(num_times, num_batches, num_inputs, num_outputs);
    int16_t *scratch_buffers = (int16_t *)allocator->malloc(buf_size);

    int8_t *input_weights_0 = (int8_t *)allocator->calloc(num_inputs*3*num_outputs, sizeof(int8_t));
    int8_t *input_weights_0_reverse = (int8_t *)allocator->calloc(num_inputs*3*num_outputs, sizeof(int8_t));
    int8_t *recurrent_weights = (int8_t *)allocator->calloc(num_outputs*3*num_outputs*num_layers, sizeof(int8_t));
    int8_t *recurrent_weights_reverse = (int8_t *)allocator->calloc(num_outputs*3*num_outputs*num_layers, sizeof(int8_t));
    int32_t *input_bias = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));
    int32_t *input_bias_reverse = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias_reverse = (int32_t *)allocator->calloc(3*num_outputs*num_layers, sizeof(int32_t));

    int requant_num = num_layers;
    int32_t *input_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_multiplier_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, num_times*num_batches*num_inputs);
    beco_vec_fill_random_i8(input_weights_0, num_inputs*3*num_outputs);
    beco_vec_fill_random_i8(input_weights_0_reverse, num_inputs*3*num_outputs);
    beco_vec_fill_random_i8(recurrent_weights, num_outputs*3*num_outputs*num_layers);
    beco_vec_fill_random_i8(recurrent_weights_reverse, num_outputs*3*num_outputs*num_layers);
    for (int i = 0; i < 3*num_outputs*num_layers; i++) {
        input_bias[i] = i % 100 - 50;
        input_bias_reverse[i] = i % 100 - 50;
        recurrent_bias[i] = i % 100 - 50;
        recurrent_bias_reverse[i] = i % 100 - 50;
    }
    for (int i = 0; i < requant_num; i++) {
        input_multiplier[i] = NN_Q31_MAX;
        input_multiplier_reverse[i] = NN_Q31_MAX;
        input_shift[i] = -8;
        input_shift_reverse[i] = -8;
        recurrent_multiplier[i] = NN_Q31_MAX;
        recurrent_multiplier_reverse[i] = NN_Q31_MAX;
        recurrent_shift[i] = -8;
        recurrent_shift_reverse[i] = -8;
    }

    /*-------------------------- beco_nn --------------------------*/
    BECO_GET_TIME_ENTER(1);
    beco_bi_gru_s16(
        input_data, input_weights_0, NULL, recurrent_weights,
        input_weights_0_reverse, NULL, recurrent_weights_reverse,
        num_times, num_batches, num_inputs, num_outputs, num_layers,
        input_bias, recurrent_bias,
        input_bias_reverse, recurrent_bias_reverse,
        input_multiplier, input_shift,
        recurrent_multiplier, recurrent_shift,
        input_multiplier_reverse, input_shift_reverse,
        recurrent_multiplier_reverse, recurrent_shift_reverse,
        scratch_buffers, hidden_state, hidden_state_reverse, output_data);
    BECO_GET_TIME_EXIT(1, "beco_bi_gru_s16");

    allocator->free(input_data);
    allocator->free(output_data);
    allocator->free(hidden_state);
    allocator->free(hidden_state_reverse);
    allocator->free(scratch_buffers);
    allocator->free(input_weights_0);
    allocator->free(input_weights_0_reverse);
    allocator->free(recurrent_weights);
    allocator->free(recurrent_weights_reverse);
    allocator->free(input_bias);
    allocator->free(input_bias_reverse);
    allocator->free(recurrent_bias);
    allocator->free(recurrent_bias_reverse);
    allocator->free(input_multiplier);
    allocator->free(input_multiplier_reverse);
    allocator->free(input_shift);
    allocator->free(input_shift_reverse);
    allocator->free(recurrent_multiplier);
    allocator->free(recurrent_multiplier_reverse);
    allocator->free(recurrent_shift);
    allocator->free(recurrent_shift_reverse);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_bi_lstm_s16_performance(const int num_times,
                                  const int num_batches,
                                  const int num_inputs,
                                  const int num_outputs,
                                  const int num_layers,
                                  custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- times=%d, batches=%d, inputs=%d, outputs=%d, layers=%d",
        num_times, num_batches, num_inputs, num_outputs, num_layers);
    int16_t *input_data = (int16_t *)allocator->calloc(num_times*num_batches*num_inputs, sizeof(int16_t));
    int16_t *output_data = (int16_t *)allocator->calloc(num_times*num_batches*2*num_outputs, sizeof(int16_t));
    int16_t *hidden_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int16_t *hidden_state_reverse = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int16_t *cell_state = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int16_t *cell_state_reverse = (int16_t *)allocator->calloc(num_layers*num_batches*num_outputs, sizeof(int16_t));
    int32_t buf_size = beco_bi_lstm_s16_get_buffer_size(num_times, num_batches, num_inputs, num_outputs);
    int16_t *scratch_buffers = (int16_t *)allocator->malloc(buf_size);

    int8_t *input_weights_0 = (int8_t *)allocator->calloc(num_inputs*4*num_outputs, sizeof(int8_t));
    int8_t *input_weights_0_reverse = (int8_t *)allocator->calloc(num_inputs*4*num_outputs, sizeof(int8_t));
    int8_t *recurrent_weights = (int8_t *)allocator->calloc(num_outputs*4*num_outputs*num_layers, sizeof(int8_t));
    int8_t *recurrent_weights_reverse = (int8_t *)allocator->calloc(num_outputs*4*num_outputs*num_layers, sizeof(int8_t));
    int32_t *input_bias = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));
    int32_t *input_bias_reverse = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));
    int32_t *recurrent_bias_reverse = (int32_t *)allocator->calloc(4*num_outputs*num_layers, sizeof(int32_t));

    int requant_num = num_layers;
    int32_t *input_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_multiplier_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *input_shift_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_multiplier_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));
    int32_t *recurrent_shift_reverse = (int32_t *)allocator->calloc(requant_num, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_data, num_times*num_batches*num_inputs);
    beco_vec_fill_random_i8(input_weights_0, num_inputs*4*num_outputs);
    beco_vec_fill_random_i8(input_weights_0_reverse, num_inputs*4*num_outputs);
    beco_vec_fill_random_i8(recurrent_weights, num_outputs*4*num_outputs*num_layers);
    beco_vec_fill_random_i8(recurrent_weights_reverse, num_outputs*4*num_outputs*num_layers);
    for (int i = 0; i < 4*num_outputs*num_layers; i++) {
        input_bias[i] = i % 100 - 50;
        input_bias_reverse[i] = i % 100 - 50;
        recurrent_bias[i] = i % 100 - 50;
        recurrent_bias_reverse[i] = i % 100 - 50;
    }
    for (int i = 0; i < requant_num; i++) {
        input_multiplier[i] = NN_Q31_MAX;
        input_multiplier_reverse[i] = NN_Q31_MAX;
        input_shift[i] = -8;
        input_shift_reverse[i] = -8;
        recurrent_multiplier[i] = NN_Q31_MAX;
        recurrent_multiplier_reverse[i] = NN_Q31_MAX;
        recurrent_shift[i] = -8;
        recurrent_shift_reverse[i] = -8;
    }

    /*-------------------------- beco_nn --------------------------*/
    BECO_GET_TIME_ENTER(1);
    beco_bi_lstm_s16(
        input_data, input_weights_0, NULL, recurrent_weights,
        input_weights_0_reverse, NULL, recurrent_weights_reverse,
        num_times, num_batches, num_inputs, num_outputs, num_layers,
        input_bias, recurrent_bias,
        input_bias_reverse, recurrent_bias_reverse,
        input_multiplier, input_shift,
        recurrent_multiplier, recurrent_shift,
        input_multiplier_reverse, input_shift_reverse,
        recurrent_multiplier_reverse, recurrent_shift_reverse,
        scratch_buffers, hidden_state, cell_state,
        hidden_state_reverse, cell_state_reverse, output_data);
    BECO_GET_TIME_EXIT(1, "beco_bi_lstm_s16");

    allocator->free(input_data);
    allocator->free(output_data);
    allocator->free(hidden_state);
    allocator->free(hidden_state_reverse);
    allocator->free(cell_state);
    allocator->free(cell_state_reverse);
    allocator->free(scratch_buffers);
    allocator->free(input_weights_0);
    allocator->free(input_weights_0_reverse);
    allocator->free(recurrent_weights);
    allocator->free(recurrent_weights_reverse);
    allocator->free(input_bias);
    allocator->free(input_bias_reverse);
    allocator->free(recurrent_bias);
    allocator->free(recurrent_bias_reverse);
    allocator->free(input_multiplier);
    allocator->free(input_multiplier_reverse);
    allocator->free(input_shift);
    allocator->free(input_shift_reverse);
    allocator->free(recurrent_multiplier);
    allocator->free(recurrent_multiplier_reverse);
    allocator->free(recurrent_shift);
    allocator->free(recurrent_shift_reverse);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_multihead_attention_s8_performance(const int num_batches,
                                             const int num_sequences,
                                             const int num_features,
                                             const int num_heads,
                                             custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- batches=%d, sequences=%d, features=%d, heads=%d",
        num_batches, num_sequences, num_features, num_heads);
    int8_t *input_q = (int8_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int8_t));
    int8_t *input_k = (int8_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int8_t));
    int8_t *input_v = (int8_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int8_t));
    int8_t *output_data = (int8_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int8_t));
    int8_t *attn_weights = (int8_t *)allocator->calloc(num_batches*num_heads*num_sequences*num_sequences, sizeof(int8_t));

    int8_t *in_proj_q_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *in_proj_k_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *in_proj_v_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *out_proj_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int32_t *in_proj_q_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *in_proj_k_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *in_proj_v_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *out_proj_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i8(input_q, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i8(input_k, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i8(input_v, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i8(in_proj_q_weights, num_features*num_features);
    beco_vec_fill_random_i8(in_proj_k_weights, num_features*num_features);
    beco_vec_fill_random_i8(in_proj_v_weights, num_features*num_features);
    beco_vec_fill_random_i8(out_proj_weights, num_features*num_features);
    for (int i = 0; i < num_features; i++) {
        in_proj_q_bias[i] = i % 100 - 50;
        in_proj_k_bias[i] = i % 100 - 50;
        in_proj_v_bias[i] = i % 100 - 50;
        out_proj_bias[i] = i % 100 - 50;
    }

    cmsis_nn_scaling in_proj_q_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling in_proj_k_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling in_proj_v_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_qk_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_attn_weights_requant_params = { 1201603111, 1 };
    cmsis_nn_scaling out_wv_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_requant_params = { NN_Q31_MAX, -8 };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s8_get_buffer_size(num_sequences, num_features);
    void *buffer = allocator->malloc(buf_size);

    BECO_GET_TIME_ENTER(1);
    beco_multi_head_attention_s8(
        input_q, input_k, input_v,
        in_proj_q_weights, in_proj_k_weights, in_proj_v_weights, out_proj_weights,
        in_proj_q_bias, in_proj_k_bias, in_proj_v_bias, out_proj_bias,
        num_batches, num_sequences, num_features, num_heads,
        &in_proj_q_requant_params, &in_proj_k_requant_params,
        &in_proj_v_requant_params, &out_qk_requant_params,
        &out_attn_weights_requant_params, &out_wv_requant_params,
        &out_requant_params, output_data, attn_weights, buffer);
    BECO_GET_TIME_EXIT(1, "beco_multi_head_attention_s8");
    allocator->free(buffer);

    allocator->free(input_q);
    allocator->free(input_k);
    allocator->free(input_v);
    allocator->free(output_data);
    allocator->free(attn_weights);
    allocator->free(in_proj_q_weights);
    allocator->free(in_proj_k_weights);
    allocator->free(in_proj_v_weights);
    allocator->free(out_proj_weights);
    allocator->free(in_proj_q_bias);
    allocator->free(in_proj_k_bias);
    allocator->free(in_proj_v_bias);
    allocator->free(out_proj_bias);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}

void beco_multihead_attention_s16_performance(const int num_batches,
                                              const int num_sequences,
                                              const int num_features,
                                              const int num_heads,
                                              custom_allocator *allocator)
{
    TRACE(3, "---------- %s start ----------", __func__);
    TRACE(3, "---------- batches=%d, sequences=%d, features=%d, heads=%d",
        num_batches, num_sequences, num_features, num_heads);
    int16_t *input_q = (int16_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int16_t));
    int16_t *input_k = (int16_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int16_t));
    int16_t *input_v = (int16_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int16_t));
    int16_t *output_data = (int16_t *)allocator->calloc(num_batches*num_sequences*num_features, sizeof(int16_t));
    int16_t *attn_weights = (int16_t *)allocator->calloc(num_batches*num_heads*num_sequences*num_sequences, sizeof(int16_t));

    int8_t *in_proj_q_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *in_proj_k_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *in_proj_v_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int8_t *out_proj_weights = (int8_t *)allocator->calloc(num_features*num_features, sizeof(int8_t));
    int32_t *in_proj_q_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *in_proj_k_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *in_proj_v_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));
    int32_t *out_proj_bias = (int32_t *)allocator->calloc(num_features, sizeof(int32_t));

    // Fill input data
    beco_set_random_seed(1);
    beco_vec_fill_random_i16(input_q, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i16(input_k, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i16(input_v, num_batches*num_sequences*num_features);
    beco_vec_fill_random_i8(in_proj_q_weights, num_features*num_features);
    beco_vec_fill_random_i8(in_proj_k_weights, num_features*num_features);
    beco_vec_fill_random_i8(in_proj_v_weights, num_features*num_features);
    beco_vec_fill_random_i8(out_proj_weights, num_features*num_features);
    for (int i = 0; i < num_features; i++) {
        in_proj_q_bias[i] = i % 100 - 50;
        in_proj_k_bias[i] = i % 100 - 50;
        in_proj_v_bias[i] = i % 100 - 50;
        out_proj_bias[i] = i % 100 - 50;
    }

    cmsis_nn_scaling in_proj_q_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling in_proj_k_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling in_proj_v_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_qk_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_attn_weights_requant_params = { 1201603111, 1 };
    cmsis_nn_scaling out_wv_requant_params = { NN_Q31_MAX, -8 };
    cmsis_nn_scaling out_requant_params = { NN_Q31_MAX, -8 };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(num_sequences, num_features);
    void *buffer = allocator->malloc(buf_size);

    BECO_GET_TIME_ENTER(1);
    beco_multi_head_attention_s16(
        input_q, input_k, input_v,
        in_proj_q_weights, in_proj_k_weights, in_proj_v_weights, out_proj_weights,
        in_proj_q_bias, in_proj_k_bias, in_proj_v_bias, out_proj_bias,
        num_batches, num_sequences, num_features, num_heads,
        &in_proj_q_requant_params, &in_proj_k_requant_params,
        &in_proj_v_requant_params, &out_qk_requant_params,
        &out_attn_weights_requant_params, &out_wv_requant_params,
        &out_requant_params, output_data, attn_weights, buffer);
    BECO_GET_TIME_EXIT(1, "beco_multi_head_attention_s16");
    allocator->free(buffer);

    allocator->free(input_q);
    allocator->free(input_k);
    allocator->free(input_v);
    allocator->free(output_data);
    allocator->free(attn_weights);
    allocator->free(in_proj_q_weights);
    allocator->free(in_proj_k_weights);
    allocator->free(in_proj_v_weights);
    allocator->free(out_proj_weights);
    allocator->free(in_proj_q_bias);
    allocator->free(in_proj_k_bias);
    allocator->free(in_proj_v_bias);
    allocator->free(out_proj_bias);

    TRACE(3, "---------- %s finished ----------\n", __func__);
}


void beco_performance_test(void)
{
    med_heap_init(beco_test_heap_buff, BECO_TEST_HEAP_BUFF_SIZE);
    custom_allocator *allocator = default_allocator();

    compare_fully_connected_s8(128, 512, allocator);
    compare_fully_connected_s8(128, 257, allocator);
    compare_fully_connected_s16(128, 512, allocator);
    compare_fully_connected_s16(128, 257, allocator);

    compare_convolve_s8(8, 4, 64, 64, 4, 64, 3, 3, 1, 1, 1, 1, 1, 1, allocator);
    compare_convolve_s8(8, 6, 66, 64, 4, 64, 3, 3, 1, 1, 1, 1, 2, 2, allocator);
    compare_convolve_s8(8, 1, 64, 64, 1, 64, 1, 3, 0, 1, 1, 1, 1, 1, allocator);
    compare_convolve_s16(8, 4, 64, 64, 4, 64, 3, 3, 1, 1, 1, 1, 1, 1, allocator);
    compare_convolve_s16(8, 6, 66, 64, 4, 64, 3, 3, 1, 1, 1, 1, 2, 2, allocator);
    compare_convolve_s16(8, 1, 64, 64, 1, 64, 1, 3, 0, 1, 1, 1, 1, 1, allocator);

    compare_convolve_1x1_s8(32, 3, 64, 64, 3, 64, allocator);
    compare_convolve_1x1_s16(32, 3, 64, 64, 3, 64, allocator);

    compare_depthwise_conv_nx3_s8(2, 64, 32, 2, 64, 32, 3, 3, 1, 1, 1, 1, allocator);
    compare_depthwise_conv_nx3_s8(2, 64, 32, 2, 64, 16, 3, 3, 1, 1, 2, 1, allocator);
    compare_depthwise_conv_nx3_s16(2, 64, 32, 2, 64, 32, 3, 3, 1, 1, 1, 1, allocator);
    compare_depthwise_conv_nx3_s16(2, 64, 32, 2, 64, 16, 3, 3, 1, 1, 2, 1, allocator);

    compare_avgpool_s8(64, 8, 8, 64, 4, 4, 2, 2, 0, 0, 2, 2, allocator);
    compare_avgpool_s16(64, 8, 8, 64, 4, 4, 2, 2, 0, 0, 2, 2, allocator);
    compare_maxpool_s8(64, 8, 8, 64, 4, 4, 2, 2, 0, 0, 2, 2, allocator);
    compare_maxpool_s16(64, 8, 8, 64, 4, 4, 2, 2, 0, 0, 2, 2, allocator);

    beco_gru_s16_performance(1, 1, 16, 32, 1, true, allocator);
    beco_gru_s16_performance(1, 4, 16, 32, 1, true, allocator);
    beco_gru_s16_performance(1, 1, 16, 32, 1, false, allocator);
    beco_gru_s16_performance(1, 4, 16, 32, 1, false, allocator);

    beco_lstm_s16_performance(1, 1, 16, 32, 1, true, allocator);
    beco_lstm_s16_performance(1, 4, 16, 32, 1, true, allocator);
    beco_lstm_s16_performance(1, 1, 16, 32, 1, false, allocator);
    beco_lstm_s16_performance(1, 4, 16, 32, 1, false, allocator);

    beco_bi_gru_s16_performance(1, 1, 16, 32, 1, allocator);
    beco_bi_gru_s16_performance(1, 4, 16, 32, 1, allocator);

    beco_bi_lstm_s16_performance(1, 1, 16, 32, 1, allocator);
    beco_bi_lstm_s16_performance(1, 4, 16, 32, 1, allocator);

    beco_multihead_attention_s8_performance(2, 8, 32, 4, allocator);
    beco_multihead_attention_s16_performance(2, 8, 32, 4, allocator);
}
