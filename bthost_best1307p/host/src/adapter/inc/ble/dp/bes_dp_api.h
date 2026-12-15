/***************************************************************************
 *
 * Copyright 2015-2022 BES.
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
#ifndef __BES_DP_API_H__
#define __BES_DP_API_H__
#include "ble_dp_common.h"
#ifdef BLE_HOST_SUPPORT
#ifdef __cplusplus
extern "C" {
#endif

#define BTIF_BLE_APP_DATAPATH_SERVER
#define BTIF_BLE_APP_DATAPATH_CLIENT

void bes_ble_datapath_server_register_event_callback(app_datapath_event_cb cb);
void bes_ble_datapath_server_send_data_via_notification(uint8_t conidx, uint8_t* ptrData, uint32_t length);
void bes_ble_datapath_server_send_data_via_indication(uint8_t conidx, uint8_t* ptrData, uint32_t length);
void bes_ble_add_datapathps(void);
void bes_ble_datapath_server_register_event_cb(app_datapath_event_cb callback);

void bes_ble_datapath_client_control_notification(uint8_t conidx, bool isEnable);
void bes_ble_datapath_client_send_data_via_write_command(uint8_t conidx, uint8_t* ptrData, uint32_t length);
void bes_ble_datapath_client_send_data_via_write_request(uint8_t conidx, uint8_t* ptrData, uint32_t length);
void bes_ble_datapath_client_register_callbacK(void *callback);

#ifdef BLE_WIRELESS_TRANS_SRV_ENABLED
void app_ble_wireless_trans_srv_register_callback(void *callback);
uint8_t app_ble_srv_send_attr1_data_via_notification(uint8_t *value, uint16_t len);
#endif

#ifdef BLE_WIRELESS_TRANS_CLI_ENABLED
void app_ble_wireless_trans_cli_register_callback(void *callback);
uint8_t app_ble_wireless_trans_cli_send_attr0_data_handler(uint16_t connhdl, const uint8_t *value, uint16_t len);
#endif

#ifdef BLE_WIFI_SRV_ENABLED
typedef struct {
    uint8_t event;
    uint8_t conidx;
    uint8_t* data;
    uint16_t len;
} __attribute__((packed)) ble_wifi_param_u;

enum BLE_WIFI_EVENT_TYPE_E
{
    BLE_WIFI_SRV_CONN = 1,

    BLE_WIFI_SRV_DISCONN,
    BLE_WIFI_SRV_MTU,
    BLE_WIFI_SRV_RX,
    BLE_WIFI_SRV_SENDDONE,
    BLE_WIFI_SRV_EVENT_NUM,
};

typedef void(*ble_wifi_event_cb)(ble_wifi_param_u *para_p);
void bes_ble_wifi_srv_register_event_cb(ble_wifi_event_cb callback);
void bes_ble_wifi_srv_send_data_via_notification(uint8_t conidx, uint8_t *data, uint16_t len);
#endif


#ifdef __cplusplus
}
#endif
#endif
#endif /* __BES_DP_API_H__ */
