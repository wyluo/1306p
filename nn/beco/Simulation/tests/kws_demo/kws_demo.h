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

#ifndef __KWS_DEMO_H__
#define __KWS_DEMO_H__

#include <stdint.h>
#include <stdbool.h>
#include "custom_allocator.h"

struct KwsDemoState_;
typedef struct KwsDemoState_ KwsDemoState;

#ifdef __cplusplus
extern "C" {
#endif

KwsDemoState *kws_demo_create(uint32_t sample_rate,
                              uint32_t frame_len,
                              float thres,
                              custom_allocator *allocator);

void kws_demo_destory(KwsDemoState* st);

int32_t kws_demo_process(KwsDemoState* st, int16_t *pcm_in, uint32_t pcm_len);

#ifdef __cplusplus
}
#endif


#endif

