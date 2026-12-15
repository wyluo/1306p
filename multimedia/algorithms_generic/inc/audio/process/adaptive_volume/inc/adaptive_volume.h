#ifndef ADAPTIVE_VOLUME_H
#define ADAPTIVE_VOLUME_H

#include <stdint.h>
#include "custom_allocator.h"
#include "hal_aud.h"

#define SEGMENT_CNT 3

typedef enum {
    ADAPTIVE_VOLUME_ALGO_STATUS_NO_CHANGED = 0,
    ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_UP,
    ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_DOWN,
} adaptive_volume_algo_status_t;

typedef struct 
{
    int     volume_level;        // 保存用户调整音量后的音量格数
    float   noise_energy;       // 保存用户调整音量时的噪声值
    bool    volume_level_change;
    bool    user_volume_change;
} VolumeStatus;

typedef struct {
    uint8_t start_level;  // 分段起始音量格（闭区间，如1）
    uint8_t end_level;    // 分段结束音量格（闭区间，如5）
    float slope;          // 该区间的斜率（如0.2）
} SlopeSegmentConfig;

typedef struct {
    bool    debug;
    int32_t  win_time;
    float   noise_dead_zone;
    int32_t max_vol_inc;
    int32_t max_vol_dec;

    SlopeSegmentConfig vol_inc_slope_configs[SEGMENT_CNT];
    SlopeSegmentConfig vol_dec_slope_configs[SEGMENT_CNT];

    int32_t volume_adjust_period;

} AdaptiveVolumeConfig;

typedef struct AdaptiveVolumeState_ AdaptiveVolumeState;

#ifdef __cplusplus
extern "C" {
#endif

AdaptiveVolumeState *adaptive_volume_create(const AdaptiveVolumeConfig *config);

AdaptiveVolumeState *adaptive_volume_custom_allocator(const AdaptiveVolumeConfig *config, custom_allocator *allocator);

adaptive_volume_algo_status_t adaptive_volume_gain_estimate(AdaptiveVolumeState *st, float ff_noise_energy_db, int32_t curr_volume_level);

void adaptive_volume_destroy(AdaptiveVolumeState* st);

void adaptive_volume_set_volume_table(AdaptiveVolumeState *st, const CODEC_DAC_VOL_T *table_ptr, uint32_t table_num);

void adaptive_volume_set_config(AdaptiveVolumeState *st, const AdaptiveVolumeConfig *cfg);

void adaptive_volume_update_user_volume(AdaptiveVolumeState *st, VolumeStatus *g_volume_status);

#ifdef __cplusplus
}
#endif

#endif