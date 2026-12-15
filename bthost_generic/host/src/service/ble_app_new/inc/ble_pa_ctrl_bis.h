/***************************************************************************
 *
 * Copyright 2020-2026 BES.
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
#ifndef __BLE_PA_CTRL_BIS_H__
#define __BLE_PA_CTRL_BIS_H__

/* HCI DBG Subevent Code for PA Data BIS Info Report */
#define HCI_DBG_LE_PA_DATA_BIS_INFO_REP_EVT_SUBCODE  0x49

#ifdef __cplusplus
extern "C" {
#endif

#include "bthost_logger.h"
#include "ble_core_common.h"
#include "btm_vendor.h"
#include "gaf_bis_media_stream.h"
#include "cfifo.h"

#include "le_pac_bis.h"

/* --- Enums --- */

enum ble_pacb_role
{
    BLE_PACB_BIS_TX_ROLE,
    BLE_PACB_CENTRAL_ROLE,
    BLE_PACB_PERIPH_ROLE,
    BLE_PACB_ROLE_MAX,
};

/* TX data path mode: GAF audio stream vs hardware timer */
enum ble_pacb_mode
{
    BLE_PACB_MODE_GAF,      /* GAF audio stream (codec + DMA capture/playback) */
    BLE_PACB_MODE_HWTIMER,  /* Hardware timer + app_bap_dp_itf_send_data_directly */
    BLE_PACB_MODE_MAX,
};

/* --- Macros --- */

#define BLE_PACB_BIS_TABLE_MAX   4
#define BLE_PACB_MAX_ADD_INFO    3

#define BLE_PACB_DEFAULT_SAMPLE_RATE    48000
#define BLE_PACB_DEFAULT_CHANNEL_NUM    1

#define BLE_PACB_BIS_FIFO_FRAME_MAX    3

/* --- Type definitions --- */

/* Per-BIS device address template */
typedef struct
{
    uint8_t bis_addr[6];
} ble_pacb_bis_template_t;

/* BIS config group for a given SDU interval */
typedef struct
{
    uint32_t sdu_intv;                          /* SDU interval in us */
    uint16_t pa_intv;                           /* PA interval in 1.25ms units */
    uint16_t max_sdu;                           /* Max PDU = max SDU */
    uint16_t hdt_rate;                          /* HDT rate config */
    bool     fa;                                /* Fast Access enable */
    uint8_t  bis_mss;                           /* Max Segment Size */
    uint16_t bis_offset[BLE_PACB_MAX_ADD_INFO]; /* Per-BIS offsets in us */
} ble_pacb_bis_cfg_group_t;

typedef struct
{
    uint32_t sample_rate;
    float    frame_ms;
    uint8_t  num_channels;
    uint16_t frame_size;
    uint16_t iso_handle;       /* CIS/BIS stream local handle */
    uint16_t iso_interval_us;  /* ISO interval in us */
} PACB_STREAM_INFO_T;

/* Playback frame data header stored in each cfifo entry */
typedef struct
{
    uint32_t  time_stamp;
    uint16_t  seq_nb;
    uint32_t  data_len;
    uint8_t  *data;
    bool      isPLC;
} __attribute__ ((aligned(8))) ble_pacb_frame_hdr_t;

typedef struct ble_pacb_env
{
    enum ble_pacb_role role;
    uint8_t  broadcast_code[16];
    bool     pa_sync_established;
    uint8_t  pa_adv_handle;
    uint16_t pa_sync_hdl;
    uint8_t  bis_tx_idx;
    uint8_t  cfg_idx;
    uint32_t sdu_interval;
    uint32_t big_sync_delay_us;
    uint32_t transport_latency_big_us;
    PACB_STREAM_INFO_T stream_info;
    uint16_t tx_iso_handle;     /* Central local BIS src TX handle */
    uint8_t  num_bis;
    uint16_t bis_iso_handle[BLE_PACB_BIS_TABLE_MAX];  /* Per-BIS ISO handles */
    cfifo    bis_frame_fifo[BLE_PACB_BIS_TABLE_MAX];   /* Per-BIS cfifo instances */
    uint8_t *bis_frame_buf[BLE_PACB_BIS_TABLE_MAX];    /* Per-BIS backing buffers */
    uint8_t *capture_frame_cache;                      /* TX frame cache */
    bool     buf_inited;
    bool     combo;
    enum ble_pacb_mode mode;     /* GAF audio vs HW timer */
} ble_pacb_env_t;

/* --- PACB event types --- */

/* Events from ble_pacb_event_callback use generic names.
 * Events from ble_pacb_central_event_callback use CENTRAL_ prefix. */
enum ble_pacb_event
{
    BLE_PACB_EVENT_BIG_OPENED,
    BLE_PACB_EVENT_CENTRAL_BIG_OPENED,
    BLE_PACB_EVENT_BIG_CLOSED,
    BLE_PACB_EVENT_CENTRAL_BIG_CLOSED,
    BLE_PACB_EVENT_ISO_PATH_SETUP,
    BLE_PACB_EVENT_CENTRAL_ISO_PATH_SETUP,
    BLE_PACB_EVENT_ISO_PATH_REMOVED,
    BLE_PACB_EVENT_CENTRAL_ISO_PATH_REMOVED,
};

/* --- Callback registration --- */

/* App-layer callback table */
typedef struct
{
    void (*pacb_event_cb)(uint8_t event, bap_event_param_t param);
    void (*rx_data_cb)(uint16_t conhdl);
    void (*stream_buf_init_cb)(void);
    void (*stream_buf_deinit_cb)(void);
    void (*bis_tx_stream_start_cb)(void);
    void (*bis_tx_stream_stop_cb)(void);
    void (*tx_timer_start_cb)(void);
    void (*tx_timer_stop_cb)(void);
} ble_pacb_callbacks_t;

/* --- Public API --- */

void ble_pacb_register_callbacks(const ble_pacb_callbacks_t *cbs);

void ble_pacb_module_init(void);

bt_status_t ble_pacb_pa_data_ctrl_bis_enable(uint8_t role, uint8_t index, uint8_t combo);

bt_status_t ble_pacb_set_dft_params(bap_pa_data_ctrl_bis_params_t *params);

bt_status_t ble_pacb_add_bis_info(uint8_t num_bis);

bt_status_t ble_pacb_local_pa_create_bis_sync(uint8_t bis_id);

bt_status_t ble_pacb_rem_pa_create_bis_sync(uint8_t bis_id);

bt_status_t ble_pacb_rem_pa_create_bis_src(bap_rem_pa_create_bis_src_params_t *params);

bt_status_t ble_pacb_local_pa_create_bis_src(uint8_t bis_tx_idx);

void ble_pacb_start_pa(void);

void ble_pacb_create_pa_sync(void);

void ble_pacb_bis_info_report_callback(const ble_gap_evt_packet_t *pkt);

bt_status_t ble_pacb_rmv_bis_info_to_pa_data(const bap_rmv_bis_info_to_pa_data_params_t *params);

bt_status_t ble_pacb_rmv_bis_info_by_idx(uint8_t bis_tx_idx);

bt_status_t ble_pacb_clr_bis_info_to_pa_data(const bap_clr_bis_info_to_pa_data_params_t *params);

bt_status_t ble_pacb_clr_bis_info(void);

bt_status_t ble_pacb_bis_nse_update(const bap_bis_nse_update_params_t *params);

bt_status_t ble_pacb_set_big_combo_sync_info(void);

bt_status_t ble_pacb_set_big_combo_fa_cfa_onfig(void);

/* Setup ISO TX/RX data path (called by app layer from BIG_OPENED handler) */
void ble_pacb_setup_tx_data_path(bap_big_opened_t *big_opened, bap_iso_param_t *iso_param);
void ble_pacb_setup_rx_data_path(bap_big_opened_t *big_opened, bap_iso_param_t *iso_param,
                                 bool register_rx_cb);

/* Buffer management (delegate to app layer via callbacks) */
void ble_pacb_stream_buf_init(void);
void ble_pacb_buf_deinit(void);

/* BIS TX stream (delegate to app layer via callbacks) */
void ble_pacb_bis_tx_stream_start(void);
void ble_pacb_bis_tx_stream_stop(void);

/* Accessors */
PACB_STREAM_INFO_T* ble_get_pacb_stream_info(void);
ble_pacb_env_t* ble_pacb_get_env(void);
const ble_pacb_bis_cfg_group_t* ble_pacb_get_bis_cfg_pub(void);

#ifdef __cplusplus
}
#endif

#endif /* __BLE_PA_CTRL_BIS_H__ */
