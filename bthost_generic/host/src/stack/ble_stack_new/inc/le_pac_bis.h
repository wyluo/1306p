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
#ifndef __LE_PAC_BIS_H__
#define __LE_PAC_BIS_H__

#include "bap_service.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * HDT PA Data Control BIS Parameters
 *
 * Used as parameter for bap_set_dft_pa_data_ctrl_bis_params().
 * This structure matches hci_dbg_set_dft_pa_data_ctrl_bis_params_cmd in co_hci.h.
 */
typedef struct
{
    /// Advertising handle
    uint8_t adv_hdl;
    /// SDU interval in microseconds
    uint32_t sdu_interval;
    /// 0: Unencrypted, 1: Encrypted
    uint8_t encryption;
    /// Group Initialization Vector (4 bytes)
    uint8_t giv[4];
    /// Group Session Key Diversifier (4 bytes)
    uint8_t gskd[4];
} bap_pa_data_ctrl_bis_params_t;

/**
 * HDT PA Data Control BIS Parameters Test Command API
 *
 * Configure/Enable PA Data Control BIS TX function default parameters.
 * This command is used to set global parameters (like PHY, encryption, SDU interval, etc.)
 * for the entire function group, preparing for subsequent BIS information addition.
 *
 * @param params                 Pointer to bap_pa_data_ctrl_bis_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_set_dft_pa_data_ctrl_bis_params(const bap_pa_data_ctrl_bis_params_t *params);

/**
 * HDT Add BIS Info to PA Data
 *
 * Used as parameter for bap_add_bis_info_to_pa_data().
 */
typedef struct
{
    /// Advertising handle
    uint8_t  adv_hdl;
    /// BIS tx index by host
    uint8_t  bis_tx_idx;
    /// The address of bis tx device (6 bytes)
    uint8_t  bis_addr[6];
    /// Prefer how many times payloads can be transmitted (0 is no preference)
    uint8_t  pref_irc;
    /// PHY, bit 0: 1Mbps, bit 1: 2Mbps, bit 2: LE-Coded
    uint8_t  phy;
    /// max pdu equals to max_sdu
    uint16_t max_pdu_sdu;
    /// bis offset to pa
    uint16_t bis_offset;
} bap_add_bis_info_to_pa_data_params_t;

/**
 * HDT Add BIS Info to PA Data Command API
 *
 * Add BIS information to an existing PA (Periodic Advertising).
 * This command is used to associate a BIS TX device's information
 * (address, BIS index, PDU size) with a periodic advertising train
 * for PA data control BIS functionality.
 *
 * @param params                 Pointer to bap_add_bis_info_to_pa_data_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_add_bis_info_to_pa_data(const bap_add_bis_info_to_pa_data_params_t *params);

/**
 * HDT Local PA Create BIS Sync Parameters
 *
 * Used as parameter for bap_local_pa_create_bis_sync().
 */
typedef struct
{
    /// Advertising handle
    uint8_t  adv_hdl;
    /// BIS tx index by host
    uint8_t  bis_tx_idx;
    /// The address of bis tx device (6 bytes)
    uint8_t  bis_addr[6];
    /// Synchronization timeout for BIG (step 10ms, range 0x000A-0x4000)
    uint16_t big_sync_timeout;
    /// 0: Unencrypted, 1: Encrypted
    uint8_t  encryption;
    /// Code used for encrypting or decrypting payloads (16 bytes)
    uint8_t  broadcast_code[16];
    /// bis fa en
    uint8_t  bis_fa_en;
} bap_local_pa_create_bis_sync_params_t;

/**
 * HDT Local PA Create BIS Sync Command API
 *
 * Use local PA to create BIS synchronization.
 * This command uses a locally generated periodic advertising train
 * to synchronize BIS.
 *
 * @param callback             Callback function for BIG events (optional, can be NULL)
 * @param params                 Pointer to bap_local_pa_create_bis_sync_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_local_pa_create_bis_sync(bap_event_callback_t callback,
                                         const bap_local_pa_create_bis_sync_params_t *params);

/**
 * HDT Remote PA Create BIS Sync Parameters
 *
 * Used as parameter for bap_rem_pa_create_bis_sync().
 */
typedef struct
{
    /// Sync handle
    uint16_t sync_hdl;
    /// BIS tx index by host
    uint8_t  bis_tx_idx;
    /// The address of bis tx device (6 bytes)
    uint8_t  bis_addr[6];
    /// Synchronization timeout for BIG (step 10ms, range 0x000A-0x4000)
    uint16_t big_sync_timeout;
    /// 0: Unencrypted, 1: Encrypted
    uint8_t  encryption;
    /// Code used for encrypting or decrypting payloads of an encrypted Broadcast Isochronous Stream
    uint8_t  broadcast_code[16];
    /// bis fa en
    uint8_t  bis_fa_en;
} bap_rem_pa_create_bis_sync_params_t;

/**
 * HDT Remote PA Create BIS Sync Command API
 *
 * Use remote PA to create BIS synchronization.
 * This command uses a periodic advertising train from a remote device
 * to synchronize BIS.
 *
 * @param callback             Callback function for BIG events (optional, can be NULL)
 * @param params                 Pointer to bap_rem_pa_create_bis_sync_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_rem_pa_create_bis_sync(bap_event_callback_t callback,
                                       const bap_rem_pa_create_bis_sync_params_t *params);

/// BIS TX info for each BIS in a BIG for BAP event
typedef struct
{
    /// BIS tx index
    uint8_t bis_tx_idx;
    /// 0: Unencrypted, 1: Encrypted
    uint8_t encryption;
    /// bis offset to pa
    uint16_t offset;
    /// The address of bis tx device
    bt_bdaddr_t bis_tx_addr;
} bap_bis_tx_info_t;

/// BAP event structure for PA data BIS info report (corresponding to HCI_DBG_LE_PA_DATA_BIS_INFO_REP_EVT_SUBCODE)
typedef struct
{
    /// Debug event subevent code (0x49)
    uint8_t sub_code;
    /// Periodic advertising sync handle
    uint16_t sync_hdl;
    /// Config of NSE
    uint16_t  bis_opt_cfg;
    /// Number of BIS in the BIG
    uint8_t big_num;
    /// BIS TX info array
    bap_bis_tx_info_t bis_tx_info[BAP_TOTAL_BIG_COUNT];
} __attribute__((packed)) bap_ev_le_pa_data_bis_info_rep_t;

/**
 * HDT Local PA Create BIS Source Parameters
 *
 * Used as parameter for bap_local_pa_create_bis_src().
 * This structure matches hci_dbg_local_pa_create_bis_src_cmd in co_hci.h.
 */
typedef struct
{
    /// Advertising handle
    uint8_t  adv_hdl;
    /// BIS tx index by host
    uint8_t  bis_tx_idx;
    /// The address of bis tx device (6 bytes)
    uint8_t  bis_addr[6];
    /// 0: Unencrypted, 1: Encrypted
    uint8_t  encryption;
    /// Code used for encrypting or decrypting payloads (16 bytes)
    uint8_t  broadcast_code[16];
    /// bis fa en
    uint8_t  bis_fa_en;
} bap_local_pa_create_bis_src_params_t;

/**
 * HDT Local PA Create BIS Source Command API
 *
 * Create a BIS source using local PA synchronization.
 * This command creates a BIS source for a local periodic advertising train.
 * Same signature pattern as bap_impl_create_big: callback as first parameter.
 *
 * @param callback             Callback function for BIG events (optional, can be NULL)
 * @param params               Pointer to bap_local_pa_create_bis_src_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_local_pa_create_bis_src(bap_event_callback_t callback,
                                        const bap_local_pa_create_bis_src_params_t *params);

/**
 * HDT Remote PA Create BIS Source Parameters
 *
 * Used as parameter for bap_rem_pa_create_bis_src().
 */
typedef struct
{
    /// Sync handle
    uint16_t sync_hdl;
    /// BIS tx index by host
    uint8_t  bis_tx_idx;
    /// 0: Unencrypted, 1: Encrypted
    uint8_t  encryption;
    /// Code used for encrypting or decrypting payloads (16 bytes)
    uint8_t  broadcast_code[16];
    /// bis fa en
    uint8_t  bis_fa_en;
    /// debug for ellisys can capture bis(default 0xFF)
    uint8_t  adv_hdl;
} bap_rem_pa_create_bis_src_params_t;

/**
 * HDT Remote PA Create BIS Source Command API
 *
 * Create a BIS source using remote PA synchronization.
 * This command creates a BIS source for a remote periodic advertising train.
 * Same signature pattern as bap_impl_create_big: callback as first parameter.
 *
 * @param callback             Callback function for BIG events (optional, can be NULL)
 * @param params               Pointer to bap_rem_pa_create_bis_src_params_t structure
 *                             - sync_hdl: Sync handle
 *                             - encryption: 0=Unencrypted, 1=Encrypted
 *                             - broadcast_code: 16-byte broadcast code
 *                             - adv_hdl: debug adv handle (default 0xFF)
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_rem_pa_create_bis_src(bap_event_callback_t callback,
                                      const bap_rem_pa_create_bis_src_params_t *params);

/**
 * HCI PA Data Control BIS Enable Command Parameters
 *
 * Used as parameter for bap_pa_data_ctrl_bis_enable().
 * This structure matches hci_dbg_pa_data_ctrl_bis_en_cmd in co_hci.h.
 */
typedef struct
{
    /// Enable/disable Control BIS TX feature (0: disable, 1: enable)
    uint8_t  enable;
    /// Per adv private data header
    uint8_t  pa_data_header;
    /// Control BIS TX feature version
    uint16_t pa_ctrl_bis_tx_version;
    /// T_mss_for_bis_tx (Maximum Segment Size for BIS transmission)
    uint8_t  bis_mss;
    /// Optional configuration items (see #enum pa_data_ctrl_bis_opt_cfg_field)
    uint8_t  opt_cfg;
} bap_pa_data_ctrl_bis_en_params_t;

/**
 * HCI PA Data Control BIS Enable Command API
 *
 * Control BIS TX feature in periodic advertising data.
 * This command enables or disables the BIS TX feature and configures
 * related parameters for PA data control.
 *
 * @param params               Pointer to bap_pa_data_ctrl_bis_en_params_t structure
 *                             - enable: Enable/disable Control BIS TX feature
 *                             - pa_data_header: Per adv private data header
 *                             - pa_ctrl_bis_tx_version: Feature version
 *                             - bis_mss: Maximum Segment Size for BIS transmission
 *                             - opt_cfg: Optional configuration items
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_pa_data_ctrl_bis_enable(const bap_pa_data_ctrl_bis_en_params_t *params);

/**
 * HCI RMV BIS Info to PA Data Command Parameters
 *
 * Used as parameter for bap_rmv_bis_info_to_pa_data().
 */
typedef struct
{
    /// Advertising handle
    uint8_t adv_hdl;
    /// BIS tx index by host
    uint8_t bis_tx_idx;
    /// The address of bis tx device
    uint8_t bis_addr[6];
} bap_rmv_bis_info_to_pa_data_params_t;

/**
 * HCI RMV BIS Info to PA Data Command API
 *
 * Remove BIS information from periodic advertising data.
 *
 * @param params               Pointer to bap_rmv_bis_info_to_pa_data_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_rmv_bis_info_to_pa_data(const bap_rmv_bis_info_to_pa_data_params_t *params);

/**
 * HCI CLR BIS Info to PA Data Command Parameters
 *
 * Used as parameter for bap_clr_bis_info_to_pa_data().
 */
typedef struct
{
    /// Advertising handle
    uint8_t adv_hdl;
} bap_clr_bis_info_to_pa_data_params_t;

/**
 * HCI CLR BIS Info to PA Data Command API
 *
 * Clear all BIS information from periodic advertising data.
 *
 * @param params               Pointer to bap_clr_bis_info_to_pa_data_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_clr_bis_info_to_pa_data(const bap_clr_bis_info_to_pa_data_params_t *params);

/**
 * HCI BIS NSE Update Command Parameters
 *
 * Used as parameter for bap_bis_nse_update().
 * This structure matches hci_dbg_bis_nse_update_cmd in co_hci.h.
 */
typedef struct
{
    /// Advertising handle
    uint8_t adv_hdl;
    /// NSE of all PA-controlled BISs
    ///  0 indicates using the original NSE value
    ///  otherwise, the new NSE value(max to original NSE)
    uint8_t new_nse;
} bap_bis_nse_update_params_t;

/**
 * HCI BIS NSE Update Command API
 *
 * Update the NSE (Number of Subevents) of all PA-controlled BISs.
 *
 * @param params               Pointer to bap_bis_nse_update_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_bis_nse_update(const bap_bis_nse_update_params_t *params);

/**
 * HCI Set BIG Combo Sync Info Command Parameters
 *
 * Used as parameter for bap_set_big_combo_sync_info().
 * This structure matches hci_dbg_set_big_combo_sync_info_cmd in co_hci.h.
 */
typedef struct
{
    /// Enable big combo vendor sync info (0: disable, 1: enable)
    uint8_t  enable;
    /// PHY type
    uint8_t  phy;
    /// Interval (in units of 1.25 ms, i.e. 2 slots)
    uint16_t interval;
    /// Sync timeout (in units of 10ms)
    uint16_t sync_to;
    /// CRC init (3 bytes)
    uint8_t  crcinit[3];
    /// Access address (4 bytes)
    uint8_t  aa[4];
    /// Channel mapping (5 bytes)
    uint8_t  ch_map[5];
    /// ISO data through EM or HCI (1: EM, 0: HCI)
    uint8_t  data_through_em;
    /// HDTP enable
    bool     hdtp_en;
    /// HB enable
    bool     hb_en;
    /// Preferred rates for LE Coded PHY (at least one bit shall be set)
    uint16_t coded_rates;
    /// Preferred contiguous rates for LE HDT PHY (at least one bit shall be set)
    uint16_t hdt_rates;
    /// MIC length for BIG when LE HDT PHY is selected
    uint8_t  hdt_mic_len_flag;
    /// Preferred HDT packet format for data transmission when BIS is on LE HDT PHY
    uint8_t  hdt_packet_format;
    /// Number of blocks per payload when packet format 1 is used on LE HDT PHY
    uint8_t  hdt_blks_per_pld;
} bap_set_big_combo_sync_info_params_t;

/**
 * HCI Set BIG Combo Sync Info Command API
 *
 * Set BIG combo vendor sync information.
 * This command configures the BIG combo sync parameters including PHY,
 * interval, timeout, CRC, access address, channel map, and HDT options.
 *
 * @param params               Pointer to bap_set_big_combo_sync_info_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_set_big_combo_sync_info(const bap_set_big_combo_sync_info_params_t *params);

/**
 * HCI Set BIG Combo FA Config Command Parameters
 *
 * Used as parameter for bap_set_big_combo_fa_config().
 * This structure matches hci_dbg_set_big_combo_fa_config_cmd in co_hci.h.
 */
typedef struct
{
    /// FA RX power up timing
    uint8_t  fa_rxpwrup;
    /// FA TX power up timing
    uint8_t  fa_txpwrup;
    /// FA RX power down timing
    uint8_t  fa_rxpwrdn;
    /// FA TX power down timing
    uint8_t  fa_txpwrdn;
    /// FA RX wait timing
    uint8_t  fa_rxwait;
    /// FA TX wait timing
    uint8_t  fa_txwait;
    /// FA OK abort configuration
    uint8_t  faok_abort;
    /// Reserved for future use
    uint8_t  rfu;
} bap_set_big_combo_fa_config_params_t;

/**
 * HCI Set BIG Combo FA Config Command API
 *
 * Set BIG combo FA (Fast Access) configuration parameters.
 * This command configures the FA timing parameters for BIS TX/RX
 * power up/down and wait intervals.
 *
 * @param params               Pointer to bap_set_big_combo_fa_config_params_t structure
 *
 * @return BT_STS_SUCCESS: Success, other values indicate error codes
 */
bt_status_t bap_set_big_combo_fa_config(const bap_set_big_combo_fa_config_params_t *params);

#if defined(__cplusplus)
}
#endif

#endif /* __LE_PAC_BIS_H__ */
