/****************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#ifndef __BTS_A2DP_API_H__
#define __BTS_A2DP_API_H__
#include "bt_a2dp_types.h"
#include "bts_bt_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 ****************************************************************************************
 *       _    ____  ____  ____       ____ ___ _   _ _  __
 *      / \  |___ \|  _ \|  _ \     / ___|_ _| \ | | |/ /
 *     / _ \   __) | | | | |_) |    \___ \| ||  \| | ' /
 *    / ___ \ / __/| |_| |  __/      ___) | || |\  | . \
 *   /_/   \_\_____|____/|_|        |____/___|_| \_|_|\_\
 *
****************************************************************************************
 */

/**
 ****************************************************************************************
 * @brief       Register the a2dp sink callbacks.
 * @param[in]   user: Indicate who registered.
 * @param[in]   callbacks: Pointer to callbacks for handling a2dp sink events.
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_sink_register_callbacks(bt_a2dp_sink_callback_user_t user, bt_a2dp_sink_callbacks_t *callbacks);

/**
 ****************************************************************************************
 * @brief       Register the a2dp aink callbacks.
 * @param[in]   user: Indicate who registered.
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_sink_deregister_callbacks(bt_a2dp_sink_callback_user_t user);

/**
 ****************************************************************************************
 * @brief       Initiate a connection to a2dp source.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_connect(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Initiate a disconnection to a2dp source.
 * @param[in]   address: Pointer to the Bluetooth address of peer device
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_disconnect(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Determine whether the a2dp sink is connected.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      Whether it is the connected.
 ****************************************************************************************
 */
bool bts_a2dp_sink_is_connected(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Determine whether the current connection is initiated actively.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      Whether it is the initiator.
 ****************************************************************************************
 */
bool bts_a2dp_sink_is_initiator(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Determine whether the current is in streaming state.
 * @param[in]   address: Pointer to the Bluetooth address of peer device
 * @return      Whether it is the streaming.
 ****************************************************************************************
 */
bool bts_a2dp_sink_is_streaming(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Send delay report by a2dp sink.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @param[in]   delay_ms: Time of delay.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_delay_report(const bt_bdaddr_t *address, uint16_t delay_ms);

/**
 ****************************************************************************************
 * @brief       Enable/Disable local a2dp codec.
 * @param[in]   codec: Codec type enum
 * @param[in]   enable: whether to enable the current codec
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_control_local_codec(bt_a2dp_codec_type_t codec, bool enable);

/**
 ****************************************************************************************
 * @brief       The a2dp sink initiates the process of switching codecs.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @param[in]   codec: codec type enum
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_switch_codec(const bt_bdaddr_t *address, bt_a2dp_codec_type_t codec);

/**
 ****************************************************************************************
 * @brief       Check whether peer device supports this codec.
 *               - Needs to wait until discover ACP process completed.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @param[in]   codec: codec type enum.
 * @return      status of the operation
 ****************************************************************************************
 */
bool bts_a2dp_sink_remote_codec_support(const bt_bdaddr_t *address, bt_a2dp_codec_type_t codec);

/**
 ****************************************************************************************
 * @brief       Get A2DP codec info of specified address.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @param[out]  codec_info: bt_a2dp_codec_info_t.
 *               typedef struct {
 *                   bt_a2dp_codec_type_t codec;
 *                   bt_a2dp_sample_rate_t sample_rate;
 *                   bt_a2dp_frame_duration_t frame_duration;
 *                   bt_a2dp_bits_per_sample_t bits_per_sample;
 *                   bt_a2dp_channel_mode_t channel_mode;
 *                   uint8_t elem_len;
 *                   uint8_t *elements;//Elements contex shall be copied to avoid dangling pointers or memory leaks.
 *              } bt_a2dp_codec_info_t;
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bts_a2dp_get_config_codec_info(const bt_bdaddr_t *addr, bt_a2dp_codec_info_t *codec_info);

/**
 ****************************************************************************************
 * @brief       Get current a2dp audio config.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      audio config
 ****************************************************************************************
 */
bts_status_t bts_a2dp_sink_get_audio_config(const bt_bdaddr_t *address, bt_a2dp_audio_config_t *config);

bt_a2dp_codec_type_t bts_a2dp_get_codec_type(uint8_t *stream_reconfig);

/**
 ****************************************************************************************
 * @brief       Report current a2dp volume through avrcp volume changed notify.
 * @note        This function only report streaming device volume.
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_sink_report_speaker_gain(void);

/**
 ****************************************************************************************
 * @brief       Get current a2dp audio config.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @param[in]   local_volume: Pointer to the Bluetooth address of peer device.
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_sink_set_local_volume(const bt_bdaddr_t *address, uint8_t local_volume);

void bts_a2dp_sink_set_bt_volume(const bt_bdaddr_t *address, uint8_t bt_volume);

uint8_t bts_a2dp_sink_get_local_volume(const bt_bdaddr_t *address);

uint8_t bts_a2dp_sink_get_bt_volume(const bt_bdaddr_t *address);

uint8_t bts_a2dp_sink_convert_bt_volume_to_local_volume(uint8_t bt_volume);

uint8_t bts_a2dp_sink_convert_local_volume_to_bt_volume(uint8_t local_volume);

bool bts_a2dp_sink_remote_is_support_delay_report(const bt_bdaddr_t *address);

bts_status_t bts_a2dp_sink_accept_unknown_cmd(const bt_bdaddr_t *bd_addr, const bt_a2dp_unknown_cmd_t *cmd, bool accept);
/**
 ****************************************************************************************
 *       _    ____  ____  ____       ____   ___  _   _ ____   ____ _____
 *      / \  |___ \|  _ \|  _ \     / ___| / _ \| | | |  _ \ / ___| ____|
 *     / _ \   __) | | | | |_) |    \___ \| | | | | | | |_) | |   |  _|
 *    / ___ \ / __/| |_| |  __/      ___) | |_| | |_| |  _ <| |___| |___
 *   /_/   \_\_____|____/|_|        |____/ \___/ \___/|_| \_\\____|_____|
 *
 ****************************************************************************************
 */

/**
 ****************************************************************************************
 * @brief       Register the a2dp source callbacks.
 * @param[in]   user: Indicate who registered.
 * @param[in]   callbacks: Pointer to callbacks for handling a2dp source events
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_src_register_callbacks(bt_a2dp_src_callback_user_t user, bt_a2dp_src_callbacks_t *callbacks);

/**
 ****************************************************************************************
 * @brief       Register the a2dp source callbacks.
 * @param[in]   user: Indicate who registered.
 * @return      none
 ****************************************************************************************
 */
void bts_a2dp_src_deregister_callbacks(bt_a2dp_src_callback_user_t user);

/**
 ****************************************************************************************
 * @brief       Initiate a connection to a2dp sink.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_src_connect(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Initiate a disconnection to a2dp sink.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_src_disconnect(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Start a2dp source stream.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_src_stream_start(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Suspend a2dp source stream.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_src_stream_suspend(const bt_bdaddr_t *address);

/**
 ****************************************************************************************
 * @brief       Toggle a2dp source stream.
 * @param[in]   address: Pointer to the Bluetooth address of peer device.
 * @return      status of the operation
 ****************************************************************************************
 */
bts_status_t bts_a2dp_src_stream_toggle(const bt_bdaddr_t *address);

#ifdef __cplusplus
}
#endif

#endif /* __BTS_A2DP_API_H__ */
