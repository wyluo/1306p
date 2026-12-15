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
#ifndef __AUDIO_PROCESS_CFG_H__
#define __AUDIO_PROCESS_CFG_H__

#include <stddef.h>
#include <stdint.h>

#include "hal_location.h"

#if defined(AUDIO_ALGO_CP_ACCEL)
#define AUDIO_PROCESS_TEXT_LOC           SRAM_TEXT_LOC
#define AUDIO_PROCESS_RODATA_LOC         SRAM_RODATA_LOC
#define AUDIO_PROCESS_DATA_LOC           SRAM_DATA_LOC
#define AUDIO_PROCESS_BSS_LOC            SRAM_BSS_LOC
#define AUDIO_PROCESS_CP_CODE_LOC        CP_TEXT_SRAM_LOC
#else
#define AUDIO_PROCESS_TEXT_LOC
#define AUDIO_PROCESS_RODATA_LOC
#define AUDIO_PROCESS_DATA_LOC
#define AUDIO_PROCESS_BSS_LOC
#define AUDIO_PROCESS_CP_CODE_LOC
#endif

#if defined(AUDIO_ALGO_CP_ACCEL)
#ifndef AUDIO_ALGO_CP_PRE_ENABLED
#define AUDIO_ALGO_CP_PRE_ENABLED        1
#endif
#ifndef AUDIO_ALGO_CP_POST_ENABLED
#define AUDIO_ALGO_CP_POST_ENABLED       1
#endif
#else
#define AUDIO_ALGO_CP_PRE_ENABLED        0
#define AUDIO_ALGO_CP_POST_ENABLED       0
#endif

#ifndef AUDIO_PROCESS_CP_TRACE
#define AUDIO_PROCESS_CP_TRACE(n, s, ...) TRACE(n, "[audio_cp] " s, ##__VA_ARGS__)
#endif
#if defined(AUDIO_PROCESS_CP_DEBUG)
#define AUDIO_PROCESS_CP_DEBUG_TRACE(n, s, ...) AUDIO_PROCESS_CP_TRACE(n, s, ##__VA_ARGS__)
#else
#define AUDIO_PROCESS_CP_DEBUG_TRACE(n, s, ...) ((void)0)
#endif

#define AUDIO_PROCESS_CP_BUF_MODE_STATIC      0
#define AUDIO_PROCESS_CP_BUF_MODE_HEAP       1

#ifndef AUDIO_PROCESS_CP_BUF_MODE
#define AUDIO_PROCESS_CP_BUF_MODE        AUDIO_PROCESS_CP_BUF_MODE_STATIC
#endif

#ifndef AUDIO_PROCESS_CP_FRAME_SAMPLES_MAX
#define AUDIO_PROCESS_CP_FRAME_SAMPLES_MAX   1024
#endif

#ifndef AUDIO_PROCESS_CP_FRAME_CHANNELS_MAX
#define AUDIO_PROCESS_CP_FRAME_CHANNELS_MAX  2
#endif

#define AUDIO_PROCESS_CP_FRAME_SAMPLE_BYTES_MAX (sizeof(int32_t))

#define AUDIO_PROCESS_CP_FRAME_LEN_MAX \
    (AUDIO_PROCESS_CP_FRAME_SAMPLES_MAX * \
     AUDIO_PROCESS_CP_FRAME_CHANNELS_MAX * \
     AUDIO_PROCESS_CP_FRAME_SAMPLE_BYTES_MAX)

#define AUDIO_PROCESS_CP_STATIC_BUF_BYTES_MAX \
    ((((AUDIO_PROCESS_CP_FRAME_LEN_MAX) + sizeof(uint32_t) - 1) / sizeof(uint32_t)) * sizeof(uint32_t))

#ifdef __cplusplus
extern "C" {
#endif

void audio_heap_init(void *begin_addr, size_t size);
void *audio_malloc(size_t size);
void audio_free(void *p);
void *audio_calloc(size_t nmemb, size_t size);
void *audio_realloc(void *ptr, size_t size);
void audio_memory_info(size_t *total, size_t *used, size_t *max_used);

#ifdef __cplusplus
}
#endif

#endif
