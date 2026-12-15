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

#pragma once

#include "bt_types.h"
#include "bt_a2dp_types.h"
#include "bt_avrcp_types.h"
#include "bt_dip_types.h"
#include "bt_hfp_types.h"
#include "bt_hid_types.h"
#include "bt_spp_types.h"
#include "bt_iap2_types.h"

#include "bta_types.h"

#include "bta_a2dp_sink.h"
#include "bta_a2dp_src.h"
#include "bta_avrcp.h"
#include "bta_dip.h"
#include "bta_hfp_ag.h"
#include "bta_hfp_hf.h"
#include "bta_spp.h"


#ifdef __cplusplus
extern "C" {
#endif

/**
 ****************************************************************************************
 * @brief       Callback function type for SCO/eSCO connection requests.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      true to allow the request and proceed with further processing
 *              (typically by the audio manager);
 *              false to immediately reject the SCO/eSCO connection.
 ****************************************************************************************
 */
typedef bool (*bta_sco_connection_reqeust_callback_t)(const bt_bdaddr_t *addr);

typedef void (*BSIR_event_callback_t)(uint8_t is_in_band_ring);
typedef void (*bta_l2cap_process_echo_req_cb)(const bt_bdaddr_t *addr, uint8_t sigid, const uint8_t *data, uint8_t data_len);
typedef void (*bta_l2cap_process_echo_rsp_cb)(const bt_bdaddr_t *addr, uint8_t sigid, const uint8_t *data, uint8_t data_len);
typedef void (*bta_l2cap_fill_in_echo_req_cb)(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Config checker logging in main loop.
 * @param[in]   interval: Logging interval in milliseconds. Set to 0 to disable.
 ****************************************************************************************
 */
void bta_bt_config_checker_logging(uint32_t interval);

void bta_bt_register_callbacks(bt_callback_user_t user, bt_callbacks_t *callbacks);

/**
 ****************************************************************************************
 * @brief       Convert the device id to address.
 * @param[in]   device_id: Bluetooth device local id.
 * @param[out]  addr: Pointer to the Bluetooth address of peer device.
 * @return      Whether successful or not.
 ****************************************************************************************
 */
bool bta_get_addr_by_device_id(uint8_t device_id, bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Convert the address to device id.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      Bluetooth device local id.
 ****************************************************************************************
 */
uint8_t bta_get_device_id_by_addr(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Convert the address to connection handle.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      Bluetooth device connection handle.
 ****************************************************************************************
 */
uint16_t bta_get_conhdl_by_addr(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Check if a real ACL connection exists with the peer device.
 *
 * @note        This function checks the actual BT ACL link status only.
 *              It does NOT consider the TWS snoop link as a valid ACL connection.
 *
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      true if a real ACL connection exists, false otherwise.
 ****************************************************************************************
 */
bool bta_bt_acl_is_connected(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Check if the real ACL link with the peer device is encrypted.
 *
 * @note        This function checks the encryption status of the actual BT ACL link only.
 *              It does NOT consider the TWS snoop link as a valid ACL connection.
 *
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      true if the real ACL link is encrypted, false otherwise.
 ****************************************************************************************
 */
bool bta_bt_acl_is_encrypted(const bt_bdaddr_t *addr);

int bta_bt_acl_connect(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Disconnect Bluetooth ACL.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      0: Success. Otherwise, failed.
 ****************************************************************************************
 */
int bta_bt_acl_disconnect(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Cancel connecting Bluetooth ACL.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      0: Success. Otherwise, failed.
 ****************************************************************************************
 */
int bta_bt_acl_cancel_connect(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Write Extended Inquiry Response.
 * @param[in]   eir: eir data
 * @return      0: Success. Otherwise, failed.
 ****************************************************************************************
 */
int bta_bt_write_eir(const bt_extended_inquiry_response_t *eir);

/**
 ****************************************************************************************
 * @brief       Read remote name (will send hci command).
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      0: Success. Otherwise, failed.
 *
 * Will be reported to bt callback if received.
 ****************************************************************************************
 */
int bta_bt_read_remote_name(const bt_bdaddr_t *addr);

/**
 * @brief       Set ACL link supervision timeout.
 *
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @param[in]   timeout_slot: slot number of timeout (each slot 0.625ms)
 * @return int  0: Success. Otherwise, failed.
 */
int bta_bt_set_link_supervision_timeout(const bt_bdaddr_t *addr, uint16_t timeout_slot);

/**
 * @brief       Set scan activity.
 *
 * @param[in]   scan_type: page scan or inquiry scan
 * @param[in]   scan_interval: slot number of scan interval (each slot 0.625ms)
 * @param[in]   scan_window: slot number of scan window (each slot 0.625ms)
 * @return int  0: Success. Otherwise, failed.
 */
int bta_bt_set_scan_activity(bt_scan_type_t scan_type, uint16_t scan_interval, uint16_t scan_window);

/**
 * @brief       Set access mode.
 *
 * @param[in]   mode: access mode
 * @return int  0: Success. Otherwise, failed.
 */
int bta_bt_set_access_mode(bt_access_mode_t mode);

/**
 ****************************************************************************************
 * @brief       Get bt access mode.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      Bluetooth device connection handle.
 ****************************************************************************************
 */
bt_access_mode_t bta_get_access_mode();

/**
 ****************************************************************************************
 *@ brief linearly maps unsigned values from one range to another range
 *@ param [in] from_val : from the input value to be mapped to val
 *@ param [in] from_min : from minimum value of input range
 *@ param [in] from_max : maximum value of input range from _max
 *@ param [in] to_min : The minimum value of the output range
 *@ param [in] to_max : The maximum value of the output range
 *@ return     The unsigned integer value after  mapping (if the input value exceeds the range,
               it is usually clamped or calculated in linear proportion)
****************************************************************************************
*/
uint32_t bta_unsigned_range_value_map(uint32_t from_val, uint32_t from_min, uint32_t from_max, uint32_t to_min, uint32_t to_max);

/**
 ****************************************************************************************
 * @brief       Get remote lmp version.
 * @param[in]   addr: Bluetooth device local id.
 * @param[in]   remote_version: Bluetooth device local id.
 * @return      Bluetooth device connection handle.
 ****************************************************************************************
 */
bool bta_get_remote_version(const bt_bdaddr_t *addr, bt_remote_version_t *remote_version);

/**
 ****************************************************************************************
 * @brief       Register l2cap enco callback.
 * @param[in]   process_echo_req: Process echo req callback.
 * @param[in]   process_echo_rsp: Process echo rsp callback.
 * @param[in]   fill_in_echo_req: Fill echo req data callback when send echo req.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_l2cap_echo_init(bta_l2cap_process_echo_req_cb process_echo_req,
                        bta_l2cap_process_echo_rsp_cb process_echo_rsp,
                        bta_l2cap_fill_in_echo_req_cb fill_in_echo_req);

/**
 ****************************************************************************************
 * @brief       Send l2cap echo req.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @param[in]   data: Echo req data.
 * @param[in]   data_len: Echo req data len.
 * @param[out]  sigid: Pointer to store the signaling identifier of the echo request.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_l2cap_send_echo_req(const bt_bdaddr_t *addr, const uint8_t *data, uint16_t data_len, uint8_t *sigid);

/**
 ****************************************************************************************
 * @brief       Send l2cap echo rsp.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @param[in]   sigid: l2cap signal id, see@bta_l2cap_process_echo_req_cb.
 * @param[in]   data: Echo rsp data.
 * @param[in]   data_len: Echo rsp data.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_l2cap_send_echo_rsp(const bt_bdaddr_t *addr, uint8_t sigid, const uint8_t *data, uint16_t data_len);

/**
 ****************************************************************************************
 * @brief       Set BR/EDR local name.
 * @param[in]   name: Pointer to the name.
 * @param[in]   len: name len.
 * @note        This function not write back to factory.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_bt_set_local_name(const char *name, uint8_t len);

/**
 ****************************************************************************************
 * @brief       Get BR/EDR local name.
 * @param[out]  name_buf: Pointer to the name buffer.
 * @param[in]   buf_len: buffer len.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_bt_get_local_name(char *name_buf, uint8_t buf_len);

/**
 ****************************************************************************************
 * @brief       Set BR/EDR local address.
 * @param[in]   addr: Pointer to the Bluetooth address of local device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_bt_set_local_addr(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Get BR/EDR local address.
 * @param[out]  addr: Pointer to the Bluetooth address of local device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_bt_get_local_addr(bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Register callback for fill manufacture eir data.
 * @note        eir_manufacture_data_callback will be call.
 ****************************************************************************************
 */
void bta_register_eir_manufacture_data_callback(void (*cb)(uint8_t *buff, uint32_t *offset));

bool bta_is_bt_initiator(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Check connection is central.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      Central or not.
 ****************************************************************************************
 */
bool bta_is_bt_central(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Check connection is in sniff.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      In sniff mode or not.
 ****************************************************************************************
 */
bool bta_is_in_sniff_mode(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       enable/exit bt sleep mode.
 * @param[in]   user: user type.
 * @param[in]   enable: enable/disable.
 ****************************************************************************************
 */
void bta_bt_write_sleep_enable(uint8_t user, bool enable);

/**
 ****************************************************************************************
 * @brief       Update connection qos.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @param[in]   tpoll_slot:
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_update_bt_device_qos(const bt_bdaddr_t *addr, uint8_t tpoll_slot);

/**
 ****************************************************************************************
 * @brief       Exit sniff mode.
 * @param[in]   addr: Pointer to the Bluetooth address of peer device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_exit_sniff(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Exit mhdt mode.
 * @param[in]   bdaddr: Pointer to the Bluetooth address of peer device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_request_exit_mhdt_mode(const bt_bdaddr_t *bdaddr);

/**
 ****************************************************************************************
 * @brief       Enter mhdt mode.
 * @param[in]   bdaddr: Pointer to the Bluetooth address of peer device.
 * @param[in]   tx_rates: Pointer to the Bluetooth address of peer device.
 * @param[in]   rx_rates: Pointer to the Bluetooth address of peer device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_request_enter_mhdt_mode(const bt_bdaddr_t *bdaddr, uint8_t tx_rates, uint8_t rx_rates);

/**
 ****************************************************************************************
 * @brief       set link policy prevent evnet.
 * @param[in]   enable: true:prevent sniff   false:allow sniff
 *              addr: mobile device address.
 ****************************************************************************************
 */
int bta_prevent_sniff_set(const bt_bdaddr_t *bdaddr, bool enable);

/**
 ****************************************************************************************
 * @brief       Register bt sniff config callback.
 * @param[in]   cb: Pointer to the sniff config callback.
 ****************************************************************************************
 */
void bta_register_bt_sniff_config_callback(bool (*cb)(bt_sniff_info_t *));

/**
 ****************************************************************************************
 * @brief       Register mhdt mode changed callback.
 * @param[in]   cb: Pointer to the mhdt mode changed callback.
 ****************************************************************************************
 */
void bta_register_mhdt_mode_change_callback(void (*cb)(struct bdaddr_t remote, bool isIn_mhdt_mode));

void bta_register_hci_log_report_callback(uint16_t max_len,
                int (*tx_cb)(const uint8_t *buf, uint16_t len),
                int (*rx_cb)(const uint8_t *buf, uint16_t len));

/**
 ****************************************************************************************
 * @brief       Retrieves the PSM associated with a given CID.
 *
 * @param[in]   conhdl  Connection handle identifying the ACL link.
 * @param[in]   scid    Set to true if `cid` is a Source CID, false if it is a Destination CID.
 * @param[in]   cid     Channel Identifier (either SCID or DCID based on `scid`).
 *
 * @return      The PSM value corresponding to the specified CID. Returns 0 if not found.
 ****************************************************************************************
 */
uint16_t bta_l2cap_get_psm_by_cid(uint16_t conhdl, bool scid, uint16_t cid);

/**
 ****************************************************************************************
 * @brief       APP get pts test device addr.
 * @return      addr: Pointer to the Bluetooth address of the pts device.
 ****************************************************************************************
 */
bt_bdaddr_t *bta_get_pts_address(void);

/**
 ****************************************************************************************
 * @brief       Set BT AFH Host channel classification to controller.
 * @return      Status of sending BT Host channel classification cmd.
 ****************************************************************************************
 */
int bta_bt_set_afh_chn_classification(bta_bt_chn_map_t channel_map);

/**
 ****************************************************************************************
 * @brief       To get bt role report role
 * @return      bt voice report role
 ****************************************************************************************
 */
bt_role_t bta_bt_get_report_bt_role();

/**
 ****************************************************************************************
 * @brief       To get voice report channel
 * @return      channel num
 ****************************************************************************************
 */
uint32_t bta_bt_get_voice_report_channel();

/**
 ****************************************************************************************
 *    ____  _          _   _ ___ ____       _    ____ ___
 *   | __ )| |_ __ _  | | | |_ _|  _ \     / \  |  _ \_ _|
 *   |  _ \| __/ _` | | |_| || || | | |   / _ \ | |_) | |
 *   | |_) | || (_| | |  _  || || |_| |  / ___ \|  __/| |
 *   |____/ \__\__,_| |_| |_|___|____/  /_/   \_\_|  |___|
 *
 ****************************************************************************************
 */

/**
 ****************************************************************************************
 * @brief       Register hid device callbacks.
 * @param[in]   callbacks: Pointer to callbacks for handling hid events.
 * @return      none
 ****************************************************************************************
 */
void bta_hid_register_callbacks(bt_hid_callbacks_t *callbacks);

/**
 ****************************************************************************************
 * @brief       Initiate connection to hid host
 * @param[in]   addr: Pointer to the Bluetooth address of the peer device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_hid_connect(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Initiate disconnection to hid host
 * @param[in]   addr: Pointer to the Bluetooth address of the peer device.
 * @return      0 if successful, non-zero otherwise.
 ****************************************************************************************
 */
int bta_hid_disconnect(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Determine whether the hid is connected.
 * @param[in]   addr: Pointer to the Bluetooth address of the peer device.
 * @return      Status of the operation.
 ****************************************************************************************
 */
bool bta_hid_is_connected(const bt_bdaddr_t *addr);

/**
 ****************************************************************************************
 * @brief       Hid device send sensor state.
 * @param[in]   addr: Pointer to the Bluetooth address of the peer device.
 * @param[in]   report: Pointer to the custom descriptor.
 * @return      0 if successful, non-zero otherwise..
 ****************************************************************************************
 */
int bta_hid_send_sensor_report(const bt_bdaddr_t *addr, const bt_hid_sensor_report_t *reportr);

/**
 ****************************************************************************************
 * @brief       Set the maximum DAC volume level for Bluetooth audio path
 * @param[in]   max_level: Maximum DAC volume index value obtained from codec HAL
 * @return      None
 ****************************************************************************************
 */
void bta_bt_set_max_dac_volume_level(uint8_t max_level);

/**
 ****************************************************************************************
 * @brief       Get the configured minimum DAC volume level of Bluetooth audio
 * @return      Configured minimum DAC volume index
 ****************************************************************************************
 */
uint8_t bta_bt_get_min_dac_volume_level(void);

/**
 ****************************************************************************************
 * @brief       Get the configured maximum DAC volume level of Bluetooth audio
 * @return      Configured maximum DAC volume index
 ****************************************************************************************
 */
uint8_t bta_bt_get_max_dac_volume_level(void);

/**
 ****************************************************************************************
 * @brief Register customer customized volume conversion callback function
 *
 * @details This API is provided for customer to register their own volume conversion implementation.
 *          Once the callback is registered successfully, all built-in volume conversion logic inside
 *          bluetooth stack will be replaced by customer's callback.
 *
 *          Supported conversion directions (indicated by vol_map_type):
 *          - A2DP volume to local volume
 *          - Local volume to A2DP volume
 *          - HFP volume to local volume
 *          - Local volume to HFP volume
 *          - LEA volume to local volume
 *          - Local volume to LEA volume
 *
 * @param callback Pointer of customer volume conversion callback
 *        @arg vol_map_type: Volume conversion direction, refer to bt_volume_map_t
 *        @arg vol: Input source volume value
 *        @return Converted target volume value
 *
 * @note After registration, all stack volume conversions for A2DP / HFP / LEA will use this callback.
 *       The default stack volume mapping logic is disabled.
 *
 * typedef enum {
 *     BT_VOLUME_MAP_A2DP_CONVERT_LOCAL = 0,
 *     BT_VOLUME_MAP_LOCAL_CONVERT_A2DP,
 *     BT_VOLUME_MAP_HFP_CONVERT_LOCAL,
 *     BT_VOLUME_MAP_LOCAL_CONVERT_HFP,
 *     BT_VOLUME_MAP_LEA_CONVERT_LOCAL,
 *     BT_VOLUME_MAP_LOCAL_CONVERT_LEA
 * } bt_volume_map_t;
 *****************************************************************************************
 */
void bta_bt_register_volume_map_convert_callback(uint32_t (*callback)(bt_volume_map_t vol_map_type, uint32_t vol));

/**
 ****************************************************************************************
 * @brief get local volume convert to absolute volume
 * @return converted absolute volum
 *****************************************************************************************
 */
uint32_t bta_bt_get_convert_volume(bt_volume_map_t vol_map_type, uint32_t vol);

#ifdef __cplusplus
}
#endif
