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

#include "mat_mult_s16_pertensor_test01.h"
#include "mat_mult_s16_pertensor_test02.h"
#include "mat_mult_s16_pertensor_test03.h"
#include "mat_mult_s16_pertensor_test04.h"
#include "mat_mult_s16_pertensor_test05.h"
#include "mat_mult_s16_perchannel_test06.h"
#include "mat_mult_s16_perchannel_test07.h"
#include "mat_mult_s16_perchannel_test08.h"
#include "mat_mult_s16_perchannel_test09.h"
#include "mat_mult_s16_perchannel_test10.h"

// #define PRINT_RESULTS

BecoTestResult nn_mat_mult_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST01_BATCHES*MATMULT_S16_TEST01_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16(
            matmult_s16_test01_beco_input, matmult_s16_test01_beco_weight,
            matmult_s16_test01_beco_bias, out_beco,
            MATMULT_S16_TEST01_MULTIPLIER, MATMULT_S16_TEST01_SHIFT,
            MATMULT_S16_TEST01_BATCHES, MATMULT_S16_TEST01_DIM_VEC, MATMULT_S16_TEST01_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST01_BATCHES;
    int cols = MATMULT_S16_TEST01_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST02_BATCHES*MATMULT_S16_TEST02_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16(
            matmult_s16_test02_beco_input, matmult_s16_test02_beco_weight,
            matmult_s16_test02_beco_bias, out_beco,
            MATMULT_S16_TEST02_MULTIPLIER, MATMULT_S16_TEST02_SHIFT,
            MATMULT_S16_TEST02_BATCHES, MATMULT_S16_TEST02_DIM_VEC, MATMULT_S16_TEST02_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST02_BATCHES;
    int cols = MATMULT_S16_TEST02_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST03_BATCHES*MATMULT_S16_TEST03_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16(
            matmult_s16_test03_beco_input, matmult_s16_test03_beco_weight,
            matmult_s16_test03_beco_bias, out_beco,
            MATMULT_S16_TEST03_MULTIPLIER, MATMULT_S16_TEST03_SHIFT,
            MATMULT_S16_TEST03_BATCHES, MATMULT_S16_TEST03_DIM_VEC, MATMULT_S16_TEST03_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST03_BATCHES;
    int cols = MATMULT_S16_TEST03_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST04_BATCHES*MATMULT_S16_TEST04_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16(
            matmult_s16_test04_beco_input, matmult_s16_test04_beco_weight,
            matmult_s16_test04_beco_bias, out_beco,
            MATMULT_S16_TEST04_MULTIPLIER, MATMULT_S16_TEST04_SHIFT,
            MATMULT_S16_TEST04_BATCHES, MATMULT_S16_TEST04_DIM_VEC, MATMULT_S16_TEST04_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST04_BATCHES;
    int cols = MATMULT_S16_TEST04_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST05_BATCHES*MATMULT_S16_TEST05_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16(
            matmult_s16_test05_beco_input, matmult_s16_test05_beco_weight,
            matmult_s16_test05_beco_bias, out_beco,
            MATMULT_S16_TEST05_MULTIPLIER, MATMULT_S16_TEST05_SHIFT,
            MATMULT_S16_TEST05_BATCHES, MATMULT_S16_TEST05_DIM_VEC, MATMULT_S16_TEST05_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST05_BATCHES;
    int cols = MATMULT_S16_TEST05_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test06(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST06_BATCHES*MATMULT_S16_TEST06_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16_pc(
            matmult_s16_test06_beco_input, matmult_s16_test06_beco_weight,
            matmult_s16_test06_beco_bias, out_beco,
            matmult_s16_test06_multiplier, matmult_s16_test06_shift,
            MATMULT_S16_TEST06_BATCHES, MATMULT_S16_TEST06_DIM_VEC, MATMULT_S16_TEST06_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST06_BATCHES;
    int cols = MATMULT_S16_TEST06_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test07(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST07_BATCHES*MATMULT_S16_TEST07_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16_pc(
            matmult_s16_test07_beco_input, matmult_s16_test07_beco_weight,
            matmult_s16_test07_beco_bias, out_beco,
            matmult_s16_test07_multiplier, matmult_s16_test07_shift,
            MATMULT_S16_TEST07_BATCHES, MATMULT_S16_TEST07_DIM_VEC, MATMULT_S16_TEST07_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST07_BATCHES;
    int cols = MATMULT_S16_TEST07_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test08(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST08_BATCHES*MATMULT_S16_TEST08_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16_pc(
            matmult_s16_test08_beco_input, matmult_s16_test08_beco_weight,
            matmult_s16_test08_beco_bias, out_beco,
            matmult_s16_test08_multiplier, matmult_s16_test08_shift,
            MATMULT_S16_TEST08_BATCHES, MATMULT_S16_TEST08_DIM_VEC, MATMULT_S16_TEST08_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST08_BATCHES;
    int cols = MATMULT_S16_TEST08_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test09(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST09_BATCHES*MATMULT_S16_TEST09_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16_pc(
            matmult_s16_test09_beco_input, matmult_s16_test09_beco_weight,
            matmult_s16_test09_beco_bias, out_beco,
            matmult_s16_test09_multiplier, matmult_s16_test09_shift,
            MATMULT_S16_TEST09_BATCHES, MATMULT_S16_TEST09_DIM_VEC, MATMULT_S16_TEST09_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST09_BATCHES;
    int cols = MATMULT_S16_TEST09_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult nn_mat_mult_s16_test10(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_nn_mat_mult_s16_get_buffer_size();
    void *buffer = malloc(buf_size);
    int16_t out_beco[MATMULT_S16_TEST10_BATCHES*MATMULT_S16_TEST10_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_nn_mat_mult_s16_pc(
            matmult_s16_test10_beco_input, matmult_s16_test10_beco_weight,
            matmult_s16_test10_beco_bias, out_beco,
            matmult_s16_test10_multiplier, matmult_s16_test10_shift,
            MATMULT_S16_TEST10_BATCHES, MATMULT_S16_TEST10_DIM_VEC, MATMULT_S16_TEST10_DIM_COL,
            -32768, 32767, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMULT_S16_TEST10_BATCHES;
    int cols = MATMULT_S16_TEST10_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}


void test_nn_mat_mult_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        nn_mat_mult_s16_test01,
        nn_mat_mult_s16_test02,
        nn_mat_mult_s16_test03,
        nn_mat_mult_s16_test04,
        nn_mat_mult_s16_test05,
        nn_mat_mult_s16_test06,
        nn_mat_mult_s16_test07,
        nn_mat_mult_s16_test08,
        nn_mat_mult_s16_test09,
        nn_mat_mult_s16_test10
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("nn_mat_mult_s16", test_cases, num_tests);
}
