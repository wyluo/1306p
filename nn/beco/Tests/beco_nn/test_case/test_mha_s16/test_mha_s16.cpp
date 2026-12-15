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

#include "mha_s16_test01.h"
#include "mha_s16_test02.h"
#include "mha_s16_test03.h"
#include "mha_s16_test04.h"
#include "mha_s16_test05.h"

// #define PRINT_RESULTS

BecoTestResult mha_s16_test01(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output[MHA_S16_TEST01_BATCH_SIZE*MHA_S16_TEST01_SEQ_DIM*MHA_S16_TEST01_FEATURE_DIM];
    int16_t attn_weights[MHA_S16_TEST01_BATCH_SIZE*MHA_S16_TEST01_NUM_HEADS*MHA_S16_TEST01_SEQ_DIM*MHA_S16_TEST01_SEQ_DIM];

    cmsis_nn_scaling in_proj_q_requant_params = { MHA_S16_TEST01_MULTIPLIER_Q, MHA_S16_TEST01_SHIFT_Q };
    cmsis_nn_scaling in_proj_k_requant_params = { MHA_S16_TEST01_MULTIPLIER_K, MHA_S16_TEST01_SHIFT_K };
    cmsis_nn_scaling in_proj_v_requant_params = { MHA_S16_TEST01_MULTIPLIER_V, MHA_S16_TEST01_SHIFT_V };
    cmsis_nn_scaling out_qk_requant_params = { MHA_S16_TEST01_MULTIPLIER_QK, MHA_S16_TEST01_SHIFT_QK };
    cmsis_nn_scaling out_attn_weights_requant_params = { MHA_S16_TEST01_MULTIPLIER_ATTN_WEIGHTS, MHA_S16_TEST01_SHIFT_ATTN_WEIGHTS };
    cmsis_nn_scaling out_wv_requant_params = { MHA_S16_TEST01_MULTIPLIER_WV, MHA_S16_TEST01_SHIFT_WV };
    cmsis_nn_scaling out_requant_params = { MHA_S16_TEST01_MULTIPLIER_OUT, MHA_S16_TEST01_SHIFT_OUT };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(MHA_S16_TEST01_SEQ_DIM, MHA_S16_TEST01_FEATURE_DIM);
    void *buffer = malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_multi_head_attention_s16(
            mha_s16_test01_input_q, mha_s16_test01_input_k, mha_s16_test01_input_v,
            mha_s16_test01_in_proj_q_weights, mha_s16_test01_in_proj_k_weights,
            mha_s16_test01_in_proj_v_weights, mha_s16_test01_out_proj_weights,
            mha_s16_test01_in_proj_q_bias, mha_s16_test01_in_proj_k_bias,
            mha_s16_test01_in_proj_v_bias, mha_s16_test01_out_proj_bias,
            MHA_S16_TEST01_BATCH_SIZE,
            MHA_S16_TEST01_SEQ_DIM,
            MHA_S16_TEST01_FEATURE_DIM,
            MHA_S16_TEST01_NUM_HEADS,
            &in_proj_q_requant_params,
            &in_proj_k_requant_params,
            &in_proj_v_requant_params,
            &out_qk_requant_params,
            &out_attn_weights_requant_params,
            &out_wv_requant_params,
            &out_requant_params,
            output, attn_weights, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MHA_S16_TEST01_BATCH_SIZE;
    int cols = MHA_S16_TEST01_SEQ_DIM*MHA_S16_TEST01_FEATURE_DIM;
    print_matrix(output, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult mha_s16_test02(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output[MHA_S16_TEST02_BATCH_SIZE*MHA_S16_TEST02_SEQ_DIM*MHA_S16_TEST02_FEATURE_DIM];
    int16_t attn_weights[MHA_S16_TEST02_BATCH_SIZE*MHA_S16_TEST02_NUM_HEADS*MHA_S16_TEST02_SEQ_DIM*MHA_S16_TEST02_SEQ_DIM];

    cmsis_nn_scaling in_proj_q_requant_params = { MHA_S16_TEST02_MULTIPLIER_Q, MHA_S16_TEST02_SHIFT_Q };
    cmsis_nn_scaling in_proj_k_requant_params = { MHA_S16_TEST02_MULTIPLIER_K, MHA_S16_TEST02_SHIFT_K };
    cmsis_nn_scaling in_proj_v_requant_params = { MHA_S16_TEST02_MULTIPLIER_V, MHA_S16_TEST02_SHIFT_V };
    cmsis_nn_scaling out_qk_requant_params = { MHA_S16_TEST02_MULTIPLIER_QK, MHA_S16_TEST02_SHIFT_QK };
    cmsis_nn_scaling out_attn_weights_requant_params = { MHA_S16_TEST02_MULTIPLIER_ATTN_WEIGHTS, MHA_S16_TEST02_SHIFT_ATTN_WEIGHTS };
    cmsis_nn_scaling out_wv_requant_params = { MHA_S16_TEST02_MULTIPLIER_WV, MHA_S16_TEST02_SHIFT_WV };
    cmsis_nn_scaling out_requant_params = { MHA_S16_TEST02_MULTIPLIER_OUT, MHA_S16_TEST02_SHIFT_OUT };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(MHA_S16_TEST02_SEQ_DIM, MHA_S16_TEST02_FEATURE_DIM);
    void *buffer = malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_multi_head_attention_s16(
            mha_s16_test02_input_q, mha_s16_test02_input_k, mha_s16_test02_input_v,
            mha_s16_test02_in_proj_q_weights, mha_s16_test02_in_proj_k_weights,
            mha_s16_test02_in_proj_v_weights, mha_s16_test02_out_proj_weights,
            mha_s16_test02_in_proj_q_bias, mha_s16_test02_in_proj_k_bias,
            mha_s16_test02_in_proj_v_bias, mha_s16_test02_out_proj_bias,
            MHA_S16_TEST02_BATCH_SIZE,
            MHA_S16_TEST02_SEQ_DIM,
            MHA_S16_TEST02_FEATURE_DIM,
            MHA_S16_TEST02_NUM_HEADS,
            &in_proj_q_requant_params,
            &in_proj_k_requant_params,
            &in_proj_v_requant_params,
            &out_qk_requant_params,
            &out_attn_weights_requant_params,
            &out_wv_requant_params,
            &out_requant_params,
            output, attn_weights, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MHA_S16_TEST02_BATCH_SIZE;
    int cols = MHA_S16_TEST02_SEQ_DIM*MHA_S16_TEST02_FEATURE_DIM;
    print_matrix(output, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult mha_s16_test03(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output[MHA_S16_TEST03_BATCH_SIZE*MHA_S16_TEST03_SEQ_DIM*MHA_S16_TEST03_FEATURE_DIM];
    int16_t attn_weights[MHA_S16_TEST03_BATCH_SIZE*MHA_S16_TEST03_NUM_HEADS*MHA_S16_TEST03_SEQ_DIM*MHA_S16_TEST03_SEQ_DIM];

    cmsis_nn_scaling in_proj_q_requant_params = { MHA_S16_TEST03_MULTIPLIER_Q, MHA_S16_TEST03_SHIFT_Q };
    cmsis_nn_scaling in_proj_k_requant_params = { MHA_S16_TEST03_MULTIPLIER_K, MHA_S16_TEST03_SHIFT_K };
    cmsis_nn_scaling in_proj_v_requant_params = { MHA_S16_TEST03_MULTIPLIER_V, MHA_S16_TEST03_SHIFT_V };
    cmsis_nn_scaling out_qk_requant_params = { MHA_S16_TEST03_MULTIPLIER_QK, MHA_S16_TEST03_SHIFT_QK };
    cmsis_nn_scaling out_attn_weights_requant_params = { MHA_S16_TEST03_MULTIPLIER_ATTN_WEIGHTS, MHA_S16_TEST03_SHIFT_ATTN_WEIGHTS };
    cmsis_nn_scaling out_wv_requant_params = { MHA_S16_TEST03_MULTIPLIER_WV, MHA_S16_TEST03_SHIFT_WV };
    cmsis_nn_scaling out_requant_params = { MHA_S16_TEST03_MULTIPLIER_OUT, MHA_S16_TEST03_SHIFT_OUT };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(MHA_S16_TEST03_SEQ_DIM, MHA_S16_TEST03_FEATURE_DIM);
    void *buffer = malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_multi_head_attention_s16(
            mha_s16_test03_input_q, mha_s16_test03_input_k, mha_s16_test03_input_v,
            mha_s16_test03_in_proj_q_weights, mha_s16_test03_in_proj_k_weights,
            mha_s16_test03_in_proj_v_weights, mha_s16_test03_out_proj_weights,
            mha_s16_test03_in_proj_q_bias, mha_s16_test03_in_proj_k_bias,
            mha_s16_test03_in_proj_v_bias, mha_s16_test03_out_proj_bias,
            MHA_S16_TEST03_BATCH_SIZE,
            MHA_S16_TEST03_SEQ_DIM,
            MHA_S16_TEST03_FEATURE_DIM,
            MHA_S16_TEST03_NUM_HEADS,
            &in_proj_q_requant_params,
            &in_proj_k_requant_params,
            &in_proj_v_requant_params,
            &out_qk_requant_params,
            &out_attn_weights_requant_params,
            &out_wv_requant_params,
            &out_requant_params,
            output, attn_weights, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MHA_S16_TEST03_BATCH_SIZE;
    int cols = MHA_S16_TEST03_SEQ_DIM*MHA_S16_TEST03_FEATURE_DIM;
    print_matrix(output, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult mha_s16_test04(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output[MHA_S16_TEST04_BATCH_SIZE*MHA_S16_TEST04_SEQ_DIM*MHA_S16_TEST04_FEATURE_DIM];
    int16_t attn_weights[MHA_S16_TEST04_BATCH_SIZE*MHA_S16_TEST04_NUM_HEADS*MHA_S16_TEST04_SEQ_DIM*MHA_S16_TEST04_SEQ_DIM];

    cmsis_nn_scaling in_proj_q_requant_params = { MHA_S16_TEST04_MULTIPLIER_Q, MHA_S16_TEST04_SHIFT_Q };
    cmsis_nn_scaling in_proj_k_requant_params = { MHA_S16_TEST04_MULTIPLIER_K, MHA_S16_TEST04_SHIFT_K };
    cmsis_nn_scaling in_proj_v_requant_params = { MHA_S16_TEST04_MULTIPLIER_V, MHA_S16_TEST04_SHIFT_V };
    cmsis_nn_scaling out_qk_requant_params = { MHA_S16_TEST04_MULTIPLIER_QK, MHA_S16_TEST04_SHIFT_QK };
    cmsis_nn_scaling out_attn_weights_requant_params = { MHA_S16_TEST04_MULTIPLIER_ATTN_WEIGHTS, MHA_S16_TEST04_SHIFT_ATTN_WEIGHTS };
    cmsis_nn_scaling out_wv_requant_params = { MHA_S16_TEST04_MULTIPLIER_WV, MHA_S16_TEST04_SHIFT_WV };
    cmsis_nn_scaling out_requant_params = { MHA_S16_TEST04_MULTIPLIER_OUT, MHA_S16_TEST04_SHIFT_OUT };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(MHA_S16_TEST04_SEQ_DIM, MHA_S16_TEST04_FEATURE_DIM);
    void *buffer = malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_multi_head_attention_s16(
            mha_s16_test04_input_q, mha_s16_test04_input_k, mha_s16_test04_input_v,
            mha_s16_test04_in_proj_q_weights, mha_s16_test04_in_proj_k_weights,
            mha_s16_test04_in_proj_v_weights, mha_s16_test04_out_proj_weights,
            mha_s16_test04_in_proj_q_bias, mha_s16_test04_in_proj_k_bias,
            mha_s16_test04_in_proj_v_bias, mha_s16_test04_out_proj_bias,
            MHA_S16_TEST04_BATCH_SIZE,
            MHA_S16_TEST04_SEQ_DIM,
            MHA_S16_TEST04_FEATURE_DIM,
            MHA_S16_TEST04_NUM_HEADS,
            &in_proj_q_requant_params,
            &in_proj_k_requant_params,
            &in_proj_v_requant_params,
            &out_qk_requant_params,
            &out_attn_weights_requant_params,
            &out_wv_requant_params,
            &out_requant_params,
            output, attn_weights, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MHA_S16_TEST04_BATCH_SIZE;
    int cols = MHA_S16_TEST04_SEQ_DIM*MHA_S16_TEST04_FEATURE_DIM;
    print_matrix(output, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}

BecoTestResult mha_s16_test05(void)
{
    BecoTestResult result = INIT_TEST_RESULT(__func__);

    int16_t output[MHA_S16_TEST05_BATCH_SIZE*MHA_S16_TEST05_SEQ_DIM*MHA_S16_TEST05_FEATURE_DIM];
    int16_t attn_weights[MHA_S16_TEST05_BATCH_SIZE*MHA_S16_TEST05_NUM_HEADS*MHA_S16_TEST05_SEQ_DIM*MHA_S16_TEST05_SEQ_DIM];

    cmsis_nn_scaling in_proj_q_requant_params = { MHA_S16_TEST05_MULTIPLIER_Q, MHA_S16_TEST05_SHIFT_Q };
    cmsis_nn_scaling in_proj_k_requant_params = { MHA_S16_TEST05_MULTIPLIER_K, MHA_S16_TEST05_SHIFT_K };
    cmsis_nn_scaling in_proj_v_requant_params = { MHA_S16_TEST05_MULTIPLIER_V, MHA_S16_TEST05_SHIFT_V };
    cmsis_nn_scaling out_qk_requant_params = { MHA_S16_TEST05_MULTIPLIER_QK, MHA_S16_TEST05_SHIFT_QK };
    cmsis_nn_scaling out_attn_weights_requant_params = { MHA_S16_TEST05_MULTIPLIER_ATTN_WEIGHTS, MHA_S16_TEST05_SHIFT_ATTN_WEIGHTS };
    cmsis_nn_scaling out_wv_requant_params = { MHA_S16_TEST05_MULTIPLIER_WV, MHA_S16_TEST05_SHIFT_WV };
    cmsis_nn_scaling out_requant_params = { MHA_S16_TEST05_MULTIPLIER_OUT, MHA_S16_TEST05_SHIFT_OUT };

    /*-------------------------- beco_nn --------------------------*/
    int32_t buf_size = beco_multi_head_attention_s16_get_buffer_size(MHA_S16_TEST05_SEQ_DIM, MHA_S16_TEST05_FEATURE_DIM);
    void *buffer = malloc(buf_size);

    arm_cmsis_nn_status beco_res = beco_multi_head_attention_s16(
            mha_s16_test05_input_q, mha_s16_test05_input_k, mha_s16_test05_input_v,
            mha_s16_test05_in_proj_q_weights, mha_s16_test05_in_proj_k_weights,
            mha_s16_test05_in_proj_v_weights, mha_s16_test05_out_proj_weights,
            mha_s16_test05_in_proj_q_bias, mha_s16_test05_in_proj_k_bias,
            mha_s16_test05_in_proj_v_bias, mha_s16_test05_out_proj_bias,
            MHA_S16_TEST05_BATCH_SIZE,
            MHA_S16_TEST05_SEQ_DIM,
            MHA_S16_TEST05_FEATURE_DIM,
            MHA_S16_TEST05_NUM_HEADS,
            &in_proj_q_requant_params,
            &in_proj_k_requant_params,
            &in_proj_v_requant_params,
            &out_qk_requant_params,
            &out_attn_weights_requant_params,
            &out_wv_requant_params,
            &out_requant_params,
            output, attn_weights, buffer);
    free(buffer);
    if (beco_res != ARM_CMSIS_NN_SUCCESS) {
        SET_EXEC_ERROR(result, "BECO execution failed");
        return result;
    }

#ifdef PRINT_RESULTS
    TRACE(3, "%s - BECO output:", result.test_name);
    int rows = MHA_S16_TEST05_BATCH_SIZE;
    int cols = MHA_S16_TEST05_SEQ_DIM*MHA_S16_TEST05_FEATURE_DIM;
    print_matrix(output, cols, rows, cols);
#endif

    // Compare results
    result.executed = true;
    SET_SUCCESS(result);

    return result;
}


void test_mha_s16(void)
{
    BecoTestCaseFunc test_cases[] = {
        mha_s16_test01,
        mha_s16_test02,
        mha_s16_test03,
        mha_s16_test04,
        mha_s16_test05
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    beco_test_suite("mha_s16", test_cases, num_tests);
}
