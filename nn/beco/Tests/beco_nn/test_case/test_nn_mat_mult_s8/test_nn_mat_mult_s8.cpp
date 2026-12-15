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

#include "mat_mult_s8_pertensor_test01.h"
#include "mat_mult_s8_pertensor_test02.h"
#include "mat_mult_s8_pertensor_test03.h"
#include "mat_mult_s8_pertensor_test04.h"
#include "mat_mult_s8_pertensor_test05.h"

// #define PRINT_RESULTS

BecoTestResult nn_mat_mult_s8_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s8_get_buffer_size();
    void *buffer = malloc(buf_size);
    int8_t out_beco[MATMULT_S8_TEST01_BATCHES*MATMULT_S8_TEST01_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s8(
            matmult_s8_test01_beco_input, matmult_s8_test01_beco_weight,
            matmult_s8_test01_beco_bias, out_beco,
            MATMULT_S8_TEST01_MULTIPLIER, MATMULT_S8_TEST01_SHIFT,
            MATMULT_S8_TEST01_BATCHES, MATMULT_S8_TEST01_DIM_VEC, MATMULT_S8_TEST01_DIM_COL,
            MATMULT_S8_TEST01_INPUT_OFFSET, MATMULT_S8_TEST01_OUTPUT_OFFSET,
            -128, 127, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S8_TEST01_BATCHES;
    int cols = MATMULT_S8_TEST01_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s8_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s8_get_buffer_size();
    void *buffer = malloc(buf_size);
    int8_t out_beco[MATMULT_S8_TEST02_BATCHES*MATMULT_S8_TEST02_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s8(
            matmult_s8_test02_beco_input, matmult_s8_test02_beco_weight,
            matmult_s8_test02_beco_bias, out_beco,
            MATMULT_S8_TEST02_MULTIPLIER, MATMULT_S8_TEST02_SHIFT,
            MATMULT_S8_TEST02_BATCHES, MATMULT_S8_TEST02_DIM_VEC, MATMULT_S8_TEST02_DIM_COL,
            MATMULT_S8_TEST02_INPUT_OFFSET, MATMULT_S8_TEST02_OUTPUT_OFFSET,
            -128, 127, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S8_TEST02_BATCHES;
    int cols = MATMULT_S8_TEST02_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s8_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s8_get_buffer_size();
    void *buffer = malloc(buf_size);
    int8_t out_beco[MATMULT_S8_TEST03_BATCHES*MATMULT_S8_TEST03_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s8(
            matmult_s8_test03_beco_input, matmult_s8_test03_beco_weight,
            matmult_s8_test03_beco_bias, out_beco,
            MATMULT_S8_TEST03_MULTIPLIER, MATMULT_S8_TEST03_SHIFT,
            MATMULT_S8_TEST03_BATCHES, MATMULT_S8_TEST03_DIM_VEC, MATMULT_S8_TEST03_DIM_COL,
            MATMULT_S8_TEST03_INPUT_OFFSET, MATMULT_S8_TEST03_OUTPUT_OFFSET,
            -128, 127, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S8_TEST03_BATCHES;
    int cols = MATMULT_S8_TEST03_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s8_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s8_get_buffer_size();
    void *buffer = malloc(buf_size);
    int8_t out_beco[MATMULT_S8_TEST04_BATCHES*MATMULT_S8_TEST04_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s8(
            matmult_s8_test04_beco_input, matmult_s8_test04_beco_weight,
            matmult_s8_test04_beco_bias, out_beco,
            MATMULT_S8_TEST04_MULTIPLIER, MATMULT_S8_TEST04_SHIFT,
            MATMULT_S8_TEST04_BATCHES, MATMULT_S8_TEST04_DIM_VEC, MATMULT_S8_TEST04_DIM_COL,
            MATMULT_S8_TEST04_INPUT_OFFSET, MATMULT_S8_TEST04_OUTPUT_OFFSET,
            -128, 127, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S8_TEST04_BATCHES;
    int cols = MATMULT_S8_TEST04_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s8_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s8_get_buffer_size();
    void *buffer = malloc(buf_size);
    int8_t out_beco[MATMULT_S8_TEST05_BATCHES*MATMULT_S8_TEST05_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s8(
            matmult_s8_test05_beco_input, matmult_s8_test05_beco_weight,
            matmult_s8_test05_beco_bias, out_beco,
            MATMULT_S8_TEST05_MULTIPLIER, MATMULT_S8_TEST05_SHIFT,
            MATMULT_S8_TEST05_BATCHES, MATMULT_S8_TEST05_DIM_VEC, MATMULT_S8_TEST05_DIM_COL,
            MATMULT_S8_TEST05_INPUT_OFFSET, MATMULT_S8_TEST05_OUTPUT_OFFSET,
            -128, 127, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S8_TEST05_BATCHES;
    int cols = MATMULT_S8_TEST05_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}


void test_nn_mat_mult_s8(void)
{
    BecoTestCaseFunc test_cases[] = {
        nn_mat_mult_s8_test01,
        nn_mat_mult_s8_test02,
        nn_mat_mult_s8_test03,
        nn_mat_mult_s8_test04,
        nn_mat_mult_s8_test05
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("nn_mat_mult_s8", test_cases, num_tests);
}
