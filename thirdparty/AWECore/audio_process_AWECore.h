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
#ifndef __AUDIO_PROCESS_AWECORE_H__
#define __AUDIO_PROCESS_AWECORE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <string.h>
#include "kfifo.h"
#include "hal_aud.h"
#include "hal_trace.h"

#ifndef AWE_BLOCK_SIZE
#define AWE_BLOCK_SIZE          32
#endif

#if (AWE_BLOCK_SIZE != 32) && (AWE_BLOCK_SIZE != 64) && \
    (AWE_BLOCK_SIZE != 128)
#error "AWE_BLOCK_SIZE must be 32, 64, or 128"
#endif

/*
 * Static buffer capacity (worst case: 2ch, 24-bit-in-32bit).
 * Used for static arrays that can't be sized at runtime.
 */
#define AWE_MAX_CH_NUM          2
#define AWE_MAX_SAMPLE_BYTES    4
#define AWE_MAX_BLOCK_BYTES     ((AWE_BLOCK_SIZE) * AWE_MAX_CH_NUM * AWE_MAX_SAMPLE_BYTES)
#define AWE_MAX_FIFO_SIZE       (2 * AWE_MAX_BLOCK_BYTES)

struct awe_config {
    enum AUD_SAMPRATE_T     sample_rate;
    enum AUD_BITS_T         sample_bits;
    enum AUD_CHANNEL_NUM_T  ch_num;
    int32_t                 frame_size;
    const unsigned int     *awb_array;
    unsigned int           awb_len;
};

#define AWE_DEBUG_ENABLE    0
#if AWE_DEBUG_ENABLE
#define AWE_DEBUG(attr, str, ...)   TR_INFO(attr, str, ##__VA_ARGS__)
#else
#define AWE_DEBUG(attr, str, ...)
#endif

#define AWE_DEBUG_ASSERT    1
#if AWE_DEBUG_ASSERT
#define AWE_ASSERT(n, s, ...)       ASSERT(n, s , ##__VA_ARGS__)
#else
#define AWE_ASSERT(attr, str, ...)
#endif

int awe_open(const struct awe_config *cfg);
int awe_process(uint8_t *buf, uint32_t len);
void awe_close(void);
void awe_core_init(void);
void awe_reset_dynamic_buffer(void);

uint32_t awe_get_frame_bytes(void);
uint32_t awe_get_block_bytes(void);

#ifdef __cplusplus
}
#endif

#endif
