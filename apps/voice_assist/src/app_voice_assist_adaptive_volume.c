/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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
#include "app_anc_assist.h"
#include "app_voice_assist_adaptive_volume.h"
#include "adaptive_volume.h"
#include "anc_assist.h"
#include "app_voice_assist_anc.h"
#include "hal_trace.h"
#include "tgt_hardware.h"
#include "ae_math.h"
#include "af_stream_sw_gain.h"
#include "app_anc_assist_tws_sync.h"
#include "bta_tws_audio_api.h"
#include "app_bt_stream.h"
#include "bta_avrcp.h"
#include "bts_bt_common_define.h"

#if defined(BT_SVC_FW_PRODUCT_EARBUDS)
#include "bta_tws_audio_api.h"
#else
#include "bta_normal_audio_api.h"
#endif

#ifdef AUDIO_ADAPTIVE_VOLUME

static VolumeStatus g_volume_status = {
    .volume_level = -99,
    .noise_energy = -99.f,
    .volume_level_change = false,
    .user_volume_change = false,
};

#define EXT_HEAP_ENABLE_MULTI_HEAP
#define HEAP_BUFF_SIZE (3 * 1024)
#include "ext_heap.h"
static uint8_t __attribute__((aligned(4))) ada_volume_heap_buff[HEAP_BUFF_SIZE];

static uint32_t _index;
static const uint8_t* const user_name = (const uint8_t*)"ada_volume";

static bool audio_adaptive_volume_is_running = 0;
extern const AdaptiveVolumeConfig audio_adaptive_volume_cfg;
static AdaptiveVolumeState *adaptive_volume_st = NULL;

static int32_t _voice_assist_adaptive_volume_callback(void *buf, uint32_t len, void *other);

static void avrcp_recv_set_absolute_volume(const bt_bdaddr_t *address, uint8_t volume)
{
    TRACE(1,"[%s] volume = %d", __func__, volume);
    uint8_t volume_c;
    volume_c = volume;
    uint8_t user_volume = a2dp_convert_bt_vol_to_local_vol(volume_c);
    app_voice_assist_adaptive_volume_update_user_volume(1, user_volume);
}

static bt_avrcp_callbacks_t avrcp_callbacks =
{
    .set_absolute_volume_cb = avrcp_recv_set_absolute_volume,
};

static int32_t voice_assist_ada_volume_process(voice_assist_process_frame_data_t *process_frame_data)
{
    static const uint8_t* const ptr_name = (const uint8_t*)"anc";
    AncAssistRes *anc_assist_res = ((voice_anc_msg_t *)voice_assist_get_user_ptr(ptr_name))->res;
    ASSERT(anc_assist_res != NULL, "[%s] anc_assist_res is NULL", __func__);

    float res[2];
    res[0] = anc_assist_res->ada_volume_noise_energy;

    // TRACE(0, "[%s] ff_mic_noise_engery_db(x10): %d", __func__, (int)res[0] * 10);
    // TRACE(0, "[%s] ref_mic_noise_engery_db(x10): %d", __func__, (int)res[1] * 10);
    // if (anc_assist_res->ada_volume_noise_status) {
        _voice_assist_adaptive_volume_callback(res, 3, NULL);
    // }

    return 0;
}

static int32_t voice_assist_ada_volume_get_fs(void)
{
    return 16000;
}

static int32_t voice_assist_ada_volume_get_mic_map()
{
    uint32_t mic_map = 0;

    mic_map |= ANC_FF_MIC_CH_L;

    AncAssistConfig *cfg = app_voice_assist_anc_get_cfg();
    cfg->ai_vad_en = true;
    cfg->adaptive_volume_en = true;

    return mic_map;
}

static const voice_assist_algo_callback_t ada_volume_assist_algo_dsp = {
    .cap_process    = voice_assist_ada_volume_process,
    .get_fs         = voice_assist_ada_volume_get_fs,
};

static const voice_assist_stream_callback_t voice_assist_ada_volume_stream = {
    .get_mic_ch_map       = voice_assist_ada_volume_get_mic_map,
};

static voice_assist_user_register_cfg voice_assist_ada_volume_stream_cfg = {
    .voice_assist_callback = &voice_assist_ada_volume_stream,
    .assist_algo_dsp = &ada_volume_assist_algo_dsp,
};

int32_t app_voice_assist_adaptive_volume_init(void)
{
    _index = app_voice_assist_stream_register(user_name, &voice_assist_ada_volume_stream_cfg, NULL);
    app_voice_assist_dsp_register(&_index, user_name , &voice_assist_ada_volume_stream_cfg);

    bta_avrcp_register_callbacks(BT_AVRCP_CB_USER_MODULE_1, &avrcp_callbacks);

    return 0;
}

int32_t app_voice_assist_adaptive_volume_open(void)
{
    VOICE_ASSIST_TRACE(0, "[%s] adaptive volume start stream", __func__);
    app_anc_assist_open(_index);
    app_voice_assist_open_anc();

    ext_heap_init(ada_volume_heap_buff);
    adaptive_volume_st = adaptive_volume_custom_allocator(&audio_adaptive_volume_cfg, &ext_allocator);
    adaptive_volume_set_volume_table(adaptive_volume_st, codec_dac_vol, TGT_VOLUME_LEVEL_QTY);
    adaptive_volume_update_user_volume(adaptive_volume_st, &g_volume_status);

    audio_adaptive_volume_is_running = 1;

    return 0;
}

int32_t app_voice_assist_adaptive_volume_close(void)
{
    if(audio_adaptive_volume_is_running == 1){
        VOICE_ASSIST_TRACE(0, "[%s] adaptive volume close stream", __func__);
        audio_adaptive_volume_is_running = 0;
        app_anc_assist_close(_index);
        app_voice_assist_close_anc();
    }

    adaptive_volume_destroy(adaptive_volume_st);

    return 0;
}

void app_voice_assist_adaptive_volume_update_user_volume(bool user_volume_update_flag, uint8_t user_volume)
{
    if (adaptive_volume_st == NULL) {
        TRACE(0, "[%s] adaptive volume is not created", __func__);
        return;
    }

    g_volume_status.user_volume_change = user_volume_update_flag;
    g_volume_status.volume_level = user_volume;
    adaptive_volume_update_user_volume(adaptive_volume_st, &g_volume_status);
}


static int32_t _voice_assist_adaptive_volume_callback(void *buf, uint32_t len, void *other)
{
    if(audio_adaptive_volume_is_running != 1){
        return 0;
    }

    // ff mic noise engery
    float *res = (float *)buf;
    float ff_mic_noise_engery_db = res[0];
    // TRACE(0, "[%s] ff_mic_noise_engery_db(x10): %d", __func__, (int)(ff_mic_noise_engery_db * 10));


    // ref
    POSSIBLY_UNUSED float ref_engery_db = res[1];
    POSSIBLY_UNUSED float *ref = (float *)other;
    POSSIBLY_UNUSED uint32_t ref_frame_len = len;

    ASSERT(adaptive_volume_st != NULL, "[%s] adaptive_volume is not created", __func__);

    int volume_level = app_bt_stream_local_volume_get();
    adaptive_volume_algo_status_t adaptive_volume_status = adaptive_volume_gain_estimate(adaptive_volume_st, ff_mic_noise_engery_db, volume_level);

    if (adaptive_volume_status == ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_UP) {
        TRACE(1, "ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_UP");
#if defined(BT_SVC_FW_PRODUCT_EARBUDS)
        bta_tws_set_local_volume_up();
#else
        bta_set_local_volume_up();
#endif
    } else if (adaptive_volume_status == ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_DOWN) {
        TRACE(1, "ADAPTIVE_VOLUME_ALGO_STATUS_CHANGE_DOWN");
#if defined(BT_SVC_FW_PRODUCT_EARBUDS)
        bta_tws_set_local_volume_down();
#else
        bta_set_local_volume_down();
#endif
    }

    return 0;
}

#endif
