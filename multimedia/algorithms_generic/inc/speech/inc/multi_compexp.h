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
#ifndef MULTI_COMPEXP_H
#define MULTI_COMPEXP_H

#include <stdint.h>
#include "compexp.h"
#include "custom_allocator.h"

/**
 * @file  multi_compexp.h
 * @brief Multi-band compressor/expander.
 *
 * Splits a mono PCM stream into up to two bands with a crossover (LPF on the
 * low band, HPF on the high band) at xover_freq[0], applies an independent
 * Compexp to each band and sums the results. With num == 1 the crossover is
 * skipped and only params[0] is used.
 *
 * 16-bit input is handled by multi_compexp_process(), 24-bit data stored in
 * int32_t by multi_compexp_process_int24(). pcm_len is the number of samples
 * in the buffer, never bytes.
 *
 * @par Example
 * @code{.c}
 * MultiCompexpConfig cfg = {
 *     .bypass     = 0,                  // reserved; set_config keeps bypass off
 *     .num        = 2,
 *     .xover_freq = {4000},             // Hz
 *     .order      = 4,                  // even; order/2 biquads per crossover
 *     .params     = {
 *         {   // low band, defaults of tx_compexp in speech_cfg_default.c
 *             .bypass           = 0,
 *             .type             = 0,        // 0 dB-domain smoothing, 1 linear gain
 *             .comp_threshold   = -25.0f,   // dB
 *             .comp_ratio       = 3.0f,
 *             .expand_threshold = -60.0f,   // dB
 *             .expand_ratio     = 0.333f,
 *             .attack_time      = 0.008f,   // s
 *             .release_time     = 0.06f,    // s
 *             .makeup_gain      = 15.0f,    // dB
 *             .delay            = 128,      // samples
 *             .tav              = 0.2f,
 *         },
 *         {   // high band, same defaults; tune independently when needed
 *             .bypass           = 0,
 *             .type             = 0,
 *             .comp_threshold   = -25.0f,
 *             .comp_ratio       = 3.0f,
 *             .expand_threshold = -60.0f,
 *             .expand_ratio     = 0.333f,
 *             .attack_time      = 0.008f,
 *             .release_time     = 0.06f,
 *             .makeup_gain      = 15.0f,
 *             .delay            = 128,
 *             .tav              = 0.2f,
 *         },
 *     },
 * };
 *
 * MultiCompexpState *st = multi_compexp_create_with_custom_allocator(16000, 240, &cfg, default_allocator());
 * int16_t frame[240];                 // filled with one 15 ms mono frame
 * multi_compexp_process(st, frame, 240);
 * multi_compexp_destroy(st);
 * @endcode
 */

#define MAX_COMPEXP_BAND_NUM (2)

/**
 * @brief Configuration of a multi-band compexp instance.
 */
typedef struct
{
    int32_t     bypass;     /**< Reserved; multi_compexp_set_config() currently forces bypass off. */
    int32_t     num;        /**< Number of bands: 1 or 2. Values greater than 2 are clamped to 2. */
    int32_t     xover_freq[MAX_COMPEXP_BAND_NUM - 1]; /**< Crossover frequency in Hz.
                                                       *  Only xover_freq[0] is used; if it is
                                                       *  >= sample_rate / 2, num is forced to 1. */
    int32_t     order;      /**< Crossover filter order; should be even (2*N). The LPF and HPF
                             *  each use order/2 biquad stages. */
    CompexpConfig params[MAX_COMPEXP_BAND_NUM]; /**< Per-band compexp settings: params[0] is the
                                                 *  low band, params[1] the high band (used when
                                                 *  num > 1). Thresholds are in dB, attack/release
                                                 *  times in seconds, makeup_gain in dB and delay
                                                 *  in samples (see CompexpConfig). */
} MultiCompexpConfig;

typedef struct MultiCompexpState_ MultiCompexpState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief      Create a multi-band compexp instance with the default allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Maximum number of samples in one processed frame (mono).
 * @param[in]  config       Initial configuration, copied into the state.
 *
 * @return     Newly created state handle.
 */
MultiCompexpState *multi_compexp_create(int32_t sample_rate, int32_t frame_size, const MultiCompexpConfig *config);

/**
 * @brief      Create a multi-band compexp instance with a custom allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Maximum number of samples in one processed frame (mono).
 * @param[in]  config       Initial configuration, copied into the state.
 * @param[in]  allocator    Allocator used for all internal buffers and the state.
 *
 * @return     Newly created state handle.
 */
MultiCompexpState *multi_compexp_create_with_custom_allocator(int32_t sample_rate, int32_t frame_size, const MultiCompexpConfig *config, custom_allocator *allocator);

/**
 * @brief      Destroy a multi-band compexp instance and free all its buffers.
 *
 * @param[in]  st  State handle, NULL is not supported.
 *
 * @return     0 on success.
 */
int32_t multi_compexp_destroy(MultiCompexpState *st);

/**
 * @brief      Apply a new configuration at runtime.
 *
 * Re-creates the crossover filters and Compexp states, so the current filter
 * history and envelope states are reset.
 *
 * @param[in]  st    State handle.
 * @param[in]  cfg   New configuration.
 *
 * @return     0 on success.
 */
int32_t multi_compexp_set_config(MultiCompexpState *st, const MultiCompexpConfig *cfg);

/**
 * @brief      Process one mono 16-bit PCM frame in place.
 *
 * @param[in]  st       State handle.
 * @param[in,out] pcm_buf  Sample buffer, modified in place.
 * @param[in]  pcm_len  Number of samples (not bytes) in pcm_buf.
 *
 * @return     0 on success.
 */
int32_t multi_compexp_process(MultiCompexpState *st, int16_t *pcm_buf, int32_t pcm_len);

/**
 * @brief      Process one mono 24-bit PCM frame in place.
 *
 * @param[in]  st       State handle.
 * @param[in,out] pcm_buf  Sample buffer of 24-bit samples stored in int32_t,
 *                      modified in place.
 * @param[in]  pcm_len  Number of samples (not bytes) in pcm_buf.
 *
 * @return     0 on success.
 */
int32_t multi_compexp_process_int24(MultiCompexpState *st, int32_t *pcm_buf, int32_t pcm_len);

/**
 * @brief      Get the MIPS estimate of the configured instance.
 *
 * @param[in]  st  State handle.
 *
 * @return     Reserved, currently always 0.
 */
float multi_compexp_get_required_mips(MultiCompexpState *st);

/**
 * @brief      Estimate the RAM required by a configuration.
 *
 * @param[in]  info  Stream description; info->frame_size is used.
 * @param[in]  cfg   Configuration to evaluate.
 *
 * @return     Required RAM in bytes.
 */
float multi_compexp_get_required_ram(const AudioStreamInfo *info, const MultiCompexpConfig *cfg);

#ifdef __cplusplus
}
#endif

#endif