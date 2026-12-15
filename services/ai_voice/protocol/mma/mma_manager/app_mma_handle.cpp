#include <stdio.h>
#include "cmsis.h"
#include "cmsis_os.h"
#include "string.h"
#include "hal_trace.h"
#include "cqueue.h"
#include "crc32_c.h"
#include "gap.h"
#include "voice_compression.h"
#include "app_audio.h"
#include "app_status_ind.h"
#include "apps.h"
#include "app_bt_func.h"
#include "bluetooth_ble_api.h"
#include "app_key.h"
#include "app_ai_if_thirdparty.h"
#include "ai_transport.h"
#include "ai_manager.h"
#include "ai_control.h"
#include "ai_spp.h"
#include "ai_thread.h"
#include "app_ai_ble.h"
#include "app_ai_voice.h"
#include "app_mma_handle.h"
#include "app_mma_bt.h"
#include "app_mma_ble.h"
#include "app_mma_auth.h"
#include "app_ai_tws.h"
#include "app_bt_media_manager.h"
#include "besbt.h"


//ADV
#define GAPM_ADV_AD_TYPE_MANU_SPECIFIC_LENGTH   (0x1B)
#define MMA_ADV_VENDOR_SIG                      (0x038F)
#define MMA_ADV_DATA_LENGTH                     (0x16)
#define MMA_ADV_DATA_FAST_CONNECT               (0x01)
#define MMA_ADV_MAJOR_ID                        (0x06)
#define MMA_ADV_MINOR_ID                        (0x00) 

//SCAN RSP
#define MMA_SCAN_RSP_LENGTH           0x0D
#define MMA_SCAN_RSP_VENDOR_INFO      0xFF
#define MMA_SCAN_RSP_VALUE_LENGTH     0x08
#define MMA_SCAN_RSP_VALUE_TYPE       0x03
#define MMA_SCAN_RSP_VALUE_VERSION    0x02


#define MMA_LEAD_CODE_LEN              3
#define MMA_END_CODE_LEN               1

static uint8_t mma_lead_code[MMA_LEAD_CODE_LEN] = {0xFE, 0xDC, 0xBA};
static uint8_t mma_end_code[MMA_END_CODE_LEN] = {0xEF};


static APP_MMA_CMD_INSTANCE_T* app_mma_cmd_handler_get_entry_pointer_from_opcode(APP_MMA_OPCODE_E opcode)
{
    AI_VOICE_TRACE(0,"mma count:%d", ((uint32_t)__custom_handler_table_end-(uint32_t)__custom_handler_table_start)/sizeof(APP_MMA_CMD_INSTANCE_T));

    for (uint32_t index = 0;
        index < ((uint32_t)__custom_handler_table_end-(uint32_t)__custom_handler_table_start)/sizeof(APP_MMA_CMD_INSTANCE_T);index++) {
        if (CUSTOM_COMMAND_PTR_FROM_ENTRY_INDEX(index)->opcode == opcode) {
            return CUSTOM_COMMAND_PTR_FROM_ENTRY_INDEX(index);
        }
    }

    return NULL;
}


static uint32_t app_mma_start_advertising(void *param1, uint32_t param2, uint8_t param3)
{
    BLE_ADV_PARAM_T *advInfo = (BLE_ADV_PARAM_T*)param1;
    MMA_ADV_DATA *advData = (MMA_ADV_DATA*)advInfo->advData;
    MMA_SCAN_RSP_DATA *scanRspData = (MMA_SCAN_RSP_DATA*)advInfo->scanRspData;
    AI_VOICE_TRACE(1, "%s", __func__);

    if (app_ai_dont_have_mobile_connect(AI_SPEC_MMA))
    {
        AI_VOICE_TRACE(1, "%s no mobile connect", __func__);
    }
    else if (!app_ai_connect_mobile_has_ios(AI_SPEC_MMA))
    {
        AI_VOICE_TRACE(1, "%s no ios connect", __func__);
    }else{
        return 0;
    }

    // adv
    advInfo->advDataLen = sizeof(MMA_ADV_DATA);
    advData->adTypeFlagLength = GAPM_ADV_AD_TYPE_FLAGS_INFO_LENGTH;
    advData->adTypeFlag = GAP_AD_TYPE_FLAGS;
    advData->adTypeFlagValue = GAP_SIMUL_BR_EDR_LE_HOST_BIT|GAP_SIMUL_BR_EDR_LE_CONTROLLER_BIT|GAP_LE_GEN_DISCOVERABLE_FLG_BIT;
    advData->adTypeManuLength = GAPM_ADV_AD_TYPE_MANU_SPECIFIC_LENGTH;
    advData->adTypeManu = GAP_AD_TYPE_MANU_SPECIFIC_DATA;
    advData->companyID = MMA_ADV_VENDOR_SIG;
    advData->dataLength = MMA_ADV_DATA_LENGTH;
    advData->type = MMA_ADV_DATA_FAST_CONNECT;
    advData->majorID = MMA_ADV_MAJOR_ID;
    advData->lrStatus.isRight = true;
    advData->lrStatus.minorID = MMA_ADV_MINOR_ID;
    advData->twsStatus.twsState.reserved = false;
    advData->twsStatus.twsState.chargercaseIsOpen = true;
    advData->twsStatus.twsState.bt3IsConnected = false;
    advData->twsStatus.twsState.bt3IsDiscoverable = false;
    advData->twsStatus.twsState.macIsEncryption = false;
    advData->twsStatus.twsState.earburdsIsOuOfCase = false;
    advData->twsStatus.twsState.twsIsConnected = true;
    advData->twsStatus.twsState.twsIsConnecting = false;
    advData->leftEarburdsBattery.batteryValue = app_mma_get_batteryLeft();
    advData->rightEarburdsBattery.batteryValue = app_mma_get_batteryRight();
    advData->chargercaseBattery.batteryValue = app_mma_get_batteryBox();
    mma_get_bt_local_address(advData->leftAddr);
    mma_get_bt_local_address(advData->rightAddr);

    // scan respon
    advInfo->scanRspDataLen = sizeof(MMA_SCAN_RSP_DATA);
    scanRspData->rspdataLength = MMA_SCAN_RSP_LENGTH;
    scanRspData->vendorInfo = MMA_SCAN_RSP_VENDOR_INFO;
    scanRspData->valueLength = MMA_SCAN_RSP_VALUE_LENGTH;
    scanRspData->type = MMA_SCAN_RSP_VALUE_TYPE;
    scanRspData->version = MMA_SCAN_RSP_VALUE_VERSION;
    scanRspData->VID = BigToLittle16(APP_MMA_VID); // switch
    scanRspData->productID = BigToLittle16(APP_MMA_PID); // switch
    scanRspData->status.passageWayIsConnected = false;

    return 1;
}

void app_mma_voice_connected(void *param1, uint32_t param2, uint32_t param3)
{
    bt_bdaddr_t *btaddr = (bt_bdaddr_t *)param1;
    AI_TRANS_TYPE_E ai_trans_type = (AI_TRANS_TYPE_E)param2;
    uint8_t dest_id = (uint8_t)param3;
    AI_VOICE_TRACE(2,"%s connect_type %d",__func__, ai_trans_type);

    if (app_ai_is_in_tws_mode(0))
    {
        if (app_ai_tws_link_connected() && (app_ai_tws_get_local_role() != APP_AI_TWS_MASTER))
        {
            AI_VOICE_TRACE(2,"%s role %d isn't MASTER", __func__, app_ai_tws_get_local_role());
            if(ai_trans_type == AI_TRANSPORT_SPP){
                app_ai_connect_handle(ai_trans_type, AI_SPEC_MMA, dest_id, btaddr->address);

                ai_data_transport_init(app_ai_spp_send, AI_SPEC_MMA, ai_trans_type);
                ai_cmd_transport_init(app_ai_spp_send, AI_SPEC_MMA, ai_trans_type);
                app_ai_set_mtu(TX_SPP_MTU_SIZE, AI_SPEC_MMA);
                app_ai_set_data_trans_size(320, AI_SPEC_MMA);
                app_mma_set_connectPath(SPP_CONNECT);
            }
            return;
        }
    }

    if (ai_trans_type == AI_TRANSPORT_BLE && !app_ai_connect_mobile_has_ios(AI_SPEC_MMA))
    {
        AI_VOICE_TRACE(1,"%s no mobile connected or is ANDROID", __func__);
        return;
    }

    app_ai_connect_handle(ai_trans_type, AI_SPEC_MMA, dest_id, btaddr->address);

    if(ai_trans_type == AI_TRANSPORT_SPP){
        ai_data_transport_init(app_ai_spp_send, AI_SPEC_MMA, ai_trans_type);
        ai_cmd_transport_init(app_ai_spp_send, AI_SPEC_MMA, ai_trans_type);
        app_ai_set_mtu(TX_SPP_MTU_SIZE, AI_SPEC_MMA);
        app_ai_set_data_trans_size(320, AI_SPEC_MMA);
        app_mma_set_connectPath(SPP_CONNECT);
    }
#ifdef __AI_VOICE_BLE_ENABLE__
    else if(ai_trans_type == AI_TRANSPORT_BLE){
        ai_data_transport_init(app_mma_send_via_notification, AI_SPEC_MMA, ai_trans_type);
        ai_cmd_transport_init(app_mma_send_via_notification, AI_SPEC_MMA, ai_trans_type);
        app_ai_set_data_trans_size(160, AI_SPEC_MMA);
        app_mma_set_connectPath(BLE_CONNECT);
    }
#endif

}

void app_mma_voice_disconnected(void *param1, uint32_t param2, uint32_t param3)
{
    AI_VOICE_TRACE(1,"%s", __func__);
    ai_transport_fifo_clean();
    app_ai_disconnect_handle((AI_TRANS_TYPE_E)param2, AI_SPEC_MMA);
}

void app_mma_config_mtu(void *param1, uint32_t param2, uint8_t param3)  
{
    AI_VOICE_TRACE(3, "%s %d, %d", __func__, param2, param3);
    app_ai_set_mtu(param2, AI_SPEC_MMA);
}

uint32_t app_mma_handle_init(void *param1, uint32_t param2, uint8_t param3)
{
    AI_VOICE_TRACE(1,"enter %s", __func__);
    app_mma_state_env_reset();
    return 0;
}

void app_mma_parse_cmd(void *param1, uint32_t param2, uint8_t param3)
{
    uint8_t dataBuf[MMA_DATA_LEN_MAX] = {0};
    uint8_t *index;
    uint16_t dataLen = 0;
    uint32_t i_lock = 0;

    i_lock = int_lock(); 
    if (PeekCQueueToBuf(&ai_rev_buf_queue, dataBuf, param2))
    {
        int_unlock(i_lock);
        AI_VOICE_TRACE(3,"%s line:%d DeCQueue error len %d", __func__, __LINE__, param2);
        return;
    }
    int_unlock(i_lock);
    AI_VOICE_TRACE(1,"%s len %d ,device_id=%d,  ai_rev_buf_queue is:", __func__, param2,param3);
    AI_VOICE_DUMP8("%02x ", dataBuf, param2>20?20:param2);

    while(dataLen < (uint16_t)param2)
    {
        index = &dataBuf[dataLen];
        MMA_PACKET_T *pPayload = (MMA_PACKET_T*)&index[MMA_LEAD_CODE_LEN];
        pPayload->length = BigToLittle16(pPayload->length);
        AI_VOICE_TRACE(6,"%s data line:%d pPayload->length %d,mma_cmd 0x%02x %d %d %d", __func__, __LINE__, pPayload->length, pPayload->dataHead.opcode,
            pPayload->dataHead.appType,
            pPayload->dataHead.needRsp,
            pPayload->dataHead.packetType);

        if(memcmp(mma_lead_code, index, MMA_LEAD_CODE_LEN) || memcmp(mma_end_code, &index[MMA_LEAD_CODE_LEN+pPayload->length+MMA_PACKET_HEAD_LEN], MMA_END_CODE_LEN)){
            AI_VOICE_TRACE(0,"[%s] ERR MMA PACKET, CONTINUE...", __func__);
            dataLen++;
            continue;
        }

        app_mma_set_appType(pPayload->dataHead.appType);

        APP_MMA_CMD_INSTANCE_T* pInstance =
            app_mma_cmd_handler_get_entry_pointer_from_opcode((APP_MMA_OPCODE_E)(pPayload->dataHead.opcode));

        if(NULL != pInstance)
        {
            pInstance->handler((APP_MMA_OPCODE_E)(pPayload->dataHead.opcode), pPayload, pPayload->length+MMA_PACKET_HEAD_LEN, param3);
        }
        else
        {
            AI_VOICE_TRACE(3,"%s line:%d Wrong mma_cmd 0x%02x", __func__, __LINE__, pPayload->dataHead.opcode);
        }
        dataLen +=  (MMA_LEAD_CODE_LEN + pPayload->length + MMA_PACKET_HEAD_LEN + MMA_END_CODE_LEN);
    }

    i_lock = int_lock(); 
    DeCQueue(&ai_rev_buf_queue, NULL, LengthOfCQueue(&ai_rev_buf_queue));
    int_unlock(i_lock);
    return;

}


uint32_t app_mma_rcv_cmd(void *param1, uint32_t param2, uint8_t param3)
{
    AI_VOICE_TRACE(2,"%s len=%d device_id=%d",__func__, param2,param3);
    AI_VOICE_DUMP8("%02x ", param1, param2);
    uint32_t i_lock = 0;

    osTimerStop(app_ai_rev_queue_reset_timeout_timer_id);
    i_lock = int_lock(); 
    if (EnCQueue(&ai_rev_buf_queue, (CQItemType *)param1, param2) == CQ_ERR)
    {
        ASSERT(false, "%s avail of queue %d cmd len %d", __func__, AvailableOfCQueue(&ai_rev_buf_queue), param2);
    }
    int_unlock(i_lock);

    ai_mailbox_put(SIGN_AI_CMD_COME, param2, AI_SPEC_MMA, param3);

    return 0;
}

uint32_t app_mma_cmd_send(APP_MMA_OPCODE_E opcode, bool needRsp, uint8_t* ptrParam, uint16_t paramLen,uint8_t device_id)
{
    static uint8_t rspData[128];
    static uint16_t rspLen;

    AI_VOICE_TRACE(0,"[%s] opcode = 0x%x paramLen = %d",__func__, opcode, paramLen);
    AI_VOICE_DUMP8("%02x ", ptrParam, paramLen);

    rspLen = MMA_LEAD_CODE_LEN + (sizeof(MMA_CMD_PACKET_T)-MMA_DATA_LEN_MAX+paramLen) + MMA_END_CODE_LEN;
    *(uint16_t*)rspData = rspLen;
    memcpy(&rspData[AI_CMD_CODE_SIZE], mma_lead_code, MMA_LEAD_CODE_LEN);
    
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)&rspData[AI_CMD_CODE_SIZE+MMA_LEAD_CODE_LEN];
    payLoad->dataHead.packetType = MMA_CMD;
    payLoad->dataHead.needRsp = needRsp;
    payLoad->dataHead.appType = app_mma_get_appType();
    payLoad->opcodeSN = app_mma_get_opcodeSN();

    payLoad->dataHead.opcode = opcode;

    payLoad->length = paramLen + sizeof(payLoad->opcodeSN);
    payLoad->length = BigToLittle16(payLoad->length);
    
    memcpy(payLoad->param, ptrParam, paramLen);
    memcpy(&rspData[rspLen+AI_CMD_CODE_SIZE-MMA_END_CODE_LEN], mma_end_code, MMA_END_CODE_LEN);

    AI_VOICE_TRACE(2,"%s len=%d device_id=%d",__func__,  rspLen+AI_CMD_CODE_SIZE, device_id);
    AI_VOICE_DUMP8("%02x ", rspData, rspLen+AI_CMD_CODE_SIZE);

    ai_transport_cmd_put(rspData, rspLen+AI_CMD_CODE_SIZE);
    ai_mailbox_put(SIGN_AI_TRANSPORT, rspLen, AI_SPEC_MMA, device_id);
    return  1;
}


uint32_t app_mma_rsp_send(APP_MMA_OPCODE_E opcode, APP_MMA_STAT_E status, uint8_t* ptrParam, uint16_t paramLen,uint8_t device_id)
{
    static uint8_t rspData[128];
    static uint16_t rspLen;

    AI_VOICE_TRACE(0,"[%s] opcode = 0x%x paramLen = %d",__func__, opcode, paramLen);
    AI_VOICE_DUMP8("%02x ", ptrParam, paramLen);


    rspLen = MMA_LEAD_CODE_LEN + (sizeof(MMA_RSP_PACKET_T)-MMA_DATA_LEN_MAX+paramLen) + MMA_END_CODE_LEN;
    *(uint16_t*)rspData = rspLen;
    memcpy(&rspData[AI_CMD_CODE_SIZE], mma_lead_code, MMA_LEAD_CODE_LEN);
    
    MMA_RSP_PACKET_T *payLoad = (MMA_RSP_PACKET_T*)&rspData[AI_CMD_CODE_SIZE+MMA_LEAD_CODE_LEN];
    payLoad->dataHead.packetType = MMA_RSP;
    payLoad->dataHead.needRsp = false;
    payLoad->dataHead.appType = app_mma_get_appType();
    payLoad->status = status;
    payLoad->opcodeSN = app_mma_get_opcodeSN();

    payLoad->dataHead.opcode = opcode;

    payLoad->length = paramLen + sizeof(payLoad->status) + sizeof(payLoad->opcodeSN);
    payLoad->length = BigToLittle16(payLoad->length);
    
    memcpy(payLoad->param, ptrParam, paramLen);
    memcpy(&rspData[rspLen+AI_CMD_CODE_SIZE-MMA_END_CODE_LEN], mma_end_code, MMA_END_CODE_LEN);

    AI_VOICE_TRACE(2,"%s len=%d device_id=%d",__func__,  rspLen+AI_CMD_CODE_SIZE, device_id);
    AI_VOICE_DUMP8("%02x ", rspData, rspLen+AI_CMD_CODE_SIZE);

    ai_transport_cmd_put(rspData, rspLen+AI_CMD_CODE_SIZE);
    ai_mailbox_put(SIGN_AI_TRANSPORT, rspLen, AI_SPEC_MMA, device_id);
    return  1;
}

void mma_get_bt_local_address(uint8_t* bt_addr)
{
    uint8_t tmp[GAP_BD_ADDR_LEN] = {0};
    memcpy(tmp, bt_get_local_address(), GAP_BD_ADDR_LEN);
    for(uint8_t i=0; i<6; i++){
        bt_addr[i] = tmp[GAP_BD_ADDR_LEN-i-1];
    }
}

void mma_get_ble_local_address(uint8_t* ble_addr)
{
    uint8_t tmp[GAP_BD_ADDR_LEN] = {0};
    memcpy(tmp, bt_get_ble_local_address(), GAP_BD_ADDR_LEN);
    for(uint8_t i=0; i<6; i++){
        ble_addr[i] = tmp[GAP_BD_ADDR_LEN-i-1];
    }
}


/// MMA handlers function definition
const struct ai_func_handler mma_handler_function_list[] =
{
    {API_HANDLE_INIT,           (ai_handler_func_t)app_mma_handle_init},
    {API_START_ADV,             (ai_handler_func_t)app_mma_start_advertising},
    {CALLBACK_CMD_RECEIVE,      (ai_handler_func_t)app_mma_rcv_cmd},
    {CALLBACK_DATA_RECEIVE,     (ai_handler_func_t)NULL},
    {CALLBACK_DATA_PARSE,       (ai_handler_func_t)app_mma_parse_cmd},
    {CALLBACK_AI_CONNECT,       (ai_handler_func_t)app_mma_voice_connected},
    {CALLBACK_AI_DISCONNECT,    (ai_handler_func_t)app_mma_voice_disconnected},
    {CALLBACK_UPDATE_MTU,       (ai_handler_func_t)app_mma_config_mtu},
};

const struct ai_handler_func_table mma_handler_function_table =
    {&mma_handler_function_list[0], (sizeof(mma_handler_function_list)/sizeof(struct ai_func_handler))};

AI_HANDLER_FUNCTION_TABLE_TO_ADD(AI_SPEC_MMA, &mma_handler_function_table)


