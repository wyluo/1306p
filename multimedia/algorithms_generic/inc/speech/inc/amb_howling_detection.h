#ifndef AMB_HOWLING_DETECTION_H
#define AMB_HOWLING_DETECTION_H
#include "plat_types.h"
#include "../../../../../utils/heap/custom_allocator.h"

#define HOWLING_MAX_FF_CHANNEL_NUM   (1)
#define HOWLING_MAX_FB_CHANNEL_NUM   (1)
#define HOWLING_MAX_TALK_CHANNEL_NUM (1)
#define HOWLING_MAX_REF_CHANNEL_NUM  (1)

typedef enum {
    AMB_HOWLING_STATUS_INVALID = 0,
    AMB_HOWLING_STATUS_NORMAL,
    AMB_HOWLING_STATUS_HOWLING,
    AMB_HOWLING_STATUS_HOWLING_STAGE1,
    AMB_HOWLING_STATUS_HOWLING_STAGE2,
    AMB_HOWLING_STATUS_HOWLING_STAGE3,
    AMB_HOWLING_STATUS_DUALPEAK,
} amb_howling_status_t;

typedef struct {
    bool        hybrid_anc;
    uint32_t    ind0;
    uint32_t    ind1;
    float       delta_ff_fb;
    uint32_t    detect_time;
    uint32_t    time_thd;
    float       power_thd;
    float       min_energy_thd;
    float       none_gain;
    float       stage1_gain;
    float       stage2_gain;
    float       stage3_gain;
} amb_howling_cfg_t;

typedef struct {
    int32_t     bypass;
    uint32_t    debug_en;
    amb_howling_cfg_t   ff_howling_cfg;
    amb_howling_cfg_t   fb_howling_cfg;
} AmbHowlingConfig;

typedef struct {
    uint8_t ff_ch_num;
    uint8_t fb_ch_num;
    uint8_t talk_ch_num;

    // Status changed flag
    uint32_t    ff_gain_changed[HOWLING_MAX_FF_CHANNEL_NUM];
    uint32_t    fb_gain_changed[HOWLING_MAX_FB_CHANNEL_NUM];
    // Gain or curve
    float       ff_gain[HOWLING_MAX_FF_CHANNEL_NUM];
    float       fb_gain[HOWLING_MAX_FB_CHANNEL_NUM];
    // Result from every algo
    uint32_t    ff_howling_status[HOWLING_MAX_FF_CHANNEL_NUM];
    uint32_t    fb_howling_status[HOWLING_MAX_FB_CHANNEL_NUM];
    uint32_t    hybrid_howling_status[HOWLING_MAX_FB_CHANNEL_NUM];
} AmbHowlingRes;

struct AmbHowlingState_;
typedef struct AmbHowlingState_ AmbHowlingState;

typedef enum {
    AMB_HOWLING_STATUS_NO_CHANGED = 0,
    AMB_HOWLING_STATUS_CHANGED
} amb_howling_algo_status_t;

AmbHowlingState *amb_howling_create(uint32_t sample_rate, int sample_bits, int ch_num, uint32_t frame_size, AmbHowlingConfig *cfg, custom_allocator *allocator);
int32_t amb_howling_destroy(AmbHowlingState *st);
AmbHowlingRes howling_detection_process(AmbHowlingState *st, float **ff_mic, uint8_t ff_ch_num, float **fb_mic, uint8_t fb_ch_num, float **talk_mic, uint8_t talk_ch_num, float **ref, uint8_t ref_ch_num, uint32_t frame_len);
char *amb_howling_detection_version (void);
bool amb_howling_algo_check_ll_request(AmbHowlingRes *res);
void amb_howling_detection_reset_ll_request(void);

amb_howling_status_t amb_howling_get_ff_single_detect_res(void);
amb_howling_status_t amb_howling_get_fb_single_detect_res(void);

#endif
