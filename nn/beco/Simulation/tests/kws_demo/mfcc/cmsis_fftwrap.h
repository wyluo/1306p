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

#ifndef CMSIS_FFTWRAP_H
#define CMSIS_FFTWRAP_H

#include "custom_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

void *cmsis_f32_fft_init_with_custom_allocator(int size, int mode, custom_allocator *allocator);

void *cmsis_f32_fft_init(int size, int mode);

void cmsis_f32_fft_destroy(void *table);

void cmsis_f32_fft(void *table, float *in, float *out);

void cmsis_f32_ifft(void *table, float *in, float *out);

#ifdef __cplusplus
}
#endif

#endif
