#include "ke_mem.h"
#include "ai_thread.h"
#include "ai_transport.h"
#include "app_bt.h"
#include "hal_trace.h"
#include "app_mma_cmd_handle.h"
#include "app_mma_state_env.h"
#include "bt_drv_interface.h"
#include "gap.h"
#include "app_tws_ibrt.h"
#include "apps.h"


void app_mma_get_device_info_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }

    uint8_t rspData[80];
    uint16_t rspLen = 0;
    uint32_t devInfoMask = *(uint32_t*)payLoad->param;
    uint16_t devVersion = app_mma_get_devVersion();

    for (uint8_t i = 0; i < sizeof(devInfoMask)*8; i++) {
        if(devInfoMask & (1 << i)){
            switch (i) {
                case MMA_ATTR_TYPE_NAME:
                    /*
                    rspData[rspLen++] = strlen(name) + 1;   //rspLen
                    rspData[rspLen++] = i;    //MMA_ATTR_TYPE
                    memcpy(&rspData[rspLen], name, strlen(name));
                    rspLen = rspLen + strlen(name);
                    */
                    break;

                case MMA_ATTR_TYPE_VERSION:
                    rspData[rspLen++] = MMA_ATTR_LEN_VERSION;
                    rspData[rspLen++] = MMA_ATTR_TYPE_VERSION;
                    rspData[rspLen++] = BYTE1(devVersion);   //version
                    rspData[rspLen++] = BYTE0(devVersion);   //version
                    AI_VOICE_TRACE(0,"[%s] sizeof(devVersion):%d BYTE1:%d BYTE0:%d",__func__, sizeof(devVersion), BYTE1(devVersion), BYTE0(devVersion));
                    
#if defined(IBRT) && !defined(FREEMAN_OTA_ENABLED)
                    rspData[rspLen++] = BYTE1(devVersion);   //version
                    rspData[rspLen++] = BYTE0(devVersion);   //version
#endif
                    break;

                case MMA_ATTR_TYPE_BATTERY:
                    rspData[rspLen++] = MMA_ATTR_LEN_BATTERY;
                    rspData[rspLen++] = MMA_ATTR_TYPE_BATTERY;
                    if (app_mma_get_batteryLeft() >= app_mma_get_batteryRight()) {
                        rspData[rspLen++] = app_mma_get_batteryRight();
                    } else {
                        rspData[rspLen++] = app_mma_get_batteryLeft();
                    }
                    break;

                case MMA_ATTR_TYPE_VID_AND_PID:
                    rspData[rspLen++] = MMA_ATTR_LEN_VID_AND_PID;
                    rspData[rspLen++] = MMA_ATTR_TYPE_VID_AND_PID;
                    rspData[rspLen++] = BYTE1(APP_MMA_VID);   //VID
                    rspData[rspLen++] = BYTE0(APP_MMA_VID);   //VID
                    rspData[rspLen++] = BYTE1(APP_MMA_PID);   //PID
                    rspData[rspLen++] = BYTE0(APP_MMA_PID);   //PID
                    break;

                case MMA_ATTR_TYPE_EDR_CONNECTION_ON_STAT:
                    rspData[rspLen++] = MMA_ATTR_LEN_EDR_CONNECTION_ON_STAT;
                    rspData[rspLen++] = MMA_ATTR_TYPE_EDR_CONNECTION_ON_STAT;
                    rspData[rspLen++] = app_bt_is_device_profile_connected(0);   //0:disconnect, 1:connected
                    break;

                case MMA_ATTR_TYPE_FW_RUN_TYPE:
                    rspData[rspLen++] = MMA_ATTR_LEN_FW_RUN_TYPE;
                    rspData[rspLen++] = MMA_ATTR_TYPE_FW_RUN_TYPE;
                    rspData[rspLen++] = MMA_ATTR_VALUE_FW_RUN_TYPE;     //0:normal system, 1:uboot system
                    break;

                case MMA_ATTR_TYPE_UBOOT_VERSION:
                    rspData[rspLen++] = MMA_ATTR_LEN_UBOOT_VERSION;
                    rspData[rspLen++] = MMA_ATTR_TYPE_UBOOT_VERSION;
                    rspData[rspLen++] = BYTE1(devVersion);
                    rspData[rspLen++] = BYTE0(devVersion);
                    break;

                case MMA_ATTR_TYPE_MULT_BATTERY:
                    rspData[rspLen++] = MMA_ATTR_LEN_MULT_BATTERY;
                    rspData[rspLen++] = MMA_ATTR_TYPE_MULT_BATTERY;
                    rspData[rspLen++] = app_mma_get_batteryLeft();
                    rspData[rspLen++] = app_mma_get_batteryRight();
                    rspData[rspLen++] = app_mma_get_batteryBox();
                    break;

                case MMA_ATTR_TYPE_CODEC_TYPE:
                    rspData[rspLen++] = MMA_ATTR_LEN_CODEC_TYPE;
                    rspData[rspLen++] = MMA_ATTR_TYPE_CODEC_TYPE;       //MMA_ATTR_TYPE_CODEC_TYPE
                    rspData[rspLen++] = MMA_ATTR_VALUE_CODEC_TYPE;      //0:speex(default), 1:opus  2; none
                    break;

                case MMA_ATTR_TYPE_POWER_SAVE:
                    rspData[rspLen++] = MMA_ATTR_LEN_POWER_SAVE;
                    rspData[rspLen++] = MMA_ATTR_TYPE_POWER_SAVE;       //power save mode
                    rspData[rspLen++] = MMA_ATTR_VALUE_POWER_SAVE;      //0:not support power save mode(default), 1:support
                    break;

                case MMA_ATTR_TYPE_HOTWORD:
                    rspData[rspLen++] = MMA_ATTR_LEN_HOTWORD;
                    rspData[rspLen++] = MMA_ATTR_TYPE_HOTWORD;          //hot word
                    rspData[rspLen++] = MMA_ATTR_VALUE_HOTWORD;         //0:not support hot word config(default), 1:support
                    break;

                case MMA_ATTR_TYPE_CHARSET_TYPE:
                    rspData[rspLen++] = MMA_ATTR_LEN_CHARSET_TYPE;
                    rspData[rspLen++] = MMA_ATTR_TYPE_CHARSET_TYPE;     //charset
                    rspData[rspLen++] = MMA_ATTR_VALUE_CHARSET_TYPE;    //0:UTF-8(default), 1:UTF-16, 2:Unicode, 3:GBK2312. only support UTF-8 now.
                    break;

                case MMA_ATTR_TYPE_COLOR:
                    rspData[rspLen++] = MMA_ATTR_LEN_COLOR;
                    rspData[rspLen++] = MMA_ATTR_TYPE_COLOR;            //device color
                    rspData[rspLen++] = MMA_ATTR_VALUE_COLOR;
                    break;

                default:
                    break;
            }
        }
    }

    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, rspData, rspLen, device_id);
}

void app_mma_device_reboot_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_phoneType(payLoad->param[0]);
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);

    //reset
    app_start_postponed_reset();
}

void app_mma_set_phone_info_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_phoneType(payLoad->param[0]);
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_ntf_disconn_bt_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    //disconnect bt that is connected to other

    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_set_device_info_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    // TODO: for manufacturer

    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_get_device_run_info_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }

    uint8_t rspData[80];
    uint16_t rspLen = 0;
    uint16_t ai_mtu = (uint16_t)app_ai_get_mtu(AI_SPEC_MMA);
    uint32_t devInfoMask = *(uint32_t*)payLoad->param;

    for (uint8_t i = 0; i < sizeof(devInfoMask)*8; i++) {
        if(devInfoMask & (1 << i)){
            switch (i) {
                case MMA_RUN_ATTR_TYPE_BT_MAC:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_BT_MAC;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_BT_MAC;
                    mma_get_bt_local_address(&rspData[rspLen]);
                    rspLen += GAP_BD_ADDR_LEN;
                    break;

                case MMA_RUN_ATTR_TYPE_BLE_MAC:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_BLE_MAC;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_BLE_MAC;
                    mma_get_ble_local_address(&rspData[rspLen]);
                    rspLen += GAP_BD_ADDR_LEN;
                    break;

                case MMA_RUN_ATTR_TYPE_MAX_MTU:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_MAX_MTU;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_MAX_MTU;
                    rspData[rspLen++] = BYTE1(ai_mtu);
                    rspData[rspLen++] = BYTE0(ai_mtu);
                    break;

                case MMA_RUN_ATTR_TYPE_BT_STAT:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_BT_STAT;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_BT_STAT;
                    rspData[rspLen++] = app_bt_is_device_profile_connected(0);   //0:disconnect, 1:connected
                    break;

                case MMA_RUN_ATTR_TYPE_POWER_MODE:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_POWER_MODE;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_POWER_MODE;
                    rspData[rspLen++] = MMA_RUN_ATTR_VALUE_POWER_MODE;   //0:normal mode, 1:low power mode
                    break;

                case MMA_RUN_ATTR_TYPE_VENDOR_DATA:
                    // get vendor data. vendor data is defined by vendors.
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_VENDOR_DATA;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_VENDOR_DATA;
                    // power save example
                    rspData[rspLen++] = MMA_RUN_ATTR_VALUE_VENDOR_DATA;   // vendor data type. 00:POWER_SAVE, 01:FUNCTION_KEY, 02:HOT_WORD, 03:SUP_POWER_SAVE_NEW, ...
                    break;

                case MMA_RUN_ATTR_TYPE_TWS_STATUS:
                    // get tws connect status
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_TWS_STATUS;
                    rspData[rspLen++] = MMA_RUN_ATTR_TYPE_TWS_STATUS;
                    rspData[rspLen++] = bts_tws_if_is_tws_link_connected();
                    break;

                case MMA_RUN_ATTR_TYPE_DEVICE_VIRTUAL_ADDRESS:
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_DEVICE_VIRTUAL_ADDRESS;
                    rspData[rspLen++] = i;
                    // virtual address example.
                    rspLen += 4;
                    // rspData[rspLen++] = appCfgInfo.vitualAddr.addr[NUM0];
                    // rspData[rspLen++] = appCfgInfo.vitualAddr.addr[NUM1];
                    // rspData[rspLen++] = appCfgInfo.vitualAddr.addr[NUM2];
                    // rspData[rspLen++] = appCfgInfo.vitualAddr.addr[NUM3];
                    break;

                case MMA_RUN_ATTR_TYPE_DONGLE_STATUS:
                    // dongle status
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_DONGLE_STATUS;
                    rspData[rspLen++] = i;
                    rspData[rspLen++] = 0;   // 0x00:dongle disconnected, 0x01:dongle is connecting, 0x02:dongle connected
                    break;

                case MMA_RUN_ATTR_TYPE_TYPE_GET_ANC_STATUS:
                    // ANC status
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_TYPE_GET_ANC_STATUS;
                    rspData[rspLen++] = i;
                    rspData[rspLen++] = 0; // 0x00:normal, 0x01:ANC  0x02:Passthough 03 ENC
                    break;

                case  MMA_RUN_ATTR_TYPE_DEVICE_AUTO_PLAY:
                    // DEVICE_AUTO_PLAY
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_DEVICE_AUTO_PLAY;
                    rspData[rspLen++] = i;
                    rspData[rspLen++] = 0; // 0x00:inear auto play music, 0x01:inear do not auto play music
                    break;

                case MMA_RUN_ATTR_TYPE_DEVICE_GAME_MODE:
                    //_GAME_MODE   status
                    rspData[rspLen++] = MMA_RUN_ATTR_LEN_DEVICE_GAME_MODE;
                    rspData[rspLen++] = i;
                    rspData[rspLen++] = 0;
                    break;

                default:
                    break;
            }
        }
    }

    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, rspData, rspLen, device_id);
}

void app_mma_ntf_connect_path_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_connectPath((CONNECT_PATH)payLoad->param[0]);
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_wakeup_bt_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    //exit low power

    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_set_device_config_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }

    uint16_t length = 0, configType = 0;
    uint8_t configTypeLen = 0;
    while (length < payLoad->length)
    {
        configTypeLen = payLoad->param[length];
        configType = payLoad->param[length+sizeof(configTypeLen)];
        switch (configType) {
            case MMA_CFG_TYPE_AUDIO_MODE:
                break;

            case MMA_CFG_TYPE_USER_KEYEVENT:
                break;

            case MMA_CFG_TYPE_AUTO_ANSWER:
                break;

            case MMA_CFG_TYPE_MULTIPOINT_CONNECTION:
                break;

            case MMA_CFG_TYPE_FIT_DETECTION:
                break;

            case MMA_CFG_TYPE_HEADSET_DETECTION:
                break;

            case MMA_CFG_TYPE_EQ_MODE:
                break;

            case MMA_CFG_TYPE_DEVICE_NAME:
                break;

            case MMA_CFG_TYPE_FIND_HEADSET:
                break;

            case MMA_CFG_TYPE_ANC_SWITCH:
                break;

            case MMA_CFG_TYPE_ANC_LEVEL:
                break;

            case MMA_CFG_TYPE_ANTI_LOST:
                break;

            case MMA_CFG_TYPE_SMOOTH_MODE:
                break;

            case MMA_CFG_TYPE_APP_NAME:
                break;

            case MMA_CFG_TYPE_ANTI_WIND_NOISE:
                break;
                
            default:
                AI_VOICE_TRACE(0,"[%s] can't find 0x%x config type", __func__, configType);
                break;
        }
        length += configTypeLen;
    }
    
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, NULL, 0, device_id);
}

void app_mma_get_device_config_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s]",__func__);

    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }

    uint8_t rspData[80];
    uint16_t rspLen = 0, configType = 0;
    uint8_t configTypeNum = (payLoad->length - sizeof(payLoad->opcodeSN)) / sizeof(configType);

    for (uint8_t i = 0; i < configTypeNum; i++) {
        configType = BigToLittle16(((uint16_t*)payLoad->param)[i]);
        switch (configType) {
            case MMA_CFG_TYPE_AUDIO_MODE:
                rspData[rspLen++] = MMA_CFG_LEN_AUDIO_MODE;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_USER_KEYEVENT:
                rspData[rspLen++] = MMA_CFG_LEN_USER_KEYEVENT;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                // double
                rspData[rspLen++] = MMA_USER_KEYEVENT_DOUBLE;
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                // triple
                rspData[rspLen++] = MMA_USER_KEYEVENT_TRIPLE;
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                // longpress
                rspData[rspLen++] = MMA_USER_KEYEVENT_LONGPRESS;
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_AUTO_ANSWER:
                rspData[rspLen++] = MMA_CFG_LEN_AUTO_ANSWER;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_MULTIPOINT_CONNECTION:
                rspData[rspLen++] = MMA_CFG_LEN_MULTIPOINT_CONNECTION;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_FIT_DETECTION:
                rspData[rspLen++] = MMA_CFG_LEN_FIT_DETECTION;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_HEADSET_DETECTION:
                rspData[rspLen++] = MMA_CFG_LEN_HEADSET_DETECTION;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_EQ_MODE:
                rspData[rspLen++] = MMA_CFG_LEN_EQ_MODE;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_DEVICE_NAME:
                // nameLen = strlen(deviceName);
                // rspData[rspLen++] = nameLen + sizeof(configType);
                // rspData[rspLen++] = BYTE1(configType);
                // rspData[rspLen++] = BYTE0(configType);
                // memcpy(&rspData[rspLen], deviceName, nameLen);
                // rspLen += nameLen;
                break;

            case MMA_CFG_TYPE_FIND_HEADSET:
                rspData[rspLen++] = MMA_CFG_LEN_FIND_HEADSET;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = false;
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_ANC_SWITCH:
                rspData[rspLen++] = MMA_CFG_LEN_ANC_SWITCH;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_ANC_LEVEL:
                rspData[rspLen++] = MMA_CFG_LEN_ANC_LEVEL;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] =  0;
                rspData[rspLen++] =  0;
                break;

            case MMA_CFG_TYPE_ANTI_LOST:
                rspData[rspLen++] = MMA_CFG_LEN_ANTI_LOST;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_SMOOTH_MODE:
                rspData[rspLen++] = MMA_CFG_LEN_SMOOTH_MODE;
                rspData[rspLen++] = BYTE1(configType);
                rspData[rspLen++] = BYTE0(configType);
                rspData[rspLen++] = 0;
                rspData[rspLen++] = 0;
                break;

            case MMA_CFG_TYPE_APP_NAME:
                // nameLen = strlen(appName);
                // rspData[rspLen++] = 0 + sizeof(configType);   //nameLen + sizeof(configType)
                // rspData[rspLen++] = BYTE1(configType);
                // rspData[rspLen++] = BYTE0(configType);
                // memcpy(&rspData[rspLen], appName, nameLen);
                // rspLen += nameLen;
                break;

            case MMA_CFG_TYPE_ANTI_WIND_NOISE:
                break;
                
            default:
                AI_VOICE_TRACE(0,"[%s] can't find 0x%x config type", __func__, configType);
                break;
        }
    }
    app_mma_set_opcodeSN(payLoad->opcodeSN);
    app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, rspData, rspLen, device_id);
}


CUSTOM_COMMAND_TO_ADD(MMA_OP_GET_DEV_INFO,          app_mma_get_device_info_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_DEV_REBOOT,            app_mma_device_reboot_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_SET_PHONE_INFO,        app_mma_set_phone_info_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_NOTIFY_DISCONN_EDR,    app_mma_ntf_disconn_bt_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_SET_DEV_INFO,          app_mma_set_device_info_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_GET_DEVICE_RUN_INFO,   app_mma_get_device_run_info_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_NOTIFY_CONNECT_PATH,   app_mma_ntf_connect_path_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_WAKEUP_CLASSIC_BT,     app_mma_wakeup_bt_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(AIVS_XM_OPCODE_SET_DEVICE_CONFIG,      app_mma_set_device_config_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(AIVS_XM_OPCODE_GET_DEVICE_CONFIG,      app_mma_get_device_config_handler, false, 0, NULL );



