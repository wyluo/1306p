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
#ifndef ECHO_CANCELLER_H
#define ECHO_CANCELLER_H

#include <stdint.h>
#include <stdbool.h>
#include "speech_common.h"
#include "custom_allocator.h"

/**
 * @file  echo_canceller.h
 * @brief Acoustic echo canceller for 16-bit PCM: delay alignment, 100 Hz
 *        high-pass filters, a multidelay adaptive filter (MDF), residual echo
 *        suppression with optional noise suppression, and comfort noise.
 *
 * Frames are processed one at a time and must be frame_size samples long.
 * The config enables each stage independently: with af_enabled only linear
 * cancellation runs, with nlp_enabled the residual echo suppressor follows the
 * adaptive filter, and cng_enabled adds comfort noise to the output.
 *
 * @par Example
 * @code{.c}
 * // Values of tx_aec2float in speech_cfg_default.c; that profile leaves
 * // af_enabled off, enable it for linear echo cancellation.
 * Ec2FloatConfig cfg = {
 *     .bypass              = 0,
 *     .hpf_enabled         = 0,
 *     .af_enabled          = 1,
 *     .adprop_enabled      = 0,
 *     .varistep_enabled    = 0,
 *     .nlp_enabled         = 1,
 *     .clip_enabled        = 0,
 *     .stsupp_enabled      = 0,
 *     .hfsupp_enabled      = 0,
 *     .constrain_enabled   = 0,
 *     .ns_enabled          = 1,
 *     .cng_enabled         = 0,
 *     .blocks              = 1,           // blocks * frame_size filter taps
 *     .delay               = 139,         // 70 with SPEECH_TX_AEC_CODEC_REF, samples
 *     .error_threshold     = 1.5e-5f,
 *     .gamma               = 0.9f,
 *     .echo_band_start     = 300,         // Hz
 *     .echo_band_end       = 1800,        // Hz
 *     .min_ovrd            = 2.f,
 *     .target_supp         = -40.f,       // dB
 *     .highfre_band_start  = 4000,        // Hz
 *     .highfre_supp        = 8.f,
 *     .noise_supp          = -15.f,       // dB
 *     .cng_type            = 1,           // 0 white noise, 1 pink noise
 *     .cng_level           = -60.f,       // dB
 *     .clip_threshold      = -20.f,       // dB
 *     .banks               = 64,
 *     .filter_len          = 32,          // time-domain MDF variants only
 *     .ref_thd             = 1000,        // linear reference power threshold
 *     .reset_ec_thd        = 1.03f,
 * };
 *
 * Ec2FloatState *st = ec2float_create(16000, 240, 0, &cfg);
 * int16_t mic[240], ref[240], out[240];  // capture, speaker reference, result
 * ec2float_process(st, mic, ref, 240, out);
 * ec2float_destroy(st);
 * @endcode
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Acoustic echo canceller configuration.
 *
 * Levels are in dB, bands in Hz and delay in samples unless noted otherwise.
 */
typedef struct
{
    int32_t bypass;             /**< Non-zero bypasses the whole chain: input is copied to output. */
    int32_t hpf_enabled;        /**< Enable the 100 Hz high-pass filters on mic and reference. */
    int32_t af_enabled;         /**< Enable the adaptive filter (linear echo cancellation). */
    int32_t adprop_enabled;     /**< Enable proportional adaptation-coefficient control in the MDF. */
    int32_t varistep_enabled;   /**< Enable variable step-size control in the MDF. */
    int32_t nlp_enabled;        /**< Enable residual echo suppression after the adaptive filter. */
    int32_t clip_enabled;       /**< Enable residual echo clipping in the suppressor. */
    int32_t stsupp_enabled;     /**< Enable single-talk suppression in the suppressor. */
    int32_t hfsupp_enabled;     /**< Enable high-frequency suppression in the suppressor. */
    int32_t constrain_enabled;  /**< Constrain the suppressor's residual echo estimate. */
    int32_t ns_enabled;         /**< Enable noise suppression inside the suppressor (LCMMSE estimator). */
    int32_t cng_enabled;        /**< Enable comfort noise generation on the output. */

    /* af config */
    int32_t blocks;             /**< Number of MDF blocks; the fixed-frequency MDF gives
                                 *  blocks * frame_size filter taps. */
    int32_t delay;              /**< Reference/mic alignment in samples: positive delays the
                                 *  reference, negative delays the microphone, 0 disables the
                                 *  delay line. */
    float   error_threshold;    /**< MDF adaptation error threshold. */

    /* nlp config */
    float   gamma;              /**< PSD smoothing factor of the residual echo suppressor. */
    int32_t echo_band_start;    /**< Start of the low echo band in Hz (300 Hz is used when the
                                 *  band is invalid). */
    int32_t echo_band_end;      /**< End of the low echo band in Hz (1800 Hz is used when the
                                 *  band is invalid). */
    float   min_ovrd;           /**< Minimum over-suppression factor of the residual suppressor. */
    float   target_supp;        /**< Target residual echo suppression in dB. */

    /* hfsupp config */
    int32_t highfre_band_start; /**< Start of the high-frequency suppression band in Hz
                                 *  (4000 Hz is used when out of range). */
    float   highfre_supp;       /**< High-frequency suppression amount (8.0 is used when
                                 *  negative). */

    /* ns config */
    float   noise_supp;         /**< Noise suppression strength in dB of the noise estimator. */

    /* cng config */
    int32_t cng_type;           /**< Comfort noise spectrum: 0 white noise, 1 pink noise. */
    float   cng_level;          /**< Comfort noise gain in dB. */

    /* clip */
    float   clip_threshold;     /**< Residual echo clip threshold in dB. */
    int32_t banks;              /**< Number of bark-domain bands used by the suppressor. */
    int16_t filter_len;         /**< Adaptive filter length in samples for the time-domain MDF
                                 *  variants; the default fixed-frequency variant sizes the
                                 *  filter from blocks instead. */

    /* ref power */
    float   ref_thd;            /**< Linear reference power threshold; below it the PSD smoothing
                                 *  factor gamma is reduced. */
    float   reset_ec_thd;       /**< Residual-to-echo power ratio that resets the EC filter. */
} Ec2FloatConfig;

struct Ec2FloatState_;

typedef struct Ec2FloatState_ Ec2FloatState;

/**
 * @brief      Create an echo canceller with the default allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Frame size in samples; ec2float_process() requires
 *                          frames of exactly this length.
 * @param[in]  cp           Conjugate-window flag forwarded to the residual echo
 *                          suppressor's window selection; in-tree callers pass 0.
 * @param[in]  cfg          Initial configuration; every stage is built from it.
 *
 * @return     State handle used by the other functions.
 */
Ec2FloatState *ec2float_create(int sample_rate, int frame_size, bool cp, const Ec2FloatConfig *cfg);

/**
 * @brief      Create an echo canceller with a custom allocator.
 *
 * The state, delay buffers, adaptive filter, suppressor and comfort noise
 * generator are all allocated through @p allocator.
 *
 * @param[in]  sample_rate  Sample rate in Hz.
 * @param[in]  frame_size   Frame size in samples; ec2float_process() requires
 *                          frames of exactly this length.
 * @param[in]  cp           Conjugate-window flag forwarded to the residual echo
 *                          suppressor's window selection; in-tree callers pass 0.
 * @param[in]  cfg          Initial configuration; every stage is built from it.
 * @param[in]  allocator    Allocator used for the state and all sub-objects.
 *
 * @return     State handle used by the other functions.
 */
Ec2FloatState *ec2float_create_with_custom_allocator(int sample_rate, int frame_size, bool cp, const Ec2FloatConfig *cfg, custom_allocator *allocator);

/**
 * @brief      Destroy an echo canceller and release all buffers.
 *
 * @param[in]  st  State handle.
 *
 * @return     0 on success.
 */
int32_t ec2float_destroy(Ec2FloatState *st);

/**
 * @brief      Apply a new configuration at runtime.
 *
 * The delay line, adaptive filter, residual echo suppressor and comfort noise
 * generator are rebuilt from @p cfg; the external VAD settings are cleared.
 *
 * @param[in]  st   State handle.
 * @param[in]  cfg  New configuration.
 * @param[in]  cp   Conjugate-window flag forwarded to the suppressor.
 *
 * @return     0 on success.
 */
int32_t ec2float_set_config(Ec2FloatState *st, const Ec2FloatConfig *cfg, bool cp);

/**
 * @brief      Process one frame with two reference channels.
 *
 * @note       Only compiled when the library is built with AEC_STERE_ON.
 *
 * @param[in]  st       State handle.
 * @param[in]  pcm_in   Microphone frame, frame_size samples.
 * @param[in]  pcm_ref1 First reference frame, frame_size samples.
 * @param[in]  pcm_ref2 Second reference frame, frame_size samples.
 * @param[in]  pcm_len  Frame length in samples.
 * @param[out] pcm_out  Output frame, frame_size samples.
 *
 * @return     0 on success.
 */
int32_t ec2float_stereo(Ec2FloatState *st, int16_t *pcm_in, int16_t *pcm_ref1, int16_t *pcm_ref2, int32_t pcm_len, int16_t *pcm_out);

/**
 * @brief      Process one frame: delay alignment, high-pass filtering, linear
 *             echo cancellation, residual echo suppression and comfort noise.
 *
 * @p pcm_len must equal the frame_size passed to the create function (it is
 * asserted). When bypass is set @p pcm_in is copied to @p pcm_out unchanged.
 *
 * @param[in]  st       State handle.
 * @param[in]  pcm_in   Microphone frame, pcm_len samples.
 * @param[in]  pcm_ref  Reference (speaker) frame, pcm_len samples.
 * @param[in]  pcm_len  Frame length in samples.
 * @param[out] pcm_out  Output frame, pcm_len samples.
 *
 * @return     0 on success.
 */
int32_t ec2float_process(Ec2FloatState *st, int16_t *pcm_in, int16_t *pcm_ref, int32_t pcm_len, int16_t *pcm_out);

/**
 * @brief      Supply the voice activity decision from the caller.
 *
 * The first call switches the suppressor from its internal decision to the
 * external one; every call updates the decision used for the next frame.
 *
 * @param[in]  st   State handle.
 * @param[in]  vad  true when the current frame contains near-end speech.
 *
 * @return     0 on success.
 */
int32_t ec2float_set_external_vad(Ec2FloatState *st, bool vad);

/**
 * @brief      Get the time-domain coefficients of the current filter block.
 *
 * @param[in]  st  State handle.
 *
 * @return     Pointer to frame_size floats owned by the state.
 */
float *ec2float_get_fir_filter_coeffs(Ec2FloatState *st);

/**
 * @brief      Get the frequency-domain coefficients of all filter blocks.
 *
 * @param[in]  st  State handle.
 *
 * @return     Pointer to blocks * nfft floats owned by the state.
 */
float *ec2float_get_fir_filter_freq_coeffs(Ec2FloatState *st);

/**
 * @brief      Get the length of the adaptive filter.
 *
 * @param[in]  st  State handle.
 *
 * @return     blocks * frame_size samples.
 */
int32_t ec2float_get_adaptive_filter_length(Ec2FloatState *st);

/**
 * @brief      Copy the adaptive filter impulse response.
 *
 * @param[in]  st  State handle.
 * @param[out] h   Destination buffer of ec2float_get_adaptive_filter_length()
 *                 samples; untouched when the adaptive filter is disabled.
 *
 * @return     0 on success.
 */
int32_t ec2float_get_adaptive_filter_data(Ec2FloatState *st, float *h);

/**
 * @brief      Estimate the processing load of the current configuration.
 *
 * @param[in]  st  State handle.
 *
 * @return     MIPS (million instructions per second), 0 when bypassed.
 */
float ec2float_get_required_mips(Ec2FloatState *st);

/**
 * @brief      Estimate the RAM requirement of a configuration.
 *
 * @param[in]  info  Stream information (frame size is used for the estimate).
 * @param[in]  cfg   Configuration to estimate.
 *
 * @return     Required memory in bytes.
 */
float ec2float_get_required_ram(const AudioStreamInfo *info, const Ec2FloatConfig *cfg);

/**
 * @brief      Get the signal-to-noise ratio reported by the noise estimator.
 *
 * @param[in]  st  State handle.
 *
 * @return     Average post-SNR of the LCMMSE noise estimator (linear
 *             noisy-to-noise power ratio).
 */
float ec2float_get_snr(Ec2FloatState *st);

/**
 * @brief      Get the noise power estimated by the noise estimator.
 *
 * @param[in]  st  State handle.
 *
 * @return     Noise power averaged over the LCMMSE bands.
 */
float ec2float_get_noise_power(Ec2FloatState *st);

#ifdef __cplusplus
}
#endif

#endif
