/**
 ****************************************************************************************
 *
 * @file app_sv.c
 *
 * @brief Smart Voice Application entry point
 *
 * Copyright (C) BES
 *
 *
 ****************************************************************************************
 */

/**
 ****************************************************************************************
 * @addtogroup APP
 * @{
 ****************************************************************************************
 */
#ifdef DUAL_MIC_RECORDING
#include "bluetooth_ble_api.h"
#include "ai_transport.h"
#include "ai_manager.h"
#include "ai_thread.h"
#include "ai_control.h"
#include "app_ai_ble.h"
#include "app_recording_ble.h"

#define DEFAULT_IDX 0

bool app_recording_send_cmd_via_notification(uint8_t* ptrData, uint32_t length)
{
    bes_ble_ai_data_send_param_t param;

    AI_VOICE_TRACE(2,"%s len= %d", __func__, length);
    param.ai_type         = BES_BLE_AI_SPEC_RECORDING;
    param.conidx          = app_ai_env[DEFAULT_IDX].connectionIndex;
    param.gatt_event_type = BES_BLE_AI_GATT_NOTIFY;
    param.data_type       = BES_BLE_AI_CMD;
    param.data_len        = length;
    param.data            = ptrData;
    bes_ble_ai_gatt_data_send(&param);

    return true;
}

void app_recording_send_cmd_via_indication(uint8_t* ptrData, uint32_t length)
{
    bes_ble_ai_data_send_param_t param;

    AI_VOICE_TRACE(2,"%s len= %d", __func__, length);
    param.ai_type         = BES_BLE_AI_SPEC_RECORDING;
    param.conidx          = app_ai_env[DEFAULT_IDX].connectionIndex;
    param.gatt_event_type = BES_BLE_AI_GATT_INDICATE;
    param.data_type       = BES_BLE_AI_CMD;
    param.data_len        = length;
    param.data            = ptrData;
    bes_ble_ai_gatt_data_send(&param);

}

bool app_recording_send_data_via_notification(uint8_t* ptrData, uint32_t length)
{
    bes_ble_ai_data_send_param_t param;

    AI_VOICE_TRACE(2,"%s len= %d", __func__, length);
    param.ai_type         = BES_BLE_AI_SPEC_RECORDING;
    param.conidx          = app_ai_env[DEFAULT_IDX].connectionIndex;
    param.gatt_event_type = BES_BLE_AI_GATT_NOTIFY;
    param.data_type       = BES_BLE_AI_DATA;
    param.data_len        = length;
    param.data            = ptrData;
    bes_ble_ai_gatt_data_send(&param);

    return TRUE;
}

void app_recording_send_data_via_indication(uint8_t* ptrData, uint32_t length)
{
    bes_ble_ai_data_send_param_t param;

    AI_VOICE_TRACE(2,"%s len= %d", __func__, length);
    param.ai_type         = BES_BLE_AI_SPEC_RECORDING;
    param.conidx          = app_ai_env[DEFAULT_IDX].connectionIndex;
    param.gatt_event_type = BES_BLE_AI_GATT_INDICATE;
    param.data_type       = BES_BLE_AI_DATA;
    param.data_len        = length;
    param.data            = ptrData;
    bes_ble_ai_gatt_data_send(&param);
}

void app_recording_gatt_svc_event_report(bes_ble_ai_event_param_t *param)
{
    AI_VOICE_TRACE(0,"[%s] %d",__func__, param->event_type);

    switch(param->event_type)
    {
        case BES_BLE_AI_CONN:
        {
        }break;
        case BES_BLE_AI_SVC_ADD_DONE:
        {
        }break;
        case BES_BLE_AI_TX_DONE_EVENT:
        {
            ai_function_handle(CALLBACK_DATA_SEND_DONE, NULL, 0, AI_SPEC_RECORDING, 0);
        }break;
        case BES_BLE_AI_RECEIVED_EVENT:
        {
            if(param->data.received.data_type == BES_BLE_AI_DATA)
            {
                AI_VOICE_TRACE(2,"%s length is %d", __func__, param->data.received.data_len);
                ai_function_handle(CALLBACK_CMD_RECEIVE, param->data.received.data,
                                   param->data.received.data_len, AI_SPEC_RECORDING, 0);
            }
        }break;
        case BES_BLE_AI_CHANGE_CCC_EVENT:
        {

            uint8_t connect_index = app_ai_set_ble_connect_info(AI_TRANSPORT_BLE, AI_SPEC_RECORDING, param);

            app_ai_env[DEFAULT_IDX].isCmdNotificationEnabled = param->data.chnage_ccc.ntf_ind_flag;
            if (app_ai_env[DEFAULT_IDX].isCmdNotificationEnabled)
            {
                if (BLE_INVALID_CONNECTION_INDEX == app_ai_env[DEFAULT_IDX].connectionIndex)
                {
                    app_ai_connected_evt_handler(param->conidx, connect_index, param->connhdl);

                    if (app_ai_env[DEFAULT_IDX].mtu > 0)
                    {
                        ai_function_handle(CALLBACK_UPDATE_MTU, NULL,
                                            app_ai_env[DEFAULT_IDX].mtu, AI_SPEC_RECORDING, 0);
                    }
                }
            }

            ai_function_handle(CALLBACK_AI_CONNECT, NULL, AI_TRANSPORT_BLE, AI_SPEC_RECORDING, 0);

        }break;
        default:
            break;
    };
}

#endif //__AI_VOICE_BLE_ENABLE__

