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

#include "batch_matmul_s16_test01.h"
#include "batch_matmul_s16_test02.h"
#include "batch_matmul_s16_test03.h"
#include "batch_matmul_s16_test04.h"
#include "batch_matmul_s16_test05.h"

// #define PRINT_RESULTS

BecoTestResult batch_matmul_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Matmul params
    cmsis_nn_context ctx;
    cmsis_nn_bmm_params bmm_params1 = {
        1, // AT
        0, // B
        { 
            MATMUL_S16_TEST01_LHS_OFFSET,
            MATMUL_S16_TEST01_RHS_OFFSET,
            MATMUL_S16_TEST01_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    cmsis_nn_per_tensor_quant_params quant_params = {
        MATMUL_S16_TEST01_MULTIPLIER, MATMUL_S16_TEST01_SHIFT
    };
    cmsis_nn_dims lhs_dims = {
        MATMUL_S16_TEST01_BATCHES, 1, MATMUL_S16_TEST01_LHS_ROWS, MATMUL_S16_TEST01_RHS_ROWS
    };
    cmsis_nn_dims rhs_dims = {
        MATMUL_S16_TEST01_BATCHES, 1, MATMUL_S16_TEST01_RHS_COLS, MATMUL_S16_TEST01_RHS_ROWS
    };
    cmsis_nn_dims output_dims = {
        MATMUL_S16_TEST01_BATCHES, 1, MATMUL_S16_TEST01_LHS_ROWS, MATMUL_S16_TEST01_RHS_COLS
    };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_batch_matmul_s16_get_buffer_size();
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[MATMUL_S16_TEST01_BATCHES*MATMUL_S16_TEST01_LHS_ROWS*MATMUL_S16_TEST01_RHS_COLS];

    arm_cmsis_nn_status beco_res = beco_batch_matmul_s16(
            &ctx, &bmm_params1, &quant_params, &lhs_dims,
            matmul_s16_test01_lhs_beco, &rhs_dims, matmul_s16_test01_rhs_beco,
            &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    cmsis_nn_bmm_params bmm_params2 = {
        0, // A
        1, // BT
        { 
            MATMUL_S16_TEST01_LHS_OFFSET,
            MATMUL_S16_TEST01_RHS_OFFSET,
            MATMUL_S16_TEST01_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    int16_t out_cmsis[MATMUL_S16_TEST01_BATCHES*MATMUL_S16_TEST01_LHS_ROWS*MATMUL_S16_TEST01_RHS_COLS];
    buf_size = arm_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_batch_matmul_s16(
            &ctx, &bmm_params2, &quant_params, &lhs_dims,
            matmul_s16_test01_lhs_cmsis, &rhs_dims, matmul_s16_test01_rhs_cmsis,
            &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMUL_S16_TEST01_BATCHES;
    int cols = MATMUL_S16_TEST01_LHS_ROWS*MATMUL_S16_TEST01_RHS_COLS;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < MATMUL_S16_TEST01_BATCHES*MATMUL_S16_TEST01_LHS_ROWS*MATMUL_S16_TEST01_RHS_COLS; i++) {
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

BecoTestResult batch_matmul_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Matmul params
    cmsis_nn_context ctx;
    cmsis_nn_bmm_params bmm_params1 = {
        1, // AT
        0, // B
        { 
            MATMUL_S16_TEST02_LHS_OFFSET,
            MATMUL_S16_TEST02_RHS_OFFSET,
            MATMUL_S16_TEST02_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    cmsis_nn_per_tensor_quant_params quant_params = {
        MATMUL_S16_TEST02_MULTIPLIER, MATMUL_S16_TEST02_SHIFT
    };
    cmsis_nn_dims lhs_dims = {
        MATMUL_S16_TEST02_BATCHES, 1, MATMUL_S16_TEST02_LHS_ROWS, MATMUL_S16_TEST02_RHS_ROWS
    };
    cmsis_nn_dims rhs_dims = {
        MATMUL_S16_TEST02_BATCHES, 1, MATMUL_S16_TEST02_RHS_COLS, MATMUL_S16_TEST02_RHS_ROWS
    };
    cmsis_nn_dims output_dims = {
        MATMUL_S16_TEST02_BATCHES, 1, MATMUL_S16_TEST02_LHS_ROWS, MATMUL_S16_TEST02_RHS_COLS
    };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_batch_matmul_s16_get_buffer_size();
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[MATMUL_S16_TEST02_BATCHES*MATMUL_S16_TEST02_LHS_ROWS*MATMUL_S16_TEST02_RHS_COLS];

    arm_cmsis_nn_status beco_res = beco_batch_matmul_s16(
            &ctx, &bmm_params1, &quant_params, &lhs_dims,
            matmul_s16_test02_lhs_beco, &rhs_dims, matmul_s16_test02_rhs_beco,
            &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    cmsis_nn_bmm_params bmm_params2 = {
        0, // A
        1, // BT
        { 
            MATMUL_S16_TEST02_LHS_OFFSET,
            MATMUL_S16_TEST02_RHS_OFFSET,
            MATMUL_S16_TEST02_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    int16_t out_cmsis[MATMUL_S16_TEST02_BATCHES*MATMUL_S16_TEST02_LHS_ROWS*MATMUL_S16_TEST02_RHS_COLS];
    buf_size = arm_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_batch_matmul_s16(
            &ctx, &bmm_params2, &quant_params, &lhs_dims,
            matmul_s16_test02_lhs_cmsis, &rhs_dims, matmul_s16_test02_rhs_cmsis,
            &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMUL_S16_TEST02_BATCHES;
    int cols = MATMUL_S16_TEST02_LHS_ROWS*MATMUL_S16_TEST02_RHS_COLS;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < MATMUL_S16_TEST02_BATCHES*MATMUL_S16_TEST02_LHS_ROWS*MATMUL_S16_TEST02_RHS_COLS; i++) {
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

BecoTestResult batch_matmul_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Matmul params
    cmsis_nn_context ctx;
    cmsis_nn_bmm_params bmm_params1 = {
        1, // AT
        0, // B
        { 
            MATMUL_S16_TEST03_LHS_OFFSET,
            MATMUL_S16_TEST03_RHS_OFFSET,
            MATMUL_S16_TEST03_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    cmsis_nn_per_tensor_quant_params quant_params = {
        MATMUL_S16_TEST03_MULTIPLIER, MATMUL_S16_TEST03_SHIFT
    };
    cmsis_nn_dims lhs_dims = {
        MATMUL_S16_TEST03_BATCHES, 1, MATMUL_S16_TEST03_LHS_ROWS, MATMUL_S16_TEST03_RHS_ROWS
    };
    cmsis_nn_dims rhs_dims = {
        MATMUL_S16_TEST03_BATCHES, 1, MATMUL_S16_TEST03_RHS_COLS, MATMUL_S16_TEST03_RHS_ROWS
    };
    cmsis_nn_dims output_dims = {
        MATMUL_S16_TEST03_BATCHES, 1, MATMUL_S16_TEST03_LHS_ROWS, MATMUL_S16_TEST03_RHS_COLS
    };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_batch_matmul_s16_get_buffer_size();
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[MATMUL_S16_TEST03_BATCHES*MATMUL_S16_TEST03_LHS_ROWS*MATMUL_S16_TEST03_RHS_COLS];

    arm_cmsis_nn_status beco_res = beco_batch_matmul_s16(
            &ctx, &bmm_params1, &quant_params, &lhs_dims,
            matmul_s16_test03_lhs_beco, &rhs_dims, matmul_s16_test03_rhs_beco,
            &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    cmsis_nn_bmm_params bmm_params2 = {
        0, // A
        1, // BT
        { 
            MATMUL_S16_TEST03_LHS_OFFSET,
            MATMUL_S16_TEST03_RHS_OFFSET,
            MATMUL_S16_TEST03_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    int16_t out_cmsis[MATMUL_S16_TEST03_BATCHES*MATMUL_S16_TEST03_LHS_ROWS*MATMUL_S16_TEST03_RHS_COLS];
    buf_size = arm_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_batch_matmul_s16(
            &ctx, &bmm_params2, &quant_params, &lhs_dims,
            matmul_s16_test03_lhs_cmsis, &rhs_dims, matmul_s16_test03_rhs_cmsis,
            &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMUL_S16_TEST03_BATCHES;
    int cols = MATMUL_S16_TEST03_LHS_ROWS*MATMUL_S16_TEST03_RHS_COLS;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < MATMUL_S16_TEST03_BATCHES*MATMUL_S16_TEST03_LHS_ROWS*MATMUL_S16_TEST03_RHS_COLS; i++) {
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

BecoTestResult batch_matmul_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Matmul params
    cmsis_nn_context ctx;
    cmsis_nn_bmm_params bmm_params1 = {
        1, // AT
        0, // B
        { 
            MATMUL_S16_TEST04_LHS_OFFSET,
            MATMUL_S16_TEST04_RHS_OFFSET,
            MATMUL_S16_TEST04_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    cmsis_nn_per_tensor_quant_params quant_params = {
        MATMUL_S16_TEST04_MULTIPLIER, MATMUL_S16_TEST04_SHIFT
    };
    cmsis_nn_dims lhs_dims = {
        MATMUL_S16_TEST04_BATCHES, 1, MATMUL_S16_TEST04_LHS_ROWS, MATMUL_S16_TEST04_RHS_ROWS
    };
    cmsis_nn_dims rhs_dims = {
        MATMUL_S16_TEST04_BATCHES, 1, MATMUL_S16_TEST04_RHS_COLS, MATMUL_S16_TEST04_RHS_ROWS
    };
    cmsis_nn_dims output_dims = {
        MATMUL_S16_TEST04_BATCHES, 1, MATMUL_S16_TEST04_LHS_ROWS, MATMUL_S16_TEST04_RHS_COLS
    };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_batch_matmul_s16_get_buffer_size();
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[MATMUL_S16_TEST04_BATCHES*MATMUL_S16_TEST04_LHS_ROWS*MATMUL_S16_TEST04_RHS_COLS];

    arm_cmsis_nn_status beco_res = beco_batch_matmul_s16(
            &ctx, &bmm_params1, &quant_params, &lhs_dims,
            matmul_s16_test04_lhs_beco, &rhs_dims, matmul_s16_test04_rhs_beco,
            &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    cmsis_nn_bmm_params bmm_params2 = {
        0, // A
        1, // BT
        { 
            MATMUL_S16_TEST04_LHS_OFFSET,
            MATMUL_S16_TEST04_RHS_OFFSET,
            MATMUL_S16_TEST04_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    int16_t out_cmsis[MATMUL_S16_TEST04_BATCHES*MATMUL_S16_TEST04_LHS_ROWS*MATMUL_S16_TEST04_RHS_COLS];
    buf_size = arm_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_batch_matmul_s16(
            &ctx, &bmm_params2, &quant_params, &lhs_dims,
            matmul_s16_test04_lhs_cmsis, &rhs_dims, matmul_s16_test04_rhs_cmsis,
            &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMUL_S16_TEST04_BATCHES;
    int cols = MATMUL_S16_TEST04_LHS_ROWS*MATMUL_S16_TEST04_RHS_COLS;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < MATMUL_S16_TEST04_BATCHES*MATMUL_S16_TEST04_LHS_ROWS*MATMUL_S16_TEST04_RHS_COLS; i++) {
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

BecoTestResult batch_matmul_s16_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init Matmul params
    cmsis_nn_context ctx;
    cmsis_nn_bmm_params bmm_params1 = {
        1, // AT
        0, // B
        { 
            MATMUL_S16_TEST05_LHS_OFFSET,
            MATMUL_S16_TEST05_RHS_OFFSET,
            MATMUL_S16_TEST05_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    cmsis_nn_per_tensor_quant_params quant_params = {
        MATMUL_S16_TEST05_MULTIPLIER, MATMUL_S16_TEST05_SHIFT
    };
    cmsis_nn_dims lhs_dims = {
        MATMUL_S16_TEST05_BATCHES, 1, MATMUL_S16_TEST05_LHS_ROWS, MATMUL_S16_TEST05_RHS_ROWS
    };
    cmsis_nn_dims rhs_dims = {
        MATMUL_S16_TEST05_BATCHES, 1, MATMUL_S16_TEST05_RHS_COLS, MATMUL_S16_TEST05_RHS_ROWS
    };
    cmsis_nn_dims output_dims = {
        MATMUL_S16_TEST05_BATCHES, 1, MATMUL_S16_TEST05_LHS_ROWS, MATMUL_S16_TEST05_RHS_COLS
    };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_batch_matmul_s16_get_buffer_size();
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int16_t out_beco[MATMUL_S16_TEST05_BATCHES*MATMUL_S16_TEST05_LHS_ROWS*MATMUL_S16_TEST05_RHS_COLS];

    arm_cmsis_nn_status beco_res = beco_batch_matmul_s16(
            &ctx, &bmm_params1, &quant_params, &lhs_dims,
            matmul_s16_test05_lhs_beco, &rhs_dims, matmul_s16_test05_rhs_beco,
            &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    cmsis_nn_bmm_params bmm_params2 = {
        0, // A
        1, // BT
        { 
            MATMUL_S16_TEST05_LHS_OFFSET,
            MATMUL_S16_TEST05_RHS_OFFSET,
            MATMUL_S16_TEST05_OUTPUT_OFFSET,
            { -32768, 32767 }
        }
    };
    int16_t out_cmsis[MATMUL_S16_TEST05_BATCHES*MATMUL_S16_TEST05_LHS_ROWS*MATMUL_S16_TEST05_RHS_COLS];
    buf_size = arm_fully_connected_s16_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

    arm_cmsis_nn_status cmsis_res = arm_batch_matmul_s16(
            &ctx, &bmm_params2, &quant_params, &lhs_dims,
            matmul_s16_test05_lhs_cmsis, &rhs_dims, matmul_s16_test05_rhs_cmsis,
            &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MATMUL_S16_TEST05_BATCHES;
    int cols = MATMUL_S16_TEST05_LHS_ROWS*MATMUL_S16_TEST05_RHS_COLS;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < MATMUL_S16_TEST05_BATCHES*MATMUL_S16_TEST05_LHS_ROWS*MATMUL_S16_TEST05_RHS_COLS; i++) {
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


void test_batch_matmul_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        batch_matmul_s16_test01,
        batch_matmul_s16_test02,
        batch_matmul_s16_test03,
        batch_matmul_s16_test04,
        batch_matmul_s16_test05
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("batch_matmul_s16", test_cases, num_tests);
}
