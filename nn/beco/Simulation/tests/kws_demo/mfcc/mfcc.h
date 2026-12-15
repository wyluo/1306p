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

#ifndef __KWS_DEMO_MFCC_H__
#define __KWS_DEMO_MFCC_H__

#include <stdint.h>
#include "arm_math.h"
#include "custom_allocator.h"

#define MEL_LOW_FREQ 20
#define MEL_HIGH_FREQ 8000

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define M_2PI 6.283185307179586476925286766559005

struct MfccState_;
typedef struct MfccState_ MfccState;

struct  MfccState_{
    uint32_t sample_rate;
    uint32_t num_fbank_bins;
    uint32_t frame_len;
    uint32_t nfft;

    float   *frame;
    float   *ft;
    void    *fft_lookup;

    float   *mel_energies;
    float   *window_func;
    // float   *dct_matrix;
    float   *center_frequencies_;
    // float   *band_mapper_;
    int32_t     *band_mapper_;
    float   *weights_;
    uint32_t start_index_;
    uint32_t end_index_;
};

#ifdef __cplusplus
extern "C" {
#endif

MfccState *mfcc_create(custom_allocator *allocator, uint32_t sample_rate, uint32_t num_bins, uint32_t frame_len);
int32_t mfcc_destroy(MfccState* st, custom_allocator *allocator);
int32_t mfcc_process(MfccState* st, int16_t *data);

#ifdef __cplusplus
}
#endif

#endif


