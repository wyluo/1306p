#include "app_mma_auth.h"
#include "xiaomi_auth.h"
#include "ke_mem.h"
#include "ai_thread.h"
#include "ai_transport.h"
#include "hal_trace.h"

#define AUTH_VERSION_LEN  0x01
#define AUTH_AND_VERSION_LEN 0x11
#define AUTH_RESULT_LEN 0x02


static uint8_t mma_random_code[AUTH_AND_VERSION_LEN];

void* xm_malloc(size_t __size)
{
    void *buf = (void*)ke_malloc(__size, KE_MEM_ENV);
    return buf;
}

void xm_free(void* buf)
{
    ke_free(buf);
}

void app_mma_send_random_cmd(uint8_t device_id)
{
    mma_random_code[0] = AUTH_VERSION;
    get_random_auth_data(&mma_random_code[AUTH_VERSION_LEN]);
    app_mma_cmd_send(MMA_OP_AUTH_CHECK, true, mma_random_code, AUTH_AND_VERSION_LEN, device_id);
}

void app_mma_send_auth_result_cmd(APP_MMA_STAT_E status, uint8_t device_id)
{
    uint8_t rspData[AUTH_RESULT_LEN];
    uint8_t rspLen = 0;
    rspData[rspLen++] = AUTH_VERSION;
    rspData[rspLen++] = status;
    app_mma_cmd_send(MMA_OP_AUTH_SEND_CHECK_RESULT, true, rspData, AUTH_RESULT_LEN, device_id);
}

void app_mma_auth_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s] opcode = 0x%x paramLen = %d",__func__, opcode, paramLen);
    // AI_VOICE_DUMP8("%02x ", ptrParam, paramLen);

    if(NULL == ptrParam){
        AI_VOICE_TRACE(0,"[%s] ERR, ptrParam is NULL",__func__);
    }

    uint8_t rspData[AUTH_AND_VERSION_LEN];
    APP_MMA_STAT_E status = MMA_STAT_UNKOWN_CMD;

    switch (opcode)
    {
        case MMA_OP_AUTH_CHECK:
        {
            if(MMA_CMD == ptrParam->dataHead.packetType)
            {
                MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
                app_mma_set_opcodeSN(payLoad->opcodeSN);

                rspData[0] = AUTH_VERSION;
                // AI_VOICE_DUMP8("%02x ", &(payLoad->param[AUTH_VERSION_LEN]), AUTH_TOTAL_LENGTH);
                status = (APP_MMA_STAT_E)get_encrypted_auth_data(&(payLoad->param[AUTH_VERSION_LEN]), &rspData[AUTH_VERSION_LEN]);
                // AI_VOICE_DUMP8("%02x ", rspData, AUTH_AND_VERSION_LEN);
                app_mma_rsp_send(opcode, status, rspData, AUTH_AND_VERSION_LEN, device_id);

            }else{  //rsp
                //exit sniff

                MMA_RSP_PACKET_T *payLoad = (MMA_RSP_PACKET_T*)ptrParam;
                get_encrypted_auth_data(&mma_random_code[AUTH_VERSION_LEN], &rspData[AUTH_VERSION_LEN]);
                status = (APP_MMA_STAT_E)memcmp(&payLoad->param[AUTH_VERSION_LEN], &rspData[AUTH_VERSION_LEN], AUTH_TOTAL_LENGTH);
                // AI_VOICE_TRACE(0,"COMPARE = %d",status);
                // AI_VOICE_DUMP8("%02x ", mma_random_code, AUTH_AND_VERSION_LEN);
                // AI_VOICE_DUMP8("%02x ", payLoad->param, AUTH_AND_VERSION_LEN);
                // AI_VOICE_DUMP8("%02x ", rspData, AUTH_AND_VERSION_LEN);
                app_mma_send_auth_result_cmd(status, device_id);
            }
            break;
        }
        case MMA_OP_AUTH_SEND_CHECK_RESULT:
        {
            if(MMA_CMD == ptrParam->dataHead.packetType){
                MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
                app_mma_set_opcodeSN(payLoad->opcodeSN);

                if(payLoad->param[AUTH_VERSION_LEN] == AUTH_SUCCESS){
                    AI_VOICE_TRACE(0,"[%s] AUTH SUCCEED",__func__);
                    status = MMA_STAT_SUCCESS;
                }
                rspData[0] = AUTH_VERSION;
                app_mma_rsp_send(opcode, status, rspData, AUTH_VERSION_LEN, device_id);
                app_mma_send_random_cmd(device_id);
            }else{
                AI_VOICE_TRACE(0,"[%s] AUTH PASS",__func__);
            }

            break;
        }
        default:
            break;
    }

}



CUSTOM_COMMAND_TO_ADD(MMA_OP_AUTH_CHECK,      app_mma_auth_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_AUTH_SEND_CHECK_RESULT,      app_mma_auth_handler, false, 0, NULL );







