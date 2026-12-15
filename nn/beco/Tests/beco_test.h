/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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


#ifndef __BECO_TEST_H__
#define __BECO_TEST_H__

#include <stdbool.h>
#include <string.h>

#include "beco_nn/beco_nnfunctions.h"
#include "beco_nn/beco_nnsupportfunctions.h"
#include "beco_dsp/beco_dspfunctions.h"

#include "hal_timer.h"
#include "hal_trace.h"
#include "dwt.h"

#ifndef TRACE
#define TRACE(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#endif
#ifndef TRACE_FLUSH
#define TRACE_FLUSH()           NORM_LOG_FLUSH()
#endif

#define BECO_GET_TIME_ENTER(id) \
    static uint32_t s_time##id, e_time##id, n_cycle##id, lock##id; \
    dwt_enable();   \
    TRACE_FLUSH();  \
    hal_sys_timer_delay(16);    \
    s_time##id = hal_fast_sys_timer_get();  \
    lock##id = int_lock();  \
    dwt_reset_cycle_cnt();

#define BECO_GET_TIME_EXIT(id, func)    \
    n_cycle##id = dwt_read_cycle_cnt(); \
    int_unlock(lock##id);   \
    e_time##id = hal_fast_sys_timer_get();  \
    TRACE_FLUSH();  \
    hal_sys_timer_delay(16);    \
    TRACE(3, "[%s] cost %dus cycle: %d at sysfreq %d", \
        func, \
        FAST_TICKS_TO_US(e_time##id - s_time##id), \
        n_cycle##id, \
        hal_sys_timer_calc_cpu_freq(5, 0));

BECO_C_DECLARATIONS_START

typedef struct {
    const char* test_name;
    bool executed;
    bool result_match;
    const char* error_msg;
} BecoTestResult;

typedef BecoTestResult (*BecoTestCaseFunc)(void);
#define BECO_TEST_MAX_CASES 64

static inline void beco_test_suite(const char* suite_name,
                                   BecoTestCaseFunc test_cases[],
                                   int count)
{
    // Statistics counters
    int executed = 0;
    int failed = 0;
    int matched = 0;
    int mismatched = 0;

    // Print header
    TRACE(3, "========================================");
    TRACE(3, "Test Case: %s", suite_name);
    TRACE(3, "Total    : %d", count);
    TRACE(3, "========================================");

    // Execute tests and collect results
    BecoTestResult results[BECO_TEST_MAX_CASES];
    for (int i = 0; i < count; i++) {
        results[i] = test_cases[i]();

        if (results[i].executed) {
            executed++;
            if (results[i].result_match) {
                matched++;
            } else {
                mismatched++;
            }
        } else {
            failed++;
        }
    }

    // Print summary table
    TRACE(3, "----------------------------------------");
    TRACE(3, "  Executed    : %d, Failed        : %d", executed, failed);
    TRACE(3, "  Matched     : %d, Mismatched    : %d", matched, mismatched);
    TRACE(3, "----------------------------------------");

    // Print details only if there are failures
    if (failed > 0 || mismatched > 0) {
        TRACE(3, "*** FAILED / MISMATCHED CASES ***");
        for (int i = 0; i < count; i++) {
            if (!results[i].executed) {
                TRACE(3, "  [FAIL] %s - Execution error: %s",
                      results[i].test_name,
                      results[i].error_msg ? results[i].error_msg : "Unknown error");
            } else if (!results[i].result_match) {
                TRACE(3, "  [MISMATCH] %s - %s",
                      results[i].test_name,
                      results[i].error_msg ? results[i].error_msg : "Output mismatch");
            }
        }
        TRACE(3, "*** END OF FAILURES ***");
    } else {
        TRACE(3, "Status: ALL TESTS PASSED !!!");
    }

    TRACE(3, "========================================\n");
}

/** Initialize a TestResult with defaults. */
#define INIT_TEST_RESULT(name) \
    { \
        (name),  /* test_name   */ \
        false,   /* executed    */ \
        false,   /* result_match*/ \
        nullptr  /* error_msg   */ \
    }

/** Mark test as passed */
#define SET_SUCCESS(result) \
    do { \
        (result).executed = true; \
        (result).result_match = true; \
        (result).error_msg = nullptr; \
    } while(0)

/** Mark test as output mismatch */
#define SET_FAILURE(result, msg) \
    do { \
        (result).executed = true; \
        (result).result_match = false; \
        (result).error_msg = (msg); \
    } while(0)

/** Mark test as crashed/execution error */
#define SET_EXEC_ERROR(result, msg) \
    do { \
        (result).executed = false; \
        (result).result_match = false; \
        (result).error_msg = (msg); \
    } while(0)


// beco dsp test functions
void test_beco_mat_mult(void);
void test_beco_fir(void);

// beco nn test functions
void test_fully_connected_s8(void);
void test_fully_connected_s16(void);
void test_convolve_common_s8(void);
void test_convolve_common_s16(void);
void test_convolve_pointwise_s8(void);
void test_convolve_pointwise_s16(void);
void test_convolve_depthwise_s8(void);
void test_convolve_depthwise_s16(void);
void test_transpose_conv_common_s8(void);
void test_transpose_conv_common_s16(void);
void test_transpose_conv_depthwise_s8(void);
void test_transpose_conv_depthwise_s16(void);
void test_batch_matmul_s8(void);
void test_batch_matmul_s16(void);
void test_nn_mat_mult_s8(void);
void test_nn_mat_mult_s16(void);
void test_nn_mat_mult_s16s16(void);
void test_avg_pooling_s8(void);
void test_avg_pooling_s16(void);
void test_max_pooling_s8(void);
void test_max_pooling_s16(void);
void test_gru_s16(void);
void test_bi_gru_s16(void);
void test_lstm_s16(void);
void test_bi_lstm_s16(void);
void test_mha_s8(void);
void test_mha_s16(void);

// beco performance test functions
void beco_performance_test(void);

BECO_C_DECLARATIONS_END
#endif /*__BECO_TEST_H__*/
