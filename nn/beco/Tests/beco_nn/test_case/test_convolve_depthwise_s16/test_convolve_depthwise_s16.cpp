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
#include "beco_print_matrix.hpp"
#include "beco_nn/naive_nnfunctions.h"

#include "depthwise_conv_s16_test01.h"
#include "depthwise_conv_s16_test02.h"
#include "depthwise_conv_s16_test03.h"
#include "depthwise_conv_s16_test04.h"
#include "depthwise_conv_s16_test05.h"

// #define PRINT_RESULTS

BecoTestResult convolve_depthwise_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, DEPTH_S16_TEST01_INPUT_H, DEPTH_S16_TEST01_INPUT_W, DEPTH_S16_TEST01_INPUT_CH
    };
    cmsis_nn_dims filter_dims = {
        1, DEPTH_S16_TEST01_KERNEL_Y, DEPTH_S16_TEST01_KERNEL_X, 1
    };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = {
        1, DEPTH_S16_TEST01_OUTPUT_H, DEPTH_S16_TEST01_OUTPUT_W, DEPTH_S16_TEST01_OUTPUT_CH
    };

    conv_params.padding.w = DEPTH_S16_TEST01_PADDING_X;
    conv_params.padding.h = DEPTH_S16_TEST01_PADDING_Y;
    conv_params.stride.w = DEPTH_S16_TEST01_STRIDE_X;
    conv_params.stride.h = DEPTH_S16_TEST01_STRIDE_Y;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.ch_mult = 1;
    conv_params.input_offset = DEPTH_S16_TEST01_INPUT_OFFSET;
    conv_params.output_offset = DEPTH_S16_TEST01_OUTPUT_OFFSET;
    conv_params.activation.min = NN_Q15_MIN;
    conv_params.activation.max = NN_Q15_MAX;
    quant_params.multiplier = depth_s16_test01_multiplier;;
    quant_params.shift = depth_s16_test01_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_wrapper_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[DEPTH_S16_TEST01_OUTPUT_CH*DEPTH_S16_TEST01_OUTPUT_H*DEPTH_S16_TEST01_OUTPUT_W];

    arm_cmsis_nn_status beco_res = beco_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test01_beco_input, &filter_dims, depth_s16_test01_beco_weight,
            &bias_dims, depth_s16_test01_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[DEPTH_S16_TEST01_OUTPUT_CH*DEPTH_S16_TEST01_OUTPUT_H*DEPTH_S16_TEST01_OUTPUT_W];
    buf_size = arm_depthwise_conv_wrapper_s16_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test01_cmsis_input, &filter_dims, depth_s16_test01_cmsis_weight,
            &bias_dims, depth_s16_test01_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }
    CMSIS_Output_Transform(out_cmsis, DEPTH_S16_TEST01_OUTPUT_CH, DEPTH_S16_TEST01_OUTPUT_W, DEPTH_S16_TEST01_OUTPUT_H);

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = DEPTH_S16_TEST01_OUTPUT_CH;
    int cols = DEPTH_S16_TEST01_OUTPUT_H * DEPTH_S16_TEST01_OUTPUT_W;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < DEPTH_S16_TEST01_OUTPUT_CH*DEPTH_S16_TEST01_OUTPUT_H*DEPTH_S16_TEST01_OUTPUT_W; i++) {
        if (abs(out_beco[i] - out_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        SET_SUCCESS(result);
    }
    else {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    }

    return result;
}

BecoTestResult convolve_depthwise_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, DEPTH_S16_TEST02_INPUT_H, DEPTH_S16_TEST02_INPUT_W, DEPTH_S16_TEST02_INPUT_CH
    };
    cmsis_nn_dims filter_dims = {
        1, DEPTH_S16_TEST02_KERNEL_Y, DEPTH_S16_TEST02_KERNEL_X, 1
    };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = {
        1, DEPTH_S16_TEST02_OUTPUT_H, DEPTH_S16_TEST02_OUTPUT_W, DEPTH_S16_TEST02_OUTPUT_CH
    };

    conv_params.padding.w = DEPTH_S16_TEST02_PADDING_X;
    conv_params.padding.h = DEPTH_S16_TEST02_PADDING_Y;
    conv_params.stride.w = DEPTH_S16_TEST02_STRIDE_X;
    conv_params.stride.h = DEPTH_S16_TEST02_STRIDE_Y;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.ch_mult = 1;
    conv_params.input_offset = DEPTH_S16_TEST02_INPUT_OFFSET;
    conv_params.output_offset = DEPTH_S16_TEST02_OUTPUT_OFFSET;
    conv_params.activation.min = NN_Q15_MIN;
    conv_params.activation.max = NN_Q15_MAX;
    quant_params.multiplier = depth_s16_test02_multiplier;;
    quant_params.shift = depth_s16_test02_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_wrapper_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[DEPTH_S16_TEST02_OUTPUT_CH*DEPTH_S16_TEST02_OUTPUT_H*DEPTH_S16_TEST02_OUTPUT_W];

    arm_cmsis_nn_status beco_res = beco_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test02_beco_input, &filter_dims, depth_s16_test02_beco_weight,
            &bias_dims, depth_s16_test02_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[DEPTH_S16_TEST02_OUTPUT_CH*DEPTH_S16_TEST02_OUTPUT_H*DEPTH_S16_TEST02_OUTPUT_W];
    buf_size = arm_depthwise_conv_wrapper_s16_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test02_cmsis_input, &filter_dims, depth_s16_test02_cmsis_weight,
            &bias_dims, depth_s16_test02_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }
    CMSIS_Output_Transform(out_cmsis, DEPTH_S16_TEST02_OUTPUT_CH, DEPTH_S16_TEST02_OUTPUT_W, DEPTH_S16_TEST02_OUTPUT_H);

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = DEPTH_S16_TEST02_OUTPUT_CH;
    int cols = DEPTH_S16_TEST02_OUTPUT_H * DEPTH_S16_TEST02_OUTPUT_W;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < DEPTH_S16_TEST02_OUTPUT_CH*DEPTH_S16_TEST02_OUTPUT_H*DEPTH_S16_TEST02_OUTPUT_W; i++) {
        if (abs(out_beco[i] - out_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        SET_SUCCESS(result);
    }
    else {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    }

    return result;
}

BecoTestResult convolve_depthwise_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, DEPTH_S16_TEST03_INPUT_H, DEPTH_S16_TEST03_INPUT_W, DEPTH_S16_TEST03_INPUT_CH
    };
    cmsis_nn_dims filter_dims = {
        1, DEPTH_S16_TEST03_KERNEL_Y, DEPTH_S16_TEST03_KERNEL_X, 1
    };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = {
        1, DEPTH_S16_TEST03_OUTPUT_H, DEPTH_S16_TEST03_OUTPUT_W, DEPTH_S16_TEST03_OUTPUT_CH
    };

    conv_params.padding.w = DEPTH_S16_TEST03_PADDING_X;
    conv_params.padding.h = DEPTH_S16_TEST03_PADDING_Y;
    conv_params.stride.w = DEPTH_S16_TEST03_STRIDE_X;
    conv_params.stride.h = DEPTH_S16_TEST03_STRIDE_Y;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.ch_mult = 1;
    conv_params.input_offset = DEPTH_S16_TEST03_INPUT_OFFSET;
    conv_params.output_offset = DEPTH_S16_TEST03_OUTPUT_OFFSET;
    conv_params.activation.min = NN_Q15_MIN;
    conv_params.activation.max = NN_Q15_MAX;
    quant_params.multiplier = depth_s16_test03_multiplier;;
    quant_params.shift = depth_s16_test03_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_wrapper_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[DEPTH_S16_TEST03_OUTPUT_CH*DEPTH_S16_TEST03_OUTPUT_H*DEPTH_S16_TEST03_OUTPUT_W];

    arm_cmsis_nn_status beco_res = beco_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test03_beco_input, &filter_dims, depth_s16_test03_beco_weight,
            &bias_dims, depth_s16_test03_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[DEPTH_S16_TEST03_OUTPUT_CH*DEPTH_S16_TEST03_OUTPUT_H*DEPTH_S16_TEST03_OUTPUT_W];
    buf_size = arm_depthwise_conv_wrapper_s16_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test03_cmsis_input, &filter_dims, depth_s16_test03_cmsis_weight,
            &bias_dims, depth_s16_test03_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }
    CMSIS_Output_Transform(out_cmsis, DEPTH_S16_TEST03_OUTPUT_CH, DEPTH_S16_TEST03_OUTPUT_W, DEPTH_S16_TEST03_OUTPUT_H);

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = DEPTH_S16_TEST03_OUTPUT_CH;
    int cols = DEPTH_S16_TEST03_OUTPUT_H * DEPTH_S16_TEST03_OUTPUT_W;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < DEPTH_S16_TEST03_OUTPUT_CH*DEPTH_S16_TEST03_OUTPUT_H*DEPTH_S16_TEST03_OUTPUT_W; i++) {
        if (abs(out_beco[i] - out_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        SET_SUCCESS(result);
    }
    else {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    }

    return result;
}

BecoTestResult convolve_depthwise_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, DEPTH_S16_TEST04_INPUT_H, DEPTH_S16_TEST04_INPUT_W, DEPTH_S16_TEST04_INPUT_CH
    };
    cmsis_nn_dims filter_dims = {
        1, DEPTH_S16_TEST04_KERNEL_Y, DEPTH_S16_TEST04_KERNEL_X, 1
    };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = {
        1, DEPTH_S16_TEST04_OUTPUT_H, DEPTH_S16_TEST04_OUTPUT_W, DEPTH_S16_TEST04_OUTPUT_CH
    };

    conv_params.padding.w = DEPTH_S16_TEST04_PADDING_X;
    conv_params.padding.h = DEPTH_S16_TEST04_PADDING_Y;
    conv_params.stride.w = DEPTH_S16_TEST04_STRIDE_X;
    conv_params.stride.h = DEPTH_S16_TEST04_STRIDE_Y;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.ch_mult = 1;
    conv_params.input_offset = DEPTH_S16_TEST04_INPUT_OFFSET;
    conv_params.output_offset = DEPTH_S16_TEST04_OUTPUT_OFFSET;
    conv_params.activation.min = NN_Q15_MIN;
    conv_params.activation.max = NN_Q15_MAX;
    quant_params.multiplier = depth_s16_test04_multiplier;;
    quant_params.shift = depth_s16_test04_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_wrapper_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[DEPTH_S16_TEST04_OUTPUT_CH*DEPTH_S16_TEST04_OUTPUT_H*DEPTH_S16_TEST04_OUTPUT_W];

    arm_cmsis_nn_status beco_res = beco_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test04_beco_input, &filter_dims, depth_s16_test04_beco_weight,
            &bias_dims, depth_s16_test04_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[DEPTH_S16_TEST04_OUTPUT_CH*DEPTH_S16_TEST04_OUTPUT_H*DEPTH_S16_TEST04_OUTPUT_W];
    buf_size = arm_depthwise_conv_wrapper_s16_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test04_cmsis_input, &filter_dims, depth_s16_test04_cmsis_weight,
            &bias_dims, depth_s16_test04_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }
    CMSIS_Output_Transform(out_cmsis, DEPTH_S16_TEST04_OUTPUT_CH, DEPTH_S16_TEST04_OUTPUT_W, DEPTH_S16_TEST04_OUTPUT_H);

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = DEPTH_S16_TEST04_OUTPUT_CH;
    int cols = DEPTH_S16_TEST04_OUTPUT_H * DEPTH_S16_TEST04_OUTPUT_W;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < DEPTH_S16_TEST04_OUTPUT_CH*DEPTH_S16_TEST04_OUTPUT_H*DEPTH_S16_TEST04_OUTPUT_W; i++) {
        if (abs(out_beco[i] - out_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        SET_SUCCESS(result);
    }
    else {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    }

    return result;
}

BecoTestResult convolve_depthwise_s16_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Conv params
    cmsis_nn_context ctx;
    cmsis_nn_dw_conv_params conv_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, DEPTH_S16_TEST05_INPUT_H, DEPTH_S16_TEST05_INPUT_W, DEPTH_S16_TEST05_INPUT_CH
    };
    cmsis_nn_dims filter_dims = {
        1, DEPTH_S16_TEST05_KERNEL_Y, DEPTH_S16_TEST05_KERNEL_X, 1
    };
    cmsis_nn_dims bias_dims = { 1, 1, 1, 1 };
    cmsis_nn_dims output_dims = {
        1, DEPTH_S16_TEST05_OUTPUT_H, DEPTH_S16_TEST05_OUTPUT_W, DEPTH_S16_TEST05_OUTPUT_CH
    };

    conv_params.padding.w = DEPTH_S16_TEST05_PADDING_X;
    conv_params.padding.h = DEPTH_S16_TEST05_PADDING_Y;
    conv_params.stride.w = DEPTH_S16_TEST05_STRIDE_X;
    conv_params.stride.h = DEPTH_S16_TEST05_STRIDE_Y;
    conv_params.dilation.w = 1;
    conv_params.dilation.h = 1;
    conv_params.ch_mult = 1;
    conv_params.input_offset = DEPTH_S16_TEST05_INPUT_OFFSET;
    conv_params.output_offset = DEPTH_S16_TEST05_OUTPUT_OFFSET;
    conv_params.activation.min = NN_Q15_MIN;
    conv_params.activation.max = NN_Q15_MAX;
    quant_params.multiplier = depth_s16_test05_multiplier;;
    quant_params.shift = depth_s16_test05_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_depthwise_conv_wrapper_s16_get_buffer_size(
        &input_dims, &output_dims, &conv_params, &filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[DEPTH_S16_TEST05_OUTPUT_CH*DEPTH_S16_TEST05_OUTPUT_H*DEPTH_S16_TEST05_OUTPUT_W];

    arm_cmsis_nn_status beco_res = beco_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test05_beco_input, &filter_dims, depth_s16_test05_beco_weight,
            &bias_dims, depth_s16_test05_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[DEPTH_S16_TEST05_OUTPUT_CH*DEPTH_S16_TEST05_OUTPUT_H*DEPTH_S16_TEST05_OUTPUT_W];
    buf_size = arm_depthwise_conv_wrapper_s16_get_buffer_size(
        &conv_params, &input_dims, &filter_dims, &output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_depthwise_conv_wrapper_s16(
            &ctx, &conv_params, &quant_params, &input_dims,
            depth_s16_test05_cmsis_input, &filter_dims, depth_s16_test05_cmsis_weight,
            &bias_dims, depth_s16_test05_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }
    CMSIS_Output_Transform(out_cmsis, DEPTH_S16_TEST05_OUTPUT_CH, DEPTH_S16_TEST05_OUTPUT_W, DEPTH_S16_TEST05_OUTPUT_H);

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = DEPTH_S16_TEST05_OUTPUT_CH;
    int cols = DEPTH_S16_TEST05_OUTPUT_H * DEPTH_S16_TEST05_OUTPUT_W;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < DEPTH_S16_TEST05_OUTPUT_CH*DEPTH_S16_TEST05_OUTPUT_H*DEPTH_S16_TEST05_OUTPUT_W; i++) {
        if (abs(out_beco[i] - out_cmsis[i]) > 1) {
            match = false;
            break;
        }
    }
    if (match) {
        SET_SUCCESS(result);
    }
    else {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    }

    return result;
}


void test_convolve_depthwise_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        convolve_depthwise_s16_test01,
        convolve_depthwise_s16_test02,
        convolve_depthwise_s16_test03,
        convolve_depthwise_s16_test04,
        convolve_depthwise_s16_test05
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("convolve_depthwise_s16", test_cases, num_tests);
}
