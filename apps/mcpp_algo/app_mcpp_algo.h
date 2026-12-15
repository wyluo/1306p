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
#ifndef __APP_MCPP_ALGO_H__
#define __APP_MCPP_ALGO_H__

#include "app_mcpp_comm.h"

#define APP_MCPP_ALGO_REGISTER(algo_name, algo_process_stream)  \
    static const algo_descriptor_t algo_process_stream##_descriptor \
    __attribute__((used, section(".mcpp_algo_descriptor_table"))) = \
    {(algo_name), (&algo_process_stream)};

#define CALC_MIPS_CNT_THD_MS                     (3000)

/**
 *  1. If SYSFREQ_VALUE_FOR_CALC_MCPS is not 0, just use this vaule to calculate MCPS.
 *     So make sure the SYSFREQ_VALUE_FOR_CALC_MCPS is correctly.
 *  2. If SYSFREQ_VALUE_FOR_CALC_MCPS is 0, stream_mcps module will get sys_freq in real time.
 *     This will cause pop noise.
 */
#define SYSFREQ_VALUE_FOR_CALC_MCPS              (96)

uint32_t get_mcpp_algo_heap_buffer_size(const char *name);
extern void pcm_process_send_ctl_to_client(const char *algo_name, int32_t ctl, void *ptr, uint16_t ptr_len);

#endif // __APP_MCPP_ALGO_H__
