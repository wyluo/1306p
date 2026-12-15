#ifndef LIMITER_H
#define LIMITER_H

#include <stdint.h>
#include "custom_allocator.h"

/**
 * @file  limiter.h
 * @brief Look-ahead peak limiter.
 *
 * Wraps FloatLimiter with a sample-format-aware interface: 16-bit, 24-bit
 * (stored in int32_t) and 32-bit float PCM are supported, and the makeup gain
 * is applied after limiting. All buffers are interleaved multi-channel.
 *
 * @par Example
 * @code{.c}
 * LimiterConfig cfg = {
 *     .knee            = 0,    // reserved, keep 0
 *     .look_ahead_time = 0,    // reserved, delay comes from max_attack_time
 *     .threshold       = -10,  // dBFS
 *     .makeup_gain     = 5.0f, // dB
 *     .ratio           = 0,    // reserved, keep 0
 *     .attack_time     = 1,    // ms, must not exceed max_attack_time
 *     .release_time    = 50,   // ms
 * };
 *
 * LimiterState *st = limiter_create_with_custom_allocator(16000, 16, 2, 15, &cfg, audio_allocator());
 * int16_t frame[2 * 240];            // interleaved stereo
 * limiter_process(st, (uint8_t *)frame, 2 * 240);
 * limiter_destroy(st);
 * @endcode
 */

/**
 * @brief Limiter configuration. Times are in milliseconds, levels in dB.
 */
typedef struct
{
    int32_t knee;               /**< Reserved; currently unused. */
    int32_t look_ahead_time;    /**< Reserved; currently unused. The look-ahead delay is
                                 *  derived from the max_attack_time passed to limiter_create(). */
    int32_t threshold;          /**< Limiting threshold in dBFS. */
    float makeup_gain;          /**< Makeup gain in dB, applied after limiting. */
    int32_t ratio;              /**< Reserved; currently unused. */
    int32_t attack_time;        /**< Attack time in ms; must not exceed max_attack_time and
                                 *  should stay within FL_ATTACK_DEFAULT_MS. */
    int32_t release_time;       /**< Release time in ms; should stay within FL_RELEASE_DEFAULT_MS. */
} LimiterConfig;

struct LimiterState_;

typedef struct LimiterState_ LimiterState;

/**
 * @brief      Create a limiter with the default audio allocator.
 *
 * @param[in]  sample_rate     Sample rate in Hz.
 * @param[in]  sample_bit      Sample format: 16 (int16_t), 24 (int32_t) or 32 (float).
 * @param[in]  channel_number  Number of interleaved channels.
 * @param[in]  max_attack_time Maximum attack/look-ahead time in ms; sizes the delay
 *                             buffer and bounds config->attack_time.
 * @param[in]  config          Initial configuration.
 *
 * @return     State handle, or NULL if the underlying limiter rejects the parameters.
 */
LimiterState *limiter_create(int32_t sample_rate, int32_t sample_bit, int32_t channel_number, int32_t max_attack_time, const LimiterConfig *config);

/**
 * @brief      Create a limiter with a custom allocator.
 *
 * @param[in]  sample_rate     Sample rate in Hz.
 * @param[in]  sample_bit      Sample format: 16 (int16_t), 24 (int32_t) or 32 (float).
 * @param[in]  channel_number  Number of interleaved channels.
 * @param[in]  max_attack_time Maximum attack/look-ahead time in ms; sizes the delay
 *                             buffer and bounds config->attack_time.
 * @param[in]  config          Initial configuration.
 * @param[in]  allocator        Allocator used for the state and the delay buffer.
 *
 * @return     State handle, or NULL if the underlying limiter rejects the parameters.
 */
LimiterState *limiter_create_with_custom_allocator(int32_t sample_rate, int32_t sample_bit, int32_t channel_number, int32_t max_attack_time, const LimiterConfig *config, custom_allocator *allocator);

/**
 * @brief      Destroy a limiter and free its state and delay buffer.
 *
 * @param[in]  st  State handle.
 *
 * @return     0 on success.
 */
int32_t limiter_destroy(LimiterState *st);

/**
 * @brief      Apply a new configuration at runtime.
 *
 * threshold is converted from dB to linear, attack/release are forwarded to
 * FloatLimiter and makeup_gain is stored for the next limiter_process() call.
 *
 * @param[in]  st      State handle.
 * @param[in]  config  New configuration.
 *
 * @return     0 on success, -1 if attack_time or release_time is rejected.
 */
int32_t limiter_set_config(LimiterState *st, const LimiterConfig *config);

/**
 * @brief      Limit one interleaved frame in place and apply makeup gain.
 *
 * @param[in]  st   State handle.
 * @param[in,out] buf  Interleaved sample buffer whose type must match sample_bit
 *                  (int16_t, int32_t or float), modified in place.
 * @param[in]  len  Total number of samples in buf across all channels
 *                  (frame_size times channel_number), not bytes.
 *
 * @return     len.
 */
int32_t limiter_process(LimiterState *st, uint8_t *buf, int32_t len);

/**
 * @brief      Get the internal delay-buffer size for a limiter configuration.
 *
 * @param[in]  sample_rate     Sample rate in Hz.
 * @param[in]  ch_num          Number of interleaved channels.
 * @param[in]  max_attack_time Maximum attack/look-ahead time in ms.
 *
 * @return     Estimated bytes needed for the limiter's internal buffer, plus
 *             some slack; excludes the LimiterState structure itself.
 */
int32_t limiter_get_buffer_size(int sample_rate, int ch_num, int max_attack_time);

#endif