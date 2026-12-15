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

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "hal_trace.h"
#include "cmsis_fftwrap.h"
#include "mfcc.h"

static inline float MelScale(float freq) {
    return 1127.0f * logf(1.0f + freq / 700.0f);
}

MfccState *mfcc_create(custom_allocator *allocator, uint32_t sample_rate, uint32_t num_bins, uint32_t frame_len)
{
    TRACE(3, "[%s], create mfcc %d %d %d.", __func__, sample_rate, num_bins, frame_len);
    MfccState *st= (MfccState *)allocator->malloc(1 * sizeof(MfccState));
    st->sample_rate = sample_rate;
    st->num_fbank_bins = num_bins;
    st->frame_len = frame_len;
    // Round-up to nearest power of 2.
    st->nfft = 1 << (int)ceil(log(frame_len) / log(2));

    st->frame = (float*)allocator->malloc((st->nfft)*sizeof(float));
    st->ft = (float*)allocator->malloc((st->nfft)*sizeof(float));

    st->mel_energies = (float*)allocator->malloc(st->num_fbank_bins * sizeof(float));
    st->window_func = (float*)allocator->malloc(st->frame_len * sizeof(float));

    uint32_t i;
    for (i = 0; i < st->frame_len; i++) {
        st->window_func[i] = 0.5 - 0.5*(float)cosf(M_2PI * ((float)i) / (st->frame_len));
    }

    // create mel filterbank
    // An extra center frequency is computed at the top to get the upper
    // limit on the high side of the final triangular filter.
    st->center_frequencies_ = (float*)allocator->malloc((st->num_fbank_bins+1) *  sizeof(float));

    uint32_t num_fft_bins = st->nfft/2;
    float mel_low_freq = MelScale(MEL_LOW_FREQ);
    float mel_high_freq = MelScale(MEL_HIGH_FREQ);
    float mel_freq_delta = (mel_high_freq - mel_low_freq) / (st->num_fbank_bins+1);

    for (i = 0; i < st->num_fbank_bins + 1; ++i)  {
        st->center_frequencies_[i] = mel_low_freq + (mel_freq_delta * (i + 1));
    }
    float fft_bin_width = ((float)st->sample_rate) / st->nfft;
    // Always exclude DC; emulate HTK.
    // st->start_index_ = (int)(1.5 + ((float)MEL_LOW_FREQ / fft_bin_width));
    st->start_index_ = (uint32_t)(1.0 + ((float)MEL_LOW_FREQ / fft_bin_width));
    st->end_index_ = (uint32_t)((float)MEL_HIGH_FREQ / fft_bin_width);

    // Maps the input spectrum bin indices to filter bank channels/indices. For
    // each FFT bin, band_mapper tells us which channel this bin contributes to
    // on the right side of the triangle.  Thus this bin also contributes to the
    // left side of the next channel's triangle response.
    // st->band_mapper_ = (float*)allocator->malloc((num_fft_bins+1) *  sizeof(float));
    st->band_mapper_ = (int32_t*)allocator->malloc((num_fft_bins+1) *  sizeof(int32_t));

    int32_t channel = 0;
    for (i = 0; i < num_fft_bins+1; ++i) {
        float melf = MelScale(i * fft_bin_width);
        if ((i < st->start_index_) || (i > st->end_index_)) {
            st->band_mapper_[i] = -2;  // Indicate an unused Fourier coefficient.
        } else {
            while ((st->center_frequencies_[channel] < melf) && (channel < (int32_t)(st->num_fbank_bins))) {
                ++channel;
            }
            st->band_mapper_[i] = channel - 1;  // Can be == -1
        }
    }

    // Create the weighting functions to taper the band edges.  The contribution
    // of any one FFT bin is based on its distance along the continuum between two
    // mel-channel center frequencies.  This bin contributes weights_[i] to the
    // current channel and 1-weights_[i] to the next channel.
    st->weights_ = (float*)allocator->malloc((num_fft_bins+1) *  sizeof(float));

    for (i = 0; i < num_fft_bins+1; ++i) {
        channel = (int)st->band_mapper_[i];
        if ((i < st->start_index_) || (i > st->end_index_)) {
            st->weights_[i] = 0.0;
        } else {
            if (channel >= 0) {
                st->weights_[i] = (st->center_frequencies_[channel + 1] - MelScale(i * fft_bin_width)) /
                                  (st->center_frequencies_[channel + 1] - st->center_frequencies_[channel]);
            } else {
                st->weights_[i] = (st->center_frequencies_[0] - MelScale(i * fft_bin_width)) /
                                  (st->center_frequencies_[0] - mel_low_freq);
            }
        }
    }

    // st->dct_matrix = mfcc_create_dct_matrix(st->num_fbank_bins, NUM_MFCC_COEFFS);

    st->fft_lookup = cmsis_f32_fft_init_with_custom_allocator(st->nfft, 1, allocator);

    return st;
}

int32_t mfcc_destroy(MfccState* st, custom_allocator *allocator)
{
    cmsis_f32_fft_destroy(st->fft_lookup);

    allocator->free(st->frame);
    allocator->free(st->ft);
    allocator->free(st->mel_energies);
    allocator->free(st->window_func);
    allocator->free(st->center_frequencies_);
    allocator->free(st->band_mapper_);
    allocator->free(st->weights_);
    // free(st->dct_matrix);
    allocator->free(st);
    return 0;
}

static void arm_scale_int16_f32(
  const int16_t *pSrc,
        float32_t scale,
        float32_t *pDst,
        uint32_t blockSize)
{
  /* Loop unrolling: Compute 4 outputs at a time */
  uint32_t blkCnt = blockSize >> 2U;

  while (blkCnt > 0U)
  {
    float32_t in1, in2, in3, in4;

    /* C = A * scale */

    /* Scale input and store result in destination buffer. */
    in1 = (*pSrc++) * scale;

    in2 = (*pSrc++) * scale;

    in3 = (*pSrc++) * scale;

    in4 = (*pSrc++) * scale;

    *pDst++ = in1;
    *pDst++ = in2;
    *pDst++ = in3;
    *pDst++ = in4;

    /* Decrement loop counter */
    blkCnt--;
  }

  /* Loop unrolling: Compute remaining outputs */
  blkCnt = blockSize % 0x4U;

  while (blkCnt > 0U)
  {
    /* Scale input and store result in destination buffer. */
    *pDst++ = (*pSrc++) * scale;

    /* Decrement loop counter */
    blkCnt--;
  }
}

int32_t mfcc_process(MfccState* st, int16_t *data)
{
    int32_t N = st->nfft;
    uint32_t i;
    int32_t num_fbank_bins = (int32_t)st->num_fbank_bins;

    // //TensorFlow way of normalizing .wav data to (-1,1)
    // for (i = 0; i < st->frame_len; i++) {
    //     st->frame[i] = (float)data[i] / (1 << 15);
    // }
    //Normalizing data to (-1,1)
    float scale_val = 1.0f/32768;
    arm_scale_int16_f32(data, scale_val, st->frame, st->frame_len);

    //Fill up remaining with zeros
    memset(&st->frame[st->frame_len], 0, sizeof(float) * (st->nfft - st->frame_len));

    //Add window
    arm_mult_f32(st->frame, st->window_func, st->frame, st->frame_len);

    //FFT
    cmsis_f32_fft(st->fft_lookup, st->frame, st->ft);

    // Power spectrum
    st->ft[0] = st->ft[0] * st->ft[0];
    arm_cmplx_mag_squared_f32(st->ft+1,st->ft+1,N/2-1);
    st->ft[N / 2] = st->ft[N - 1] * st->ft[N - 1];

    memset(st->mel_energies, 0, sizeof(float) * num_fbank_bins);

    float *ft_ptr = st->ft + st->start_index_;
    float *weights_ptr = st->weights_ + st->start_index_;
    int32_t *band_mapper_ptr = st->band_mapper_ +  st->start_index_;
    for (i = st->start_index_; i <= st->end_index_; i++)  {
        // float spec_val;
        // arm_sqrt_f32(st->ft[i], &spec_val);
        float spec_val = *ft_ptr++;
        float weighted = spec_val * (*weights_ptr++);
        int32_t channel = *band_mapper_ptr++;
        if (channel >= 0 && channel < num_fbank_bins) {
            st->mel_energies[channel] += weighted;
        }
        channel++;
        if (channel < num_fbank_bins) {
            st->mel_energies[channel] += spec_val - weighted;  // Left side of triangle
        }
    }


    //Take log
    for (i = 0; i < st->num_fbank_bins; i++) {
        if(st->mel_energies[i] == 0.0) {
            st->mel_energies[i] = FLT_MIN;
        }
        // st->mel_energies[bin] = logf(st->mel_energies[bin]);
        st->mel_energies[i] = logf(st->mel_energies[i]);
    }

    /*
    //Take DCT. Uses matrix mul.
    for (i = 0; i < NUM_MFCC_COEFFS; i++) {
        float sum = 0.0;
        for (j = 0; j < st->num_fbank_bins; j++) {
            sum += st->dct_matrix[i*st->num_fbank_bins+j] * st->mel_energies[j];
        }
        mfcc_out[i] = sum;

    }
    */

    return 0;
}

