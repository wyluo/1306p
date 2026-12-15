/***************************************************************************
 *
 * Copyright 2015-2019 BES.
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
#ifndef __A2DP_DECODER_CP_H__
#define __A2DP_DECODER_CP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

enum CP_PROC_DELAY_T {
    CP_PROC_DELAY_0_FRAME = 0,
    CP_PROC_DELAY_1_FRAME,
    CP_PROC_DELAY_2_FRAMES,

    CP_PROC_DELAY_QTY,
};

enum CP_EMPTY_OUT_FRM_T {
    CP_EMPTY_OUT_FRM_OK,
    CP_EMPTY_OUT_FRM_WORKING,
    CP_EMPTY_OUT_FRM_ERR,
};

typedef int (*A2DP_CP_DECODE_T)(void);

typedef int (*A2DP_CP_PCM_PRE_PROC_T)(uint8_t *pcm, uint32_t *pcm_bytes,
                                       uint32_t bits_depth);

/* Called by each codec right after a2dp_cp_decoder_init() to declare:
 *   - header_size    : sizeof(struct A2DP_CP_xxx_OUT_FRM_INFO_T)
 *   - pcm_len_offset : offsetof(struct A2DP_CP_xxx_OUT_FRM_INFO_T, pcm_len)
 *                      (the pcm_len field is uint16_t in every codec)
 *   - bits_depth     : 16 / 24 / 32, forwarded to the post-proc callback
 */
#define A2DP_CP_OUT_FRM_OFFSETOF(type, member) __builtin_offsetof(type, member)

void a2dp_cp_set_out_info(uint16_t header_size,
                          uint16_t pcm_len_offset,
                          uint32_t bits_depth);

/* Register / unregister (pass NULL to disable) the CP-side post-processing
 * callback. Call this ONCE at system init; it survives codec switches. */
void a2dp_cp_register_pre_proc(A2DP_CP_PCM_PRE_PROC_T cb);
#if !defined(UNIFY_HEAP_ENABLED)
void a2dp_cp_heap_init(void);

void *a2dp_cp_heap_malloc(uint32_t size);

void *a2dp_cp_heap_cmalloc(uint32_t size);

void *a2dp_cp_heap_realloc(void *rmem, uint32_t newsize);

void a2dp_cp_heap_free(void *rmem);
#endif
int a2dp_cp_init(A2DP_CP_DECODE_T decode_func, enum CP_PROC_DELAY_T delay);

int a2dp_cp_deinit(void);

int a2dp_cp_decoder_init(uint32_t out_frame_len, uint8_t max_frames);

int a2dp_cp_put_in_frame(const void *buf1, uint32_t len1, const  void *buf2, uint32_t len2);

int a2dp_cp_get_in_frame(void **p_buf, uint32_t *p_len);

int a2dp_cp_consume_in_frame(void);

uint32_t a2dp_cp_get_in_frame_index(void);

uint32_t a2dp_cp_get_in_frame_cnt_by_index(uint32_t ridx);

void a2dp_cp_reset_frame(void);

bool a2dp_cp_get_in_frame_reset_status(void);

enum CP_EMPTY_OUT_FRM_T a2dp_cp_get_emtpy_out_frame(void **p_buf, uint32_t *p_len);

int a2dp_cp_consume_emtpy_out_frame(void);

int a2dp_cp_get_full_out_frame(void **p_buf, uint32_t *p_len);

int a2dp_cp_consume_full_out_frame(void);

unsigned int set_cp_reset_flag(uint8_t evt);

bool is_cp_need_reset(void);

bool is_cp_init_done(void);

#ifdef A2DP_NO_CPINCACHE
audio_node_t* get_in_frame_node(void);
void set_in_frame_node(audio_node_t* node);
#endif

#ifdef __cplusplus
}
#endif

#endif

