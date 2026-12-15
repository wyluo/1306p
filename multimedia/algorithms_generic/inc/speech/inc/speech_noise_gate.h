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
#ifndef _SPEECH_NOISE_GATE_H_
#define _SPEECH_NOISE_GATE_H_

#include <stdint.h>
#include "custom_allocator.h"

/**
 * @file  speech_noise_gate.h
 * @brief Sample-domain noise gate for 16-bit mono PCM.
 *
 * Tracks a peak envelope with asymmetric smoothing (factor_up for rising,
 * factor_down for falling levels) and right-shifts samples by data_shift bits
 * while the smoothed level is below data_threshold.
 *
 * @par Example
 * @code{.c}
 * NoisegateConfig cfg = {
 *     .bypass         = 0,
 *     .data_threshold = 640,    // about -34 dBFS at 16-bit full scale
 *     .data_shift     = 1,      // attenuate 6 dB while gated
 *     .factor_up      = 0.001f, // rising envelope time constant, 1 ms
 *     .factor_down    = 0.5f,   // falling envelope time constant, 500 ms
 * };
 *
 * NoisegateState *st = speech_noise_gate_create_with_custom_allocator(16000, 240, &cfg, default_allocator());
 * int16_t frame[240];                // filled with one 15 ms mono frame
 * speech_noise_gate_process(st, frame, 240);
 * speech_noise_gate_destroy(st);
 * @endcode
 */

/**
 * @brief Noise gate configuration.
 */
typedef struct {
    int32_t     bypass;         /**< Non-zero bypasses the gate: samples pass unchanged. */
    int32_t     data_threshold; /**< Linear 16-bit amplitude threshold; while the smoothed
                                 *  envelope is below it, samples are attenuated. */
    int32_t     data_shift;     /**< Right shift applied below the threshold; each step gives
                                 *  6 dB attenuation and 0 disables attenuation. */
    float       factor_up;      /**< Rising envelope time constant in seconds; larger values
                                 *  react more slowly to level increases. */
    float       factor_down;    /**< Falling envelope time constant in seconds; larger values
                                 *  keep the envelope high longer after the signal drops. */
} NoisegateConfig;

struct NoisegateState_;

typedef struct NoisegateState_ NoisegateState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief      Create a noise gate instance with the default allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Expected frame size in samples (informational; processing
 *                          is not restricted to it).
 * @param[in]  cfg          Initial configuration.
 *
 * @return     State handle, or NULL if allocation fails.
 */
NoisegateState* speech_noise_gate_create(int32_t sample_rate, int32_t frame_size, const NoisegateConfig *cfg);

/**
 * @brief      Create a noise gate instance with a custom allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Expected frame size in samples (informational; processing
 *                          is not restricted to it).
 * @param[in]  cfg          Initial configuration.
 * @param[in]  allocator    Allocator used for the state.
 *
 * @return     State handle, or NULL if allocation fails.
 */
NoisegateState *speech_noise_gate_create_with_custom_allocator(int32_t sample_rate, int32_t frame_size, const NoisegateConfig *cfg, custom_allocator *allocator);

/**
 * @brief      Destroy a noise gate instance.
 *
 * @param[in]  st  State handle.
 *
 * @return     0 on success.
 */
int32_t speech_noise_gate_destroy(NoisegateState *st);

/**
 * @brief      Apply a new configuration at runtime.
 *
 * @param[in]  st   State handle.
 * @param[in]  cfg  New configuration.
 *
 * @return     0 on success.
 */
int32_t speech_noise_gate_set_config(NoisegateState *st, const NoisegateConfig *cfg);

/**
 * @brief      Process 16-bit PCM in place, attenuating samples below the gate threshold.
 *
 * @param[in]  st       State handle.
 * @param[in,out] pcm_buf  Mono sample buffer, modified in place.
 * @param[in]  pcm_len  Number of samples (not bytes) in pcm_buf.
 *
 * @return     0 on success.
 */
int32_t speech_noise_gate_process(NoisegateState *st, int16_t *pcm_buf, int32_t pcm_len);

#ifdef __cplusplus
}
#endif

#endif
