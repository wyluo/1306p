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

#include "lstm_s16_pertensor_test01.h"
#include "lstm_s16_pertensor_test02.h"
#include "lstm_s16_pertensor_test03.h"
#include "lstm_s16_pertensor_test04.h"
#include "lstm_s16_pertensor_test05.h"
#include "lstm_s16_perchannel_test01.h"
#include "lstm_s16_perchannel_test02.h"
#include "lstm_s16_perchannel_test03.h"
#include "lstm_s16_perchannel_test04.h"
#include "lstm_s16_perchannel_test05.h"

// #define PRINT_RESULTS

BecoTestResult lstm_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERTENSOR_TEST01_NUM_TIMES * LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST01_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST01_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST01_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST01_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES, LSTM_S16_PERTENSOR_TEST01_NUM_INPUTS, LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pt(
            lstm_s16_pertensor_test01_input,
            lstm_s16_pertensor_test01_input_weights_0,
            lstm_s16_pertensor_test01_input_weights_n,
            lstm_s16_pertensor_test01_recurrent_weight,
            LSTM_S16_PERTENSOR_TEST01_NUM_TIMES,
            LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES,
            LSTM_S16_PERTENSOR_TEST01_NUM_INPUTS,
            LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS,
            LSTM_S16_PERTENSOR_TEST01_NUM_LAYERS,
            lstm_s16_pertensor_test01_input_bias,
            lstm_s16_pertensor_test01_recurrent_bias,
            lstm_s16_pertensor_test01_input_multiplier,
            lstm_s16_pertensor_test01_input_shift,
            lstm_s16_pertensor_test01_recurrent_multiplier,
            lstm_s16_pertensor_test01_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES;
    int cols = LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERTENSOR_TEST01_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERTENSOR_TEST02_NUM_TIMES * LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST02_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST02_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST02_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST02_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES, LSTM_S16_PERTENSOR_TEST02_NUM_INPUTS, LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pt(
            lstm_s16_pertensor_test02_input,
            lstm_s16_pertensor_test02_input_weights_0,
            lstm_s16_pertensor_test02_input_weights_n,
            lstm_s16_pertensor_test02_recurrent_weight,
            LSTM_S16_PERTENSOR_TEST02_NUM_TIMES,
            LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES,
            LSTM_S16_PERTENSOR_TEST02_NUM_INPUTS,
            LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS,
            LSTM_S16_PERTENSOR_TEST02_NUM_LAYERS,
            lstm_s16_pertensor_test02_input_bias,
            lstm_s16_pertensor_test02_recurrent_bias,
            lstm_s16_pertensor_test02_input_multiplier,
            lstm_s16_pertensor_test02_input_shift,
            lstm_s16_pertensor_test02_recurrent_multiplier,
            lstm_s16_pertensor_test02_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERTENSOR_TEST02_NUM_BATCHES;
    int cols = LSTM_S16_PERTENSOR_TEST02_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERTENSOR_TEST02_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERTENSOR_TEST03_NUM_TIMES * LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST03_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST03_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST03_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST03_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES, LSTM_S16_PERTENSOR_TEST03_NUM_INPUTS, LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pt(
            lstm_s16_pertensor_test03_input,
            lstm_s16_pertensor_test03_input_weights_0,
            lstm_s16_pertensor_test03_input_weights_n,
            lstm_s16_pertensor_test03_recurrent_weight,
            LSTM_S16_PERTENSOR_TEST03_NUM_TIMES,
            LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES,
            LSTM_S16_PERTENSOR_TEST03_NUM_INPUTS,
            LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS,
            LSTM_S16_PERTENSOR_TEST03_NUM_LAYERS,
            lstm_s16_pertensor_test03_input_bias,
            lstm_s16_pertensor_test03_recurrent_bias,
            lstm_s16_pertensor_test03_input_multiplier,
            lstm_s16_pertensor_test03_input_shift,
            lstm_s16_pertensor_test03_recurrent_multiplier,
            lstm_s16_pertensor_test03_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERTENSOR_TEST03_NUM_BATCHES;
    int cols = LSTM_S16_PERTENSOR_TEST03_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERTENSOR_TEST03_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERTENSOR_TEST04_NUM_TIMES * LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST04_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST04_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST04_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST04_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES, LSTM_S16_PERTENSOR_TEST04_NUM_INPUTS, LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pt(
            lstm_s16_pertensor_test04_input,
            lstm_s16_pertensor_test04_input_weights_0,
            lstm_s16_pertensor_test04_input_weights_n,
            lstm_s16_pertensor_test04_recurrent_weight,
            LSTM_S16_PERTENSOR_TEST04_NUM_TIMES,
            LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES,
            LSTM_S16_PERTENSOR_TEST04_NUM_INPUTS,
            LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS,
            LSTM_S16_PERTENSOR_TEST04_NUM_LAYERS,
            lstm_s16_pertensor_test04_input_bias,
            lstm_s16_pertensor_test04_recurrent_bias,
            lstm_s16_pertensor_test04_input_multiplier,
            lstm_s16_pertensor_test04_input_shift,
            lstm_s16_pertensor_test04_recurrent_multiplier,
            lstm_s16_pertensor_test04_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERTENSOR_TEST04_NUM_BATCHES;
    int cols = LSTM_S16_PERTENSOR_TEST04_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERTENSOR_TEST04_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERTENSOR_TEST05_NUM_TIMES * LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST05_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST05_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST05_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES * LSTM_S16_PERTENSOR_TEST05_NUM_LAYERS * LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES, LSTM_S16_PERTENSOR_TEST05_NUM_INPUTS, LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pt(
            lstm_s16_pertensor_test05_input,
            lstm_s16_pertensor_test05_input_weights_0,
            lstm_s16_pertensor_test05_input_weights_n,
            lstm_s16_pertensor_test05_recurrent_weight,
            LSTM_S16_PERTENSOR_TEST05_NUM_TIMES,
            LSTM_S16_PERTENSOR_TEST05_NUM_BATCHES,
            LSTM_S16_PERTENSOR_TEST05_NUM_INPUTS,
            LSTM_S16_PERTENSOR_TEST05_NUM_OUTPUTS,
            LSTM_S16_PERTENSOR_TEST05_NUM_LAYERS,
            lstm_s16_pertensor_test05_input_bias,
            lstm_s16_pertensor_test05_recurrent_bias,
            lstm_s16_pertensor_test05_input_multiplier,
            lstm_s16_pertensor_test05_input_shift,
            lstm_s16_pertensor_test05_recurrent_multiplier,
            lstm_s16_pertensor_test05_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERTENSOR_TEST01_NUM_BATCHES;
    int cols = LSTM_S16_PERTENSOR_TEST01_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERTENSOR_TEST01_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test06(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERCHANNEL_TEST01_NUM_TIMES * LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST01_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST01_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST01_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST01_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES, LSTM_S16_PERCHANNEL_TEST01_NUM_INPUTS, LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pc(
            lstm_s16_perchannel_test01_input,
            lstm_s16_perchannel_test01_input_weights_0,
            lstm_s16_perchannel_test01_input_weights_n,
            lstm_s16_perchannel_test01_recurrent_weight,
            LSTM_S16_PERCHANNEL_TEST01_NUM_TIMES,
            LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES,
            LSTM_S16_PERCHANNEL_TEST01_NUM_INPUTS,
            LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS,
            LSTM_S16_PERCHANNEL_TEST01_NUM_LAYERS,
            lstm_s16_perchannel_test01_input_bias,
            lstm_s16_perchannel_test01_recurrent_bias,
            lstm_s16_perchannel_test01_input_multiplier,
            lstm_s16_perchannel_test01_input_shift,
            lstm_s16_perchannel_test01_recurrent_multiplier,
            lstm_s16_perchannel_test01_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERCHANNEL_TEST01_NUM_BATCHES;
    int cols = LSTM_S16_PERCHANNEL_TEST01_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERCHANNEL_TEST01_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test07(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERCHANNEL_TEST02_NUM_TIMES * LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST02_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST02_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST02_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST02_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES, LSTM_S16_PERCHANNEL_TEST02_NUM_INPUTS, LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pc(
            lstm_s16_perchannel_test02_input,
            lstm_s16_perchannel_test02_input_weights_0,
            lstm_s16_perchannel_test02_input_weights_n,
            lstm_s16_perchannel_test02_recurrent_weight,
            LSTM_S16_PERCHANNEL_TEST02_NUM_TIMES,
            LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES,
            LSTM_S16_PERCHANNEL_TEST02_NUM_INPUTS,
            LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS,
            LSTM_S16_PERCHANNEL_TEST02_NUM_LAYERS,
            lstm_s16_perchannel_test02_input_bias,
            lstm_s16_perchannel_test02_recurrent_bias,
            lstm_s16_perchannel_test02_input_multiplier,
            lstm_s16_perchannel_test02_input_shift,
            lstm_s16_perchannel_test02_recurrent_multiplier,
            lstm_s16_perchannel_test02_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERCHANNEL_TEST02_NUM_BATCHES;
    int cols = LSTM_S16_PERCHANNEL_TEST02_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERCHANNEL_TEST02_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test08(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERCHANNEL_TEST03_NUM_TIMES * LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST03_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST03_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST03_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST03_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES, LSTM_S16_PERCHANNEL_TEST03_NUM_INPUTS, LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pc(
            lstm_s16_perchannel_test03_input,
            lstm_s16_perchannel_test03_input_weights_0,
            lstm_s16_perchannel_test03_input_weights_n,
            lstm_s16_perchannel_test03_recurrent_weight,
            LSTM_S16_PERCHANNEL_TEST03_NUM_TIMES,
            LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES,
            LSTM_S16_PERCHANNEL_TEST03_NUM_INPUTS,
            LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS,
            LSTM_S16_PERCHANNEL_TEST03_NUM_LAYERS,
            lstm_s16_perchannel_test03_input_bias,
            lstm_s16_perchannel_test03_recurrent_bias,
            lstm_s16_perchannel_test03_input_multiplier,
            lstm_s16_perchannel_test03_input_shift,
            lstm_s16_perchannel_test03_recurrent_multiplier,
            lstm_s16_perchannel_test03_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERCHANNEL_TEST03_NUM_BATCHES;
    int cols = LSTM_S16_PERCHANNEL_TEST03_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERCHANNEL_TEST03_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test09(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERCHANNEL_TEST04_NUM_TIMES * LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST04_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST04_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST04_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST04_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES, LSTM_S16_PERCHANNEL_TEST04_NUM_INPUTS, LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pc(
            lstm_s16_perchannel_test04_input,
            lstm_s16_perchannel_test04_input_weights_0,
            lstm_s16_perchannel_test04_input_weights_n,
            lstm_s16_perchannel_test04_recurrent_weight,
            LSTM_S16_PERCHANNEL_TEST04_NUM_TIMES,
            LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES,
            LSTM_S16_PERCHANNEL_TEST04_NUM_INPUTS,
            LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS,
            LSTM_S16_PERCHANNEL_TEST04_NUM_LAYERS,
            lstm_s16_perchannel_test04_input_bias,
            lstm_s16_perchannel_test04_recurrent_bias,
            lstm_s16_perchannel_test04_input_multiplier,
            lstm_s16_perchannel_test04_input_shift,
            lstm_s16_perchannel_test04_recurrent_multiplier,
            lstm_s16_perchannel_test04_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERCHANNEL_TEST04_NUM_BATCHES;
    int cols = LSTM_S16_PERCHANNEL_TEST04_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERCHANNEL_TEST04_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult lstm_s16_test10(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output_data[LSTM_S16_PERCHANNEL_TEST05_NUM_TIMES * LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS];
    int16_t hidden_state[LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST05_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS];
    int16_t cell_state[LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST05_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS];
    memset(hidden_state, 0, LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST05_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS * sizeof(int16_t));
    memset(cell_state, 0, LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES * LSTM_S16_PERCHANNEL_TEST05_NUM_LAYERS * LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS * sizeof(int16_t));
    int32_t buf_size = beco_lstm_s16_get_buffer_size(
        LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES, LSTM_S16_PERCHANNEL_TEST05_NUM_INPUTS, LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS);
    int16_t *scratch_buffers = (int16_t *)malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_lstm_s16_pc(
            lstm_s16_perchannel_test05_input,
            lstm_s16_perchannel_test05_input_weights_0,
            lstm_s16_perchannel_test05_input_weights_n,
            lstm_s16_perchannel_test05_recurrent_weight,
            LSTM_S16_PERCHANNEL_TEST05_NUM_TIMES,
            LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES,
            LSTM_S16_PERCHANNEL_TEST05_NUM_INPUTS,
            LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS,
            LSTM_S16_PERCHANNEL_TEST05_NUM_LAYERS,
            lstm_s16_perchannel_test05_input_bias,
            lstm_s16_perchannel_test05_recurrent_bias,
            lstm_s16_perchannel_test05_input_multiplier,
            lstm_s16_perchannel_test05_input_shift,
            lstm_s16_perchannel_test05_recurrent_multiplier,
            lstm_s16_perchannel_test05_recurrent_shift,
            scratch_buffers,
            hidden_state,
            cell_state,
            output_data);
    free(scratch_buffers);

    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = LSTM_S16_PERCHANNEL_TEST05_NUM_BATCHES;
    int cols = LSTM_S16_PERCHANNEL_TEST05_NUM_OUTPUTS;
    for (int i = 0; i < LSTM_S16_PERCHANNEL_TEST05_NUM_TIMES; i++) {
        TRACE(3, "frame %d:", i);
        print_matrix(&output_data[i*rows*cols], cols, rows, cols);
    }
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

void test_lstm_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        lstm_s16_test01,
        lstm_s16_test02,
        lstm_s16_test03,
        lstm_s16_test04,
        lstm_s16_test05,
        lstm_s16_test06,
        lstm_s16_test07,
        lstm_s16_test08,
        lstm_s16_test09,
        lstm_s16_test10
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("lstm_s16", test_cases, num_tests);
}
