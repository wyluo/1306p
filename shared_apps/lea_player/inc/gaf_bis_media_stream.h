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
/**
 ****************************************************************************************
 * @addtogroup APP_BAP
 * @{
 ****************************************************************************************
 */

#ifndef APP_BAP_STREAM_H_
#define APP_BAP_STREAM_H_

/*****************************header include********************************/
#include "gaf_media_stream.h"
#include "audioflinger.h"

/******************************macro defination*****************************/

/******************************type defination******************************/

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint8_t  grp_lid;
    uint16_t conhdl;
    uint32_t big_sync_delay;
    uint32_t big_trans_latency;
} gaf_bis_src_param_t;

/**
 * Stream information injected by the app layer.
 *
 * Replaces the former extern "C" ble_get_pacb_stream_info() cross-module
 * call. The app layer obtains this from the service layer and passes it
 * to gaf via gaf_bis_set_stream_info() before starting the audio stream.
 */
typedef struct
{
    uint32_t sample_rate;
    float    frame_ms;
    uint8_t  num_channels;
    uint16_t frame_size;
    uint16_t iso_handle;
    uint16_t iso_interval_us;
} gaf_bis_stream_info_t;

// Max length of control data appended after the encoded audio data
// Control data is directly concatenated after the audio data, without extra header:
#define GAF_BIS_SRC_CTRL_DATA_MAX_LEN  10

// BIS source send callback: append control data after the encoded audio data
// Params: encoded_payload/encoded_payload_len - encoded audio data
//         ctrl_data_buf/ctrl_data_buf_len     - buffer to fill control data (right after audio data)
// Return: actual control data length filled (0 ~ ctrl_data_buf_len), 0 means none for this frame
// Note: callback runs in DMA interrupt context, keep it short
typedef uint32_t (*gaf_bis_src_ctrl_data_append_cb_t)(const uint8_t *encoded_payload,
    uint32_t encoded_payload_len, uint8_t *ctrl_data_buf, uint32_t ctrl_data_buf_len);

void gaf_bis_src_register_ctrl_data_append_cb(gaf_bis_src_ctrl_data_append_cb_t cb);

/**
 * Inject stream info into the gaf BIS module.
 *
 * Must be called by the app layer after BIG_OPENED and before
 * gaf_bis_src_audio_stream_start_handler / gaf_bis_audio_stream_start_handler.
 * The data is copied internally.
 *
 * @param info  Pointer to stream info, or NULL to clear.
 */
void gaf_bis_set_stream_info(const gaf_bis_stream_info_t *info);

void gaf_bis_src_audio_stream_stop_handler(uint8_t grp_lid);
void gaf_bis_src_audio_stream_start_handler(gaf_bis_src_param_t *src_para);
void gaf_bis_src_audio_stream_init(void);

void gaf_bis_audio_stream_stop_handler(uint8_t grp_lid);
void gaf_bis_audio_stream_start_handler(uint8_t grp_lid);
void gaf_bis_audio_stream_init(void);
void gaf_bis_stream_dump_dma_trigger_status(void);
void gaf_bis_audio_stream_set_stream_volume(int8_t vol);
GAF_PLAYBACK_STREAM_STATE_E gaf_bis_audio_get_stream_state(void);
bool gaf_bis_audio_is_playback_stream_on(void);
uint32_t gaf_bis_audio_get_playback_sample_rate(void);

#ifdef __cplusplus
}
#endif

#endif // APP_BAP_STREAM_H_

/// @} APP_BAP
