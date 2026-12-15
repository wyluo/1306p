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
#ifndef __AUDIO_PROCESS_CP_H__
#define __AUDIO_PROCESS_CP_H__

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool audio_process_cp_is_enabled(void);
uint32_t audio_process_cp_get_buffer_size(uint32_t frame_len, uint32_t sw_ch_num, uint32_t hw_ch_num);
uint32_t audio_process_cp_get_mem_size(uint32_t frame_len, uint32_t sw_ch_num, uint32_t hw_ch_num);
int audio_process_cp_open(uint32_t sample_rate, uint32_t sample_bits,
                          uint32_t sw_ch_num, uint32_t hw_ch_num,
                          int32_t frame_size, void *eq_buf, uint32_t len);
int audio_process_cp_close(void);
int audio_process_cp_process(uint8_t *buf, uint32_t *len);
int audio_process_cp_algo(uint8_t *buf, uint32_t *len);
uint32_t audio_process_cp_get_frame_index(void);

#ifdef __cplusplus
}
#endif

#endif
