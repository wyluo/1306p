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

#include "max_pooling_s16_test01.h"
#include "max_pooling_s16_test02.h"
#include "max_pooling_s16_test03.h"
#include "max_pooling_s16_test04.h"

// #define PRINT_RESULTS

BecoTestResult max_pooling_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, MAX_POOL_S16_TEST01_INPUT_H, MAX_POOL_S16_TEST01_INPUT_W, MAX_POOL_S16_TEST01_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, MAX_POOL_S16_TEST01_KERNEL_Y, MAX_POOL_S16_TEST01_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, MAX_POOL_S16_TEST01_OUTPUT_H, MAX_POOL_S16_TEST01_OUTPUT_W, MAX_POOL_S16_TEST01_CHANNEL
    };

    pool_params.padding.w = MAX_POOL_S16_TEST01_PADDING_X;
    pool_params.padding.h = MAX_POOL_S16_TEST01_PADDING_Y;
    pool_params.stride.w = MAX_POOL_S16_TEST01_STRIDE_X;
    pool_params.stride.h = MAX_POOL_S16_TEST01_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int16_t out_beco[MAX_POOL_S16_TEST01_OUTPUT_H*MAX_POOL_S16_TEST01_OUTPUT_W*MAX_POOL_S16_TEST01_CHANNEL];
    arm_cmsis_nn_status beco_res = beco_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test01_input_data,
            &filter_dims, &output_dims, out_beco);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[MAX_POOL_S16_TEST01_OUTPUT_H*MAX_POOL_S16_TEST01_OUTPUT_W*MAX_POOL_S16_TEST01_CHANNEL];
    arm_cmsis_nn_status cmsis_res = arm_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test01_input_data,
            &filter_dims, &output_dims, out_cmsis);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MAX_POOL_S16_TEST01_OUTPUT_H*MAX_POOL_S16_TEST01_OUTPUT_W;
    int cols = MAX_POOL_S16_TEST01_CHANNEL;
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

BecoTestResult max_pooling_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, MAX_POOL_S16_TEST02_INPUT_H, MAX_POOL_S16_TEST02_INPUT_W, MAX_POOL_S16_TEST02_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, MAX_POOL_S16_TEST02_KERNEL_Y, MAX_POOL_S16_TEST02_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, MAX_POOL_S16_TEST02_OUTPUT_H, MAX_POOL_S16_TEST02_OUTPUT_W, MAX_POOL_S16_TEST02_CHANNEL
    };

    pool_params.padding.w = MAX_POOL_S16_TEST02_PADDING_X;
    pool_params.padding.h = MAX_POOL_S16_TEST02_PADDING_Y;
    pool_params.stride.w = MAX_POOL_S16_TEST02_STRIDE_X;
    pool_params.stride.h = MAX_POOL_S16_TEST02_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int16_t out_beco[MAX_POOL_S16_TEST02_OUTPUT_H*MAX_POOL_S16_TEST02_OUTPUT_W*MAX_POOL_S16_TEST02_CHANNEL];
    arm_cmsis_nn_status beco_res = beco_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test02_input_data,
            &filter_dims, &output_dims, out_beco);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[MAX_POOL_S16_TEST02_OUTPUT_H*MAX_POOL_S16_TEST02_OUTPUT_W*MAX_POOL_S16_TEST02_CHANNEL];
    arm_cmsis_nn_status cmsis_res = arm_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test02_input_data,
            &filter_dims, &output_dims, out_cmsis);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MAX_POOL_S16_TEST02_OUTPUT_H*MAX_POOL_S16_TEST02_OUTPUT_W;
    int cols = MAX_POOL_S16_TEST02_CHANNEL;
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

BecoTestResult max_pooling_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, MAX_POOL_S16_TEST03_INPUT_H, MAX_POOL_S16_TEST03_INPUT_W, MAX_POOL_S16_TEST03_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, MAX_POOL_S16_TEST03_KERNEL_Y, MAX_POOL_S16_TEST03_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, MAX_POOL_S16_TEST03_OUTPUT_H, MAX_POOL_S16_TEST03_OUTPUT_W, MAX_POOL_S16_TEST03_CHANNEL
    };

    pool_params.padding.w = MAX_POOL_S16_TEST03_PADDING_X;
    pool_params.padding.h = MAX_POOL_S16_TEST03_PADDING_Y;
    pool_params.stride.w = MAX_POOL_S16_TEST03_STRIDE_X;
    pool_params.stride.h = MAX_POOL_S16_TEST03_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int16_t out_beco[MAX_POOL_S16_TEST03_OUTPUT_H*MAX_POOL_S16_TEST03_OUTPUT_W*MAX_POOL_S16_TEST03_CHANNEL];
    arm_cmsis_nn_status beco_res = beco_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test03_input_data,
            &filter_dims, &output_dims, out_beco);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[MAX_POOL_S16_TEST03_OUTPUT_H*MAX_POOL_S16_TEST03_OUTPUT_W*MAX_POOL_S16_TEST03_CHANNEL];
    arm_cmsis_nn_status cmsis_res = arm_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test03_input_data,
            &filter_dims, &output_dims, out_cmsis);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MAX_POOL_S16_TEST03_OUTPUT_H*MAX_POOL_S16_TEST03_OUTPUT_W;
    int cols = MAX_POOL_S16_TEST03_CHANNEL;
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

BecoTestResult max_pooling_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Pool params
    cmsis_nn_context ctx;
    cmsis_nn_pool_params pool_params;
    cmsis_nn_dims input_dims = {
        1, MAX_POOL_S16_TEST04_INPUT_H, MAX_POOL_S16_TEST04_INPUT_W, MAX_POOL_S16_TEST04_CHANNEL
    };
    cmsis_nn_dims filter_dims = {
        1, MAX_POOL_S16_TEST04_KERNEL_Y, MAX_POOL_S16_TEST04_KERNEL_X, 1
    };
    cmsis_nn_dims output_dims = {
        1, MAX_POOL_S16_TEST04_OUTPUT_H, MAX_POOL_S16_TEST04_OUTPUT_W, MAX_POOL_S16_TEST04_CHANNEL
    };

    pool_params.padding.w = MAX_POOL_S16_TEST04_PADDING_X;
    pool_params.padding.h = MAX_POOL_S16_TEST04_PADDING_Y;
    pool_params.stride.w = MAX_POOL_S16_TEST04_STRIDE_X;
    pool_params.stride.h = MAX_POOL_S16_TEST04_STRIDE_Y;
    pool_params.activation.min = NN_Q15_MIN;
    pool_params.activation.max = NN_Q15_MAX;

    /*-------------------------- beco_nn --------------------------*/
    int16_t out_beco[MAX_POOL_S16_TEST04_OUTPUT_H*MAX_POOL_S16_TEST04_OUTPUT_W*MAX_POOL_S16_TEST04_CHANNEL];
    arm_cmsis_nn_status beco_res = beco_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test04_input_data,
            &filter_dims, &output_dims, out_beco);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int16_t out_cmsis[MAX_POOL_S16_TEST04_OUTPUT_H*MAX_POOL_S16_TEST04_OUTPUT_W*MAX_POOL_S16_TEST04_CHANNEL];
    arm_cmsis_nn_status cmsis_res = arm_max_pool_s16(
            &ctx, &pool_params, &input_dims, max_pool_s16_test04_input_data,
            &filter_dims, &output_dims, out_cmsis);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MAX_POOL_S16_TEST04_OUTPUT_H*MAX_POOL_S16_TEST04_OUTPUT_W;
    int cols = MAX_POOL_S16_TEST04_CHANNEL;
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


void test_max_pooling_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        max_pooling_s16_test01,
        max_pooling_s16_test02,
        max_pooling_s16_test03,
        max_pooling_s16_test04
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("max_pooling_s16", test_cases, num_tests);
}
