#ifndef MULTICHANNEL_SPA_RENDER_H
#define MULTICHANNEL_SPA_RENDER_H

#include <stdint.h>
#include "custom_allocator.h"
#include <stdbool.h>
#include "iirfilt.h"

#define MAX_SPA_EQ_NUM (5)

typedef struct {
    enum IIR_BIQUARD_TYPE type;
    float gain;
    float freq;
    float Q;
} spa_eq_cfg_t;

typedef struct{
    bool switch_on;
    int debug_en;
    float height;
    float width;
    float surround;
    float output_gain;
    float delay;
    int eq_num;
    spa_eq_cfg_t spa_eq_cfg[MAX_SPA_EQ_NUM];
} MultichannelSpaRenderConfig;

struct MultichannelSpaRenderState_;

typedef struct MultichannelSpaRenderState_ MultichannelSpaRenderState;

#ifdef __cplusplus
extern "C" {
#endif

MultichannelSpaRenderState *multichannel_spa_render_create(int sample_rate, int frame_size, int sample_bit, int sw_ch_num, int hw_ch_num, int nv_role, const MultichannelSpaRenderConfig *config);

MultichannelSpaRenderState *multichannel_spa_render_create_with_custom_allocator(int sample_rate, int frame_size, int sample_bit, int sw_ch_num, int hw_ch_num, int nv_role, const MultichannelSpaRenderConfig *cfg, custom_allocator *allocator);

void render_set_config(MultichannelSpaRenderState *st,const MultichannelSpaRenderConfig  *cfg);

void multichannel_spa_render_destroy(MultichannelSpaRenderState *st);

void multichannel_spa_render_process(MultichannelSpaRenderState *st, uint8_t *buf, int len);

void multichannel_spa_render_switch(MultichannelSpaRenderState *st, bool val);

int multichannel_spa_get_ram_size(int sw_ch_num, int hw_ch_num);

#ifdef __cplusplus
}
#endif

#endif