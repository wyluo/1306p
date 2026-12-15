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
#include "hal_trace.h"
#include "anc_assist.h"
#include "app_anc_assist.h"
#include "app_voice_assist_howling.h"
#include "cmsis.h"
#include "app_voice_assist_anc.h"
#ifdef DMA_POLLING
#include "dma_polling_howling.h"
#endif

static uint32_t howling_user_index;
static const uint8_t *const user_name = (const uint8_t *)"howling";

static int32_t voice_assist_howling_close(void)
{
    TRACE(0, "[%s]", __func__);
#ifdef DMA_POLLING
    app_dma_polling_howling_close();
#endif

    return 0;
}

static int32_t voice_assist_howling_open(void)
{
    TRACE(0, "[%s]", __func__);
#ifdef DMA_POLLING
    app_dma_polling_howling_open();
#endif

    return 0;
}

static int32_t voice_assist_howling_process(voice_assist_process_frame_data_t *process_frame_data)
{
    static const uint8_t *const ptr_name = (const uint8_t *)"anc";
    voice_anc_msg_t *anc_msg = (voice_anc_msg_t *)voice_assist_get_user_ptr(ptr_name);

    /* sanity check only: the howling processing itself runs on the DSP
     * side via dma_polling, nothing to consume from the anc result here */
    ASSERT(anc_msg != NULL && anc_msg->res != NULL, "[%s] anc msg is NULL", __func__);

    return 0;
}

static int32_t voice_assist_howling_get_fs(void)
{
    return 16000;
}

static const voice_assist_algo_callback_t howling_assist_algo_dsp = {
    .cap_process    = voice_assist_howling_process,
    .open           = voice_assist_howling_open,
    .close          = voice_assist_howling_close,
    .get_fs         = voice_assist_howling_get_fs,
};

static int32_t voice_assist_howling_get_mic_map(void)
{
    uint32_t mic_map = 0;

    /* ff howling needs the ff mic, fb howling needs the fb mic */
    mic_map |= ANC_FF_MIC_CH_L | ANC_FB_MIC_CH_L|ANC_TALK_MIC_CH_L|ANC_REF_MIC_CH_L;
#if defined(FREEMAN_ENABLED_STERO)
    mic_map |= ANC_FF_MIC_CH_R | ANC_FB_MIC_CH_R;
#endif

    AncAssistConfig *cfg = app_voice_assist_anc_get_cfg();
    cfg->ff_howling_en = true;
    cfg->fb_howling_en = true;

    return mic_map;
}

static const voice_assist_stream_callback_t voice_assist_howling_stream = {
    .get_mic_ch_map       = voice_assist_howling_get_mic_map,
};

static voice_assist_user_register_cfg voice_assist_howling_stream_cfg = {
    .voice_assist_callback = &voice_assist_howling_stream,
    .assist_algo_dsp = &howling_assist_algo_dsp,
};

int32_t app_voice_assist_howling_init(void)
{
    howling_user_index = app_voice_assist_stream_register(user_name, &voice_assist_howling_stream_cfg, NULL);
    app_voice_assist_dsp_register(&howling_user_index, user_name, &voice_assist_howling_stream_cfg);

    return 0;
}

int32_t app_voice_assist_howling_open(void)
{
    TRACE(0, "[%s], index:%d", __func__, howling_user_index);

    app_anc_assist_open(howling_user_index);

    return 0;
}

int32_t app_voice_assist_howling_close(void)
{
    TRACE(0, "[%s], index:%d", __func__, howling_user_index);

    app_anc_assist_close(howling_user_index);

    return 0;
}
