#ifndef DRC_H
#define DRC_H

#include <stdint.h>
#include "custom_allocator.h"

/**
 * @file  drc.h
 * @brief Multi-band dynamic range compressor (DRC).
 *
 * Splits the signal into 1 to 3 bands with IIR crossover filters (filter_type),
 * applies per-band compression with a look-ahead delay and sums the bands.
 * Supports 16-bit and 24-bit PCM in interleaved multi-channel buffers.
 * drc_set_config() may be called at runtime; drc_process() cross-fades the
 * first OVERLAP_LEN samples with the previous configuration to avoid clicks.
 *
 * @par Example
 * @code{.c}
 * // Values as in src/audio/demo/drc_demo.c.
 * DrcConfig cfg = {
 *     .knee            = 3,              // dB soft knee
 *     .filter_type     = {1000, 3000},   // Hz, crossovers for 3 bands
 *     .band_num        = 3,
 *     .look_ahead_time = 10,             // ms
 *     .band_settings   = {
 *         {-30, 0.0f, 2, 3, 300, 1.0f},  // threshold, makeup, ratio, attack, release, scale_fact
 *         {-40, 2.0f, 4, 3, 300, 1.0f},
 *         {-50, 0.0f, 8, 3, 300, 1.0f},
 *     },
 * };
 *
 * DrcState *st = drc_create_with_custom_allocator(16000, 16, 2, 15, &cfg, audio_allocator());
 * int16_t frame[2 * 240];            // interleaved stereo, filled with samples
 * drc_process(st, (uint8_t *)frame, 2 * 240);
 * drc_destroy(st);
 * @endcode
 */

/** @brief Maximum number of crossover filters; equals maximum band count minus one. */
#define MAX_DRC_FILTER_CNT_SUPPORT 2

/** @brief Maximum number of DRC bands. */
#define DRC_BAND_NUM (3)

/**
 * @brief Per-band compressor settings.
 */
struct DrcBandConfig
{
    int     threshold;      /**< Compression threshold in dB (relative to full scale). */
    float   makeup_gain;    /**< Makeup gain in dB. */
    int     ratio;          /**< Compression ratio; set 1 to bypass this band and reduce mips. */
    int     attack_time;    /**< Attack time in ms. */
    int     release_time;   /**< Release time in ms. */
    float   scale_fact;     /**< Invalid; currently unused. */
};

/**
 * @brief DRC configuration.
 */
typedef struct
{
    int knee;               /**< Soft-knee width in dB. */
    int filter_type[MAX_DRC_FILTER_CNT_SUPPORT]; /**< Crossover frequencies in Hz:
                                                         *  filter_type[0] is the first split, used when
                                                         *  band_num >= 2; filter_type[1] is the second
                                                         *  split, used only when band_num == 3. */
    int band_num;           /**< Number of bands: 1 to DRC_BAND_NUM (3). */
    int look_ahead_time;    /**< Look-ahead time in ms; must not exceed the
                             *  max_look_ahead_time passed to drc_create(). */
    struct DrcBandConfig band_settings[DRC_BAND_NUM]; /**< Per-band settings, only the first
                                                       *  band_num entries are used. */
} DrcConfig;

struct DrcState_;

typedef struct DrcState_ DrcState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief      Create a DRC instance with the default audio allocator.
 *
 * @param[in]  sample_rate          Sample rate in Hz.
 * @param[in]  sample_bit           Sample format: 16 (int16_t) or 24 (int32_t).
 * @param[in]  ch_num               Number of interleaved channels (max 2).
 * @param[in]  max_look_ahead_time  Maximum look-ahead time in ms; sizes the delay
 *                                  buffers and bounds config->look_ahead_time.
 * @param[in]  config               Initial configuration.
 *
 * @return     State handle.
 */
DrcState *drc_create(int sample_rate, int sample_bit, int ch_num, int max_look_ahead_time, const DrcConfig *config);

/**
 * @brief      Create a DRC instance with a custom allocator.
 *
 * @param[in]  sample_rate          Sample rate in Hz.
 * @param[in]  sample_bit           Sample format: 16 (int16_t) or 24 (int32_t).
 * @param[in]  ch_num               Number of interleaved channels (max 2).
 * @param[in]  max_look_ahead_time  Maximum look-ahead time in ms; sizes the delay
 *                                  buffers and bounds config->look_ahead_time.
 * @param[in]  config               Initial configuration.
 * @param[in]  allocator            Allocator used for the state and all internal buffers.
 *
 * @return     State handle.
 */
DrcState *drc_create_with_custom_allocator(int sample_rate, int sample_bit, int ch_num, int max_look_ahead_time, const DrcConfig *config, custom_allocator *allocator);

/**
 * @brief      Destroy a DRC instance and free all its buffers.
 *
 * @param[in]  st  State handle.
 *
 * @return     0 on success.
 */
int32_t drc_destroy(DrcState *st);

/**
 * @brief      Queue a new configuration at runtime.
 *
 * The new parameters take effect on the next drc_process() call, which
 * cross-fades the first samples from the old to the new settings.
 *
 * @param[in]  st      State handle.
 * @param[in]  config  New configuration.
 *
 * @return     0 on success.
 */
int32_t drc_set_config(DrcState *st, const DrcConfig *config);

/**
 * @brief      Process one interleaved frame in place.
 *
 * @param[in]  st   State handle.
 * @param[in,out] buf  Interleaved sample buffer whose type must match sample_bit
 *                  (int16_t or int32_t), modified in place.
 * @param[in]  len  Total number of samples in buf across all channels
 *                  (frame_size times ch_num), not bytes.
 *
 * @return     len.
 */
int32_t drc_process(DrcState *st, uint8_t *buf, uint32_t len);

/**
 * @brief      Estimate the internal buffer size for a DRC configuration.
 *
 * @param[in]  sample_rate          Sample rate in Hz.
 * @param[in]  ch_num               Number of interleaved channels.
 * @param[in]  band_num             Number of bands: 1 to DRC_BAND_NUM (3).
 * @param[in]  max_look_ahead_time  Maximum look-ahead time in ms.
 *
 * @return     Required internal buffer size in bytes; excludes the DrcState
 *             structure and allocator overhead.
 */
int32_t drc_get_buffer_size(int sample_rate, int ch_num, int band_num, int max_look_ahead_time);

#ifdef __cplusplus
}
#endif

#endif