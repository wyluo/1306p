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

#include "avg_pooling_s16_test01.h"
#include "avg_pooling_s16_test02.h"
#include "avg_pooling_s16_test03.h"
#include "avg_pooling_s16_test04.h"

// #define PRINT_RESULTS

BecoTestResult avg_pooling_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, AVG_POOL_S16_TEST01_INPUT_H, AVG_POOL_S16_TEST01_INPUT_W, AVG_POOL_S16_TEST01_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, AVG_POOL_S16_TEST01_KERNEL_Y, AVG_POOL_S16_TEST01_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, AVG_POOL_S16_TEST01_OUTPUT_H, AVG_POOL_S16_TEST01_OUTPUT_W, AVG_POOL_S16_TEST01_CHANNEL
    };

    pool_params.padding.w = AVG_POOL_S16_TEST01_PADDING_X;
    pool_params.padding.h = AVG_POOL_S16_TEST01_PADDING_Y;
    pool_params.stride.w = AVG_POOL_S16_TEST01_STRIDE_X;
    pool_params.stride.h = AVG_POOL_S16_TEST01_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST01_OUTPUT_W, AVG_POOL_S16_TEST01_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[AVG_POOL_S16_TEST01_OUTPUT_H*AVG_POOL_S16_TEST01_OUTPUT_W*AVG_POOL_S16_TEST01_CHANNEL];

    arm_cmsis_nn_status beco_res = beco_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test01_input_data,
            &filter_dims, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[AVG_POOL_S16_TEST01_OUTPUT_H*AVG_POOL_S16_TEST01_OUTPUT_W*AVG_POOL_S16_TEST01_CHANNEL];
    buf_size = arm_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST01_OUTPUT_W, AVG_POOL_S16_TEST01_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test01_input_data,
            &filter_dims, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = AVG_POOL_S16_TEST01_OUTPUT_H*AVG_POOL_S16_TEST01_OUTPUT_W;
    int cols = AVG_POOL_S16_TEST01_CHANNEL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    if (memcmp(out_beco, out_cmsis, sizeof(out_beco)) != 0) {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    } else {
        SET_SUCCESS(result);
    }

    return result;
}

BecoTestResult avg_pooling_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, AVG_POOL_S16_TEST02_INPUT_H, AVG_POOL_S16_TEST02_INPUT_W, AVG_POOL_S16_TEST02_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, AVG_POOL_S16_TEST02_KERNEL_Y, AVG_POOL_S16_TEST02_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, AVG_POOL_S16_TEST02_OUTPUT_H, AVG_POOL_S16_TEST02_OUTPUT_W, AVG_POOL_S16_TEST02_CHANNEL
    };

    pool_params.padding.w = AVG_POOL_S16_TEST02_PADDING_X;
    pool_params.padding.h = AVG_POOL_S16_TEST02_PADDING_Y;
    pool_params.stride.w = AVG_POOL_S16_TEST02_STRIDE_X;
    pool_params.stride.h = AVG_POOL_S16_TEST02_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST02_OUTPUT_W, AVG_POOL_S16_TEST02_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[AVG_POOL_S16_TEST02_OUTPUT_H*AVG_POOL_S16_TEST02_OUTPUT_W*AVG_POOL_S16_TEST02_CHANNEL];

    arm_cmsis_nn_status beco_res = beco_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test02_input_data,
            &filter_dims, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[AVG_POOL_S16_TEST02_OUTPUT_H*AVG_POOL_S16_TEST02_OUTPUT_W*AVG_POOL_S16_TEST02_CHANNEL];
    buf_size = arm_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST02_OUTPUT_W, AVG_POOL_S16_TEST02_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test02_input_data,
            &filter_dims, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = AVG_POOL_S16_TEST02_OUTPUT_H*AVG_POOL_S16_TEST02_OUTPUT_W;
    int cols = AVG_POOL_S16_TEST02_CHANNEL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    if (memcmp(out_beco, out_cmsis, sizeof(out_beco)) != 0) {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    } else {
        SET_SUCCESS(result);
    }

    return result;
}

BecoTestResult avg_pooling_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, AVG_POOL_S16_TEST03_INPUT_H, AVG_POOL_S16_TEST03_INPUT_W, AVG_POOL_S16_TEST03_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, AVG_POOL_S16_TEST03_KERNEL_Y, AVG_POOL_S16_TEST03_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, AVG_POOL_S16_TEST03_OUTPUT_H, AVG_POOL_S16_TEST03_OUTPUT_W, AVG_POOL_S16_TEST03_CHANNEL
    };

    pool_params.padding.w = AVG_POOL_S16_TEST03_PADDING_X;
    pool_params.padding.h = AVG_POOL_S16_TEST03_PADDING_Y;
    pool_params.stride.w = AVG_POOL_S16_TEST03_STRIDE_X;
    pool_params.stride.h = AVG_POOL_S16_TEST03_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST03_OUTPUT_W, AVG_POOL_S16_TEST03_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[AVG_POOL_S16_TEST03_OUTPUT_H*AVG_POOL_S16_TEST03_OUTPUT_W*AVG_POOL_S16_TEST03_CHANNEL];

    arm_cmsis_nn_status beco_res = beco_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test03_input_data,
            &filter_dims, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[AVG_POOL_S16_TEST03_OUTPUT_H*AVG_POOL_S16_TEST03_OUTPUT_W*AVG_POOL_S16_TEST03_CHANNEL];
    buf_size = arm_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST03_OUTPUT_W, AVG_POOL_S16_TEST03_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test03_input_data,
            &filter_dims, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = AVG_POOL_S16_TEST03_OUTPUT_H*AVG_POOL_S16_TEST03_OUTPUT_W;
    int cols = AVG_POOL_S16_TEST03_CHANNEL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    if (memcmp(out_beco, out_cmsis, sizeof(out_beco)) != 0) {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    } else {
        SET_SUCCESS(result);
    }

    return result;
}

BecoTestResult avg_pooling_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, AVG_POOL_S16_TEST04_INPUT_H, AVG_POOL_S16_TEST04_INPUT_W, AVG_POOL_S16_TEST04_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, AVG_POOL_S16_TEST04_KERNEL_Y, AVG_POOL_S16_TEST04_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, AVG_POOL_S16_TEST04_OUTPUT_H, AVG_POOL_S16_TEST04_OUTPUT_W, AVG_POOL_S16_TEST04_CHANNEL
    };

    pool_params.padding.w = AVG_POOL_S16_TEST04_PADDING_X;
    pool_params.padding.h = AVG_POOL_S16_TEST04_PADDING_Y;
    pool_params.stride.w = AVG_POOL_S16_TEST04_STRIDE_X;
    pool_params.stride.h = AVG_POOL_S16_TEST04_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST04_OUTPUT_W, AVG_POOL_S16_TEST04_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[AVG_POOL_S16_TEST04_OUTPUT_H*AVG_POOL_S16_TEST04_OUTPUT_W*AVG_POOL_S16_TEST04_CHANNEL];

    arm_cmsis_nn_status beco_res = beco_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test04_input_data,
            &filter_dims, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[AVG_POOL_S16_TEST04_OUTPUT_H*AVG_POOL_S16_TEST04_OUTPUT_W*AVG_POOL_S16_TEST04_CHANNEL];
    buf_size = arm_avgpool_s16_get_buffer_size(
        AVG_POOL_S16_TEST04_OUTPUT_W, AVG_POOL_S16_TEST04_CHANNEL);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_avgpool_s16(
            &ctx, &pool_params, &input_dims, avg_pool_s16_test04_input_data,
            &filter_dims, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = AVG_POOL_S16_TEST04_OUTPUT_H*AVG_POOL_S16_TEST04_OUTPUT_W;
    int cols = AVG_POOL_S16_TEST04_CHANNEL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    if (memcmp(out_beco, out_cmsis, sizeof(out_beco)) != 0) {
        SET_FAILURE(result, "Output mismatch between BECO and CMSIS");
    } else {
        SET_SUCCESS(result);
    }

    return result;
}


void test_avg_pooling_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        avg_pooling_s16_test01,
        avg_pooling_s16_test02,
        avg_pooling_s16_test03,
        avg_pooling_s16_test04
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("avg_pooling_s16", test_cases, num_tests);
}
