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

#include "cmsis_fftwrap.h"
#include "arm_math.h"

struct cmsis_f32_config {
   custom_allocator *allocator;

   float *in;
   float *out;
   arm_rfft_fast_instance_f32 fft;

   int N;
   int mode;
};

#include <stdio.h>
#define ASSERT(cond, str, ...)      { if (!(cond)) { fprintf(stderr, str, ##__VA_ARGS__); while(1); } }

void *cmsis_f32_fft_init_with_custom_allocator(int size, int mode, custom_allocator *allocator)
{
    struct cmsis_f32_config *st = allocator->malloc(sizeof(struct cmsis_f32_config));

    st->allocator = allocator;
    st->mode = mode;

    st->in = st->allocator->malloc(sizeof(float) * size);

    if (st->mode) {
        st->out = st->allocator->malloc(sizeof(float) * size);
    } else {
        st->out = NULL;
    }

    arm_status status = arm_rfft_fast_init_f32(&(st->fft), size);
    ASSERT(status == ARM_MATH_SUCCESS, "FFTWRAP: arm cmsis f32 fft init error %d", status);

    st->N = size;

    return st;
}

void *cmsis_f32_fft_init(int size, int mode)
{
    return cmsis_f32_fft_init_with_custom_allocator(size, mode, default_allocator());
}

void cmsis_f32_fft_destroy(void *table)
{
    struct cmsis_f32_config *st = (struct cmsis_f32_config *)table;

    st->allocator->free(st->in);

    if (st->mode) {
        st->allocator->free(st->out);
    }

    st->allocator->free(st);
}

void cmsis_f32_fft(void *table, float *in, float *out)
{
    struct cmsis_f32_config *st = (struct cmsis_f32_config *)table;
    const int N = st->N;

    float *iptr = st->in;
    float *optr = NULL;

    if (st->mode) { 
        optr = st->out;
    } else {
        optr = out;
    }

    /* We need to make a copy as fft modify input data */
    arm_copy_f32(in, iptr, N);

    arm_rfft_fast_f32(&(st->fft), iptr, optr, 0);

    if (st->mode) {    
        out[0] = optr[0];
        for (int i = 1; i < N - 1; i++) {
            out[i] = optr[i + 1];
        }
        out[N - 1] = optr[1];
    }

#if 0
    arm_scale_f32(out, 1.f / N, out, N);
#endif
}

void cmsis_f32_ifft(void *table, float *in, float *out)
{
    struct cmsis_f32_config *st = (struct cmsis_f32_config *)table;
    const int N = st->N;
    float *iptr = st->in;

#if 0
    arm_scale_f32(in, N, in, N);
#endif

    if (st->mode) {   
        iptr[0] = in[0];
        iptr[1] = in[N - 1];
        for (int i = 1; i < N - 1; i++) {
            iptr[i + 1] = in[i];
        }
    } else {
        iptr = in;
    }

    arm_rfft_fast_f32(&(st->fft), iptr, out, 1);
}
