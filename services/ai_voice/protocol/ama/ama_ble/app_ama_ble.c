#ifdef __AI_VOICE_BLE_ENABLE__
/*
 * INCLUDE FILES
 ****************************************************************************************
 */
#include "app_ai_ble.h"
#include "ai_control.h"
#include "bes_ai_api.h"

void app_ama_gatt_svc_event_report(bes_ble_ai_event_param_t *param)
{
    switch(param->event_type)
    {
        case BES_BLE_AI_CONN:
        {
            if(app_ai_get_connected_num() == AI_CONNECT_NUM_MAX)
            {
                AI_VOICE_TRACE(1,"%s, Already connected max num ai !!!", __func__);
            }
            else
            {
                uint8_t connect_index = app_ai_set_ble_connect_info(AI_TRANSPORT_BLE, AI_SPEC_AMA, param);
                if (!app_ai_ble_is_connected(connect_index) || (param->conidx == app_ai_env[connect_index].connectionIndex))
                {
                    if (BLE_INVALID_CONNECTION_INDEX == app_ai_env[connect_index].connectionIndex)
                    {
                        app_ai_connected_evt_handler(param->conidx, connect_index, param->connhdl);
                        if (app_ai_env[connect_index].mtu > 0)
                        {
                            ai_function_handle(CALLBACK_UPDATE_MTU, NULL, app_ai_env[connect_index].mtu,
                                                                                AI_SPEC_AMA, SET_BLE_FLAG(param->conidx));
                        }
                    }
                    ai_function_handle(CALLBACK_AI_CONNECT, NULL, AI_TRANSPORT_BLE, AI_SPEC_AMA, SET_BLE_FLAG(param->conidx));
                }
            }
        }break;
        case BES_BLE_AI_TX_DONE_EVENT:
        {
            ai_function_handle(CALLBACK_DATA_SEND_DONE, NULL, 0, AI_SPEC_AMA, SET_BLE_FLAG(param->conidx));
        }break;
        case BES_BLE_AI_RECEIVED_EVENT:
        {
            if(param->data.received.data_type == BES_BLE_AI_CMD)
            {
                ai_function_handle(CALLBACK_CMD_RECEIVE, param->data.received.data, param->data.received.data_len,
                                   AI_SPEC_AMA, SET_BLE_FLAG(param->conidx));
            }
        }break;
        default:
            break;
    };
}

void app_ama_ble_send(uint8_t conidx, uint8_t* ptrData, uint32_t length, bool isNtf)
{
    bes_ble_ai_data_send_param_t param;
    param.ai_type = BES_BLE_AI_SPEC_AMA;
    param.conidx = conidx;
    param.gatt_event_type = isNtf ? BES_BLE_AI_GATT_NOTIFY : BES_BLE_AI_GATT_INDICATE;
    param.data_len = length;
    param.data = ptrData;
    bes_ble_ai_gatt_data_send(&param);
}

bool app_ama_ble_send_via_notification(uint8_t* ptrData, uint32_t length, uint8_t ai_index, uint8_t conidx)
{
    bool ret = true;
    app_ama_ble_send(conidx, ptrData, length, true);
    return ret;
}

void app_ama_ble_send_via_indication(uint8_t* ptrData, uint32_t length, uint8_t ai_index, uint8_t conidx)
{
    app_ama_ble_send(conidx, ptrData, length, false);
}

#endif //__AI_VOICE_BLE_ENABLE__

