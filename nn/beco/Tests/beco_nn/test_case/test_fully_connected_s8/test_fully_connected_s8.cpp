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

#include "fully_connected_s8_pertensor_test01.h"
#include "fully_connected_s8_pertensor_test02.h"
#include "fully_connected_s8_pertensor_test03.h"
#include "fully_connected_s8_pertensor_test04.h"
#include "fully_connected_s8_pertensor_test05.h"
#include "fully_connected_s8_perchannel_test06.h"
#include "fully_connected_s8_perchannel_test07.h"
#include "fully_connected_s8_perchannel_test08.h"
#include "fully_connected_s8_perchannel_test09.h"
#include "fully_connected_s8_perchannel_test10.h"

// #define PRINT_RESULTS

BecoTestResult fully_connected_s8_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_tensor_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST01_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST01_DIM_VEC, 1, 1, FC_S8_TEST01_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST01_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST01_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST01_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = FC_S8_TEST01_MULTIPLIER;;
    quant_params.shift = FC_S8_TEST01_SHIFT;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST01_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test01_input, &filter_dims, fc_s8_test01_beco_weight,
            &bias_dims, fc_s8_test01_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST01_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test01_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test01_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test01_input, &filter_dims, fc_s8_test01_cmsis_weight,
            &bias_dims, fc_s8_test01_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST01_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST01_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_tensor_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST02_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST02_DIM_VEC, 1, 1, FC_S8_TEST02_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST02_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST02_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST02_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = FC_S8_TEST02_MULTIPLIER;;
    quant_params.shift = FC_S8_TEST02_SHIFT;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST02_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test02_input, &filter_dims, fc_s8_test02_beco_weight,
            &bias_dims, fc_s8_test02_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST02_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test02_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test02_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test02_input, &filter_dims, fc_s8_test02_cmsis_weight,
            &bias_dims, fc_s8_test02_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST02_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST02_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_tensor_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST03_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST03_DIM_VEC, 1, 1, FC_S8_TEST03_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST03_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST03_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST03_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = FC_S8_TEST03_MULTIPLIER;;
    quant_params.shift = FC_S8_TEST03_SHIFT;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST03_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test03_input, &filter_dims, fc_s8_test03_beco_weight,
            &bias_dims, fc_s8_test03_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST03_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test03_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test03_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test03_input, &filter_dims, fc_s8_test03_cmsis_weight,
            &bias_dims, fc_s8_test03_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST03_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST03_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_tensor_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST04_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST04_DIM_VEC, 1, 1, FC_S8_TEST04_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST04_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST04_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST04_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = FC_S8_TEST04_MULTIPLIER;;
    quant_params.shift = FC_S8_TEST04_SHIFT;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST04_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test04_input, &filter_dims, fc_s8_test04_beco_weight,
            &bias_dims, fc_s8_test04_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST04_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test04_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test04_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test04_input, &filter_dims, fc_s8_test04_cmsis_weight,
            &bias_dims, fc_s8_test04_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST04_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST04_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_tensor_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST05_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST05_DIM_VEC, 1, 1, FC_S8_TEST05_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST05_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST05_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST05_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = FC_S8_TEST05_MULTIPLIER;;
    quant_params.shift = FC_S8_TEST05_SHIFT;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST05_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test05_input, &filter_dims, fc_s8_test05_beco_weight,
            &bias_dims, fc_s8_test05_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST05_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test05_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test05_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test05_input, &filter_dims, fc_s8_test05_cmsis_weight,
            &bias_dims, fc_s8_test05_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST05_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST05_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test06(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST06_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST06_DIM_VEC, 1, 1, FC_S8_TEST06_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST06_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST06_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST06_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = fc_s8_test06_multiplier;;
    quant_params.shift = fc_s8_test06_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST06_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8_pc(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test06_input, &filter_dims, fc_s8_test06_beco_weight,
            &bias_dims, fc_s8_test06_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST06_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test06_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test06_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_per_channel_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test06_input, &filter_dims, fc_s8_test06_cmsis_weight,
            &bias_dims, fc_s8_test06_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST06_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST06_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test07(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST07_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST07_DIM_VEC, 1, 1, FC_S8_TEST07_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST07_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST07_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST07_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = fc_s8_test07_multiplier;;
    quant_params.shift = fc_s8_test07_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST07_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8_pc(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test07_input, &filter_dims, fc_s8_test07_beco_weight,
            &bias_dims, fc_s8_test07_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST07_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test07_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test07_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_per_channel_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test07_input, &filter_dims, fc_s8_test07_cmsis_weight,
            &bias_dims, fc_s8_test07_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST07_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST07_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test08(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST08_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST08_DIM_VEC, 1, 1, FC_S8_TEST08_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST08_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST08_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST08_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = fc_s8_test08_multiplier;;
    quant_params.shift = fc_s8_test08_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST08_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8_pc(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test08_input, &filter_dims, fc_s8_test08_beco_weight,
            &bias_dims, fc_s8_test08_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST08_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test08_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test08_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_per_channel_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test08_input, &filter_dims, fc_s8_test08_cmsis_weight,
            &bias_dims, fc_s8_test08_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST08_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST08_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test09(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST09_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST09_DIM_VEC, 1, 1, FC_S8_TEST09_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST09_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST09_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST09_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = fc_s8_test09_multiplier;;
    quant_params.shift = fc_s8_test09_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST09_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8_pc(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test09_input, &filter_dims, fc_s8_test09_beco_weight,
            &bias_dims, fc_s8_test09_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST09_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test09_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test09_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_per_channel_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test09_input, &filter_dims, fc_s8_test09_cmsis_weight,
            &bias_dims, fc_s8_test09_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST09_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST09_DIM_COL; i++) {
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

BecoTestResult fully_connected_s8_test10(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    // Init FC params
    cmsis_nn_context ctx;
    cmsis_nn_fc_params fc_params;
    cmsis_nn_per_channel_quant_params quant_params;
    cmsis_nn_dims input_dims = {
        1, 1, 1, FC_S8_TEST10_DIM_VEC
    };
    cmsis_nn_dims filter_dims = {
        FC_S8_TEST10_DIM_VEC, 1, 1, FC_S8_TEST10_DIM_COL
    };
    cmsis_nn_dims bias_dims = {1, 1, 1, 1};
    cmsis_nn_dims output_dims = {
        1, 1, 1, FC_S8_TEST10_DIM_COL
    };

    fc_params.input_offset = FC_S8_TEST10_INPUT_OFFSET;
    fc_params.filter_offset = 0;
    fc_params.output_offset = FC_S8_TEST10_OUTPUT_OFFSET;
    fc_params.activation.min = NN_Q7_MIN;
    fc_params.activation.max = NN_Q7_MAX;
    quant_params.multiplier = fc_s8_test10_multiplier;;
    quant_params.shift = fc_s8_test10_shift;

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_fully_connected_s8_get_buffer_size(&output_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;
    int8_t out_beco[FC_S8_TEST10_DIM_COL];

    arm_cmsis_nn_status beco_res = beco_fully_connected_s8_pc(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test10_input, &filter_dims, fc_s8_test10_beco_weight,
            &bias_dims, fc_s8_test10_beco_bias, &output_dims, out_beco);
    free(ctx.buf);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

    /*-------------------------- cmsis --------------------------*/
    int8_t out_cmsis[FC_S8_TEST10_DIM_COL];
    buf_size = arm_fully_connected_s8_get_buffer_size(&filter_dims);
    ctx.buf = malloc(buf_size);
    ctx.size = buf_size;

#if defined(ARM_MATH_MVEI)
    int32_t *buf = (int32_t *)ctx.buf;
    arm_vector_sum_s8(buf,
                      filter_dims.n,
                      filter_dims.c,
                      fc_s8_test10_cmsis_weight,
                      fc_params.input_offset,
                      fc_params.filter_offset,
                      fc_s8_test10_cmsis_bias);
#endif

    arm_cmsis_nn_status cmsis_res = arm_fully_connected_per_channel_s8(
            &ctx, &fc_params, &quant_params, &input_dims,
            fc_s8_test10_input, &filter_dims, fc_s8_test10_cmsis_weight,
            &bias_dims, fc_s8_test10_cmsis_bias, &output_dims, out_cmsis);
    free(ctx.buf);
    if (cmsis_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "CMSIS reference execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = 1;
    int cols = FC_S8_TEST10_DIM_COL;
    print_matrix(out_beco, cols, rows, cols);

    TRACE(3, "%s - CMSIS output:", result.test_name);
    print_matrix(out_cmsis, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    bool match = true;
    for (int i = 0; i < FC_S8_TEST10_DIM_COL; i++) {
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


void test_fully_connected_s8(void)
{
    BecoTestCaseFunc test_cases[] = {
        fully_connected_s8_test01,
        fully_connected_s8_test02,
        fully_connected_s8_test03,
        fully_connected_s8_test04,
        fully_connected_s8_test05,
        fully_connected_s8_test06,
        fully_connected_s8_test07,
        fully_connected_s8_test08,
        fully_connected_s8_test09,
        fully_connected_s8_test10
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("fully_connected_s8", test_cases, num_tests);
}
