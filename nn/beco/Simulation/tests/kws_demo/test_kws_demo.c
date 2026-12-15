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

#include "hal_trace.h"
#include "hal_timer.h"
#include "dwt.h"

#include "kws_demo.h"
#include "hwtest.h"

#define HEAP_BUFF_SIZE  (150*1024)
static uint8_t heap_buff[HEAP_BUFF_SIZE];
#include "heap_api.h"


void test_kws_demo(void)
{
    TRACE(3, "===== test_kws_demo START =====");

    // Init buffer
    med_heap_init(heap_buff, HEAP_BUFF_SIZE);
    custom_allocator *allocator = default_allocator();

    const int sample_rate = 16000;
    const int frame_len = 320;
    const float thres = 0.8f;
    KwsDemoState *kws_st = kws_demo_create(sample_rate, frame_len, thres, allocator);

    const int frame_cnt = 26;
    int16_t *pcm_data = (int16_t *)allocator->calloc(frame_cnt * frame_len, sizeof(int16_t));
    for (int i = 0; i < frame_cnt; i++) {
        kws_demo_process(kws_st, pcm_data + i * frame_len, frame_len);
    }

    kws_demo_destory(kws_st);
    allocator->free(pcm_data);

    TRACE(3, "===== test_kws_demo END =====");
}

