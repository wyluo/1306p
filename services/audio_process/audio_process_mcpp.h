/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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
#ifndef __AUDIO_PROCESS_MCPP_H__
#define __AUDIO_PROCESS_MCPP_H__

#include "plat_types.h"
#include "hal_aud.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef AUDIO_DSP_ACCEL
int audio_process_mcpp_enable(bool en);

int32_t audio_process_mcpp_open(enum AUD_SAMPRATE_T sample_rate, enum AUD_BITS_T sample_bits, enum AUD_CHANNEL_NUM_T sw_ch_num, int32_t frame_size);
int32_t audio_process_mcpp_close(void);
int32_t audio_process_mcpp_process(void *in, void *out, uint32_t pcm_len);
#endif

#ifdef __cplusplus
}
#endif

#endif /*__AUDIO_PROCESS_MCPP_H__*/