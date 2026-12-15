#include "app_mma_ota.h"
#include "ke_mem.h"
#include "ai_thread.h"
#include "ai_transport.h"
#include "hal_trace.h"
#include "ota_common.h"
#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
#include "app_ibrt_ota_cmd.h"
#include "bts_core_if.h"
#endif
#include "norflash_api.h"


#define ENTER_OTA_UPDATE        0x03
#define MMA_OTA_INFO_HEAD_LEN   0x100

typedef struct {
    uint16_t    imageVid;
    uint16_t    imagePid;
    uint16_t    imageVersion;
    uint32_t    imageSize;
    uint32_t    imageCrc;
}  __attribute__((packed)) IMAGE_INFO_T;

typedef struct 
{
    /// pointer of common OTA env
    OTA_COMMON_ENV_T *common;
    uint32_t curFlashOffset;
    uint16_t recivedLenMax;

} MMAOTA_ENV_T;


static MMAOTA_ENV_T mmaOtaEnv;


#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
/**
 * @brief MMA specific relay needed check.
 *
 * @return true         relay is needed
 * @return false        relay is not needed
 */
static OTA_RELAY_STATE_E _relay_needed(void)
{
    OTA_RELAY_STATE_E ret = OTA_RELAY_OK;

    if (OTA_USER_MI == mmaOtaEnv.common->currentUser)
    {
        if (OTA_DEVICE_APP == mmaOtaEnv.common->deviceId)
        {
            if (!bts_tws_if_is_tws_link_connected())
            {
                AI_VOICE_TRACE(0,"not relay, reason: tws_disconnected");
                ret = OTA_RELAY_ERROR;
            }
        }
    }
    else
    {
        AI_VOICE_TRACE(0,"invalid user");
        ret = OTA_RELAY_ERROR;
    }

    return ret;
}

/**
 * @brief Peer command received handler for GSound OTA
 *
 * @param cmdType       received command type
 * @param data          pointer of received data
 * @param length        length of received data
 * @return OTA_STATUS_E Excution result of handling received peer command
 */
static OTA_STATUS_E _peer_cmd_recevied_handler(OTA_COMMAND_E cmdType,
                                               const uint8_t *data,
                                               uint16_t length)
{
    OTA_DATA_PARAM_T dataCmd;
    void *cmdInfo = (void *) data;
    uint16_t cmdLen = length;
    OTA_STATUS_E status = OTA_STATUS_OK;

    switch (cmdType)
    {
        /// convert the data command into low layer expected format
        case OTA_COMMAND_DATA:
            dataCmd.offset = mmaOtaEnv.common->newImageProgramOffset;
            dataCmd.data = data;
            dataCmd.len = length;
            dataCmd.customizeLen = 0;
            dataCmd.customize = NULL;
            cmdInfo = (void *)&dataCmd;
            cmdLen = sizeof(dataCmd);
            break;

        default:
            break;
    }

    // pass the parameter to ota_common layer to handle
    status = ota_common_command_received_handler(cmdType,
                                                 cmdInfo,
                                                 cmdLen);

    return status;
}
#endif


/**
 * @brief MMA specific handlings on OTA_BEGIN command received.
 *
 * must in type of @see OTA_CMD_HANDLER_T
 * this function will be registored to ota_common layer to hanle MMA specific
 * features
 *
 * @param cmd           pointer of info related with OTA_BEGIN command
 * @param len           length of info related with OTA_BEGIN command
 * @return OTA_STATUS_E status of OTA_BEGIN command execution
 */
static OTA_STATUS_E _begin(const void *cmd, uint16_t len)
{
    OTA_STATUS_E status = OTA_STATUS_OK;

    /// enable the sanity check
    if (OTA_DEVICE_APP == mmaOtaEnv.common->deviceId)
    {
        ota_common_enable_sanity_check(true);
    }
    else
    {
        ota_common_enable_sanity_check(false);
    }

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    OTA_RELAY_STATE_E state = OTA_RELAY_OK;

    if (BT_IBRT_MASTER == bts_core_get_ui_role())
    {
        state = ota_common_relay_data_to_peer(OTA_COMMAND_BEGIN, (const uint8_t *)cmd, len);

        if (OTA_RELAY_OK == state)
        {
            status = ota_common_receive_peer_rsp();
        }
        else if (OTA_RELAY_ERROR == state)
        {
            status = OTA_STATUS_ERROR;
        }
    }
#endif

    return status;
}

/**
 * @brief MMA specific handlings on OTA_DATA command received.
 *
 * must in type of @see OTA_CMD_HANDLER_T
 * this function will be registored to ota_common layer to hanle MMA specific
 * features
 *
 * @param cmd           pointer of info related with OTA_DATA command
 * @param len           length of info related with OTA_DATA command
 * @return OTA_STATUS_E status of OTA_DATA command execution
 */
static OTA_STATUS_E _data(const void *cmd, uint16_t len)
{
    OTA_STATUS_E status = OTA_STATUS_OK;
    OTA_RELAY_STATE_E state = OTA_RELAY_OK;

    OTA_DATA_PARAM_T *p = (OTA_DATA_PARAM_T *)cmd;
    const uint8_t *data = (const uint8_t *)p->data;
    uint16_t length = p->len;

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    if (BT_IBRT_MASTER == bts_core_get_ui_role())
    {
        state = ota_common_relay_data_to_peer(OTA_COMMAND_DATA, data, length);
#endif

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
        if (OTA_STATUS_OK == status &&
            OTA_RELAY_OK == state)
        {
            status = ota_common_receive_peer_rsp();
        }
#endif

        if (OTA_RELAY_OK == state ||
            OTA_RELAY_NO_NEED == state)
        {
            /// write data info flash
            status = ota_common_fw_data_write(data, length);
        }
        else
        {
            AI_VOICE_TRACE(0,"relay data failed");
        }

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    }
    else //!< slave
    {
        /// write data info flash
        status = ota_common_fw_data_write(data, length);
    }
#endif

    return status;
}


/**
 * @brief MMA specific handlings on OTA_APPLY command received.
 *
 * must in type of @see OTA_CMD_HANDLER_T
 * this function will be registored to ota_common layer to hanle MMA specific
 * features
 *
 * @param cmd           pointer of info related with OTA_APPLY command
 * @param len           length of info related with OTA_APPLY command
 * @return OTA_STATUS_E status of OTA_APPLY command execution
 */
static OTA_STATUS_E _apply(const void *cmd, uint16_t len)
{
    OTA_STATUS_E status = OTA_STATUS_OK;

    POSSIBLY_UNUSED OTA_APPLY_PARAM_T *p = (OTA_APPLY_PARAM_T *)cmd;

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    OTA_RELAY_STATE_E state = OTA_RELAY_OK;

    if (BT_IBRT_MASTER == bts_core_get_ui_role())
    {
        state = ota_common_relay_data_to_peer(OTA_COMMAND_APPLY, (const uint8_t *)cmd, len);

        if (OTA_RELAY_OK == state)
        {
            status = ota_common_receive_peer_rsp();
        }
    }
#endif

    if (OTA_STATUS_OK == status)
    {
        if (OTA_DEVICE_APP == mmaOtaEnv.common->deviceId)
        {
            if (p->applyNow)
            {
                ota_common_apply_current_fw_dont_reset();
            }
            else
            {
                AI_VOICE_TRACE(0,"will not apply");
            }
        }
    }

    return status;
}

/**
 * @brief MMA specific handlings on OTA_ABORT command received.
 *
 * must in type of @see OTA_CMD_HANDLER_T
 * this function will be registored to ota_common layer to hanle MMA specific
 * features
 *
 * @param cmd           pointer of info related with OTA_ABORT command
 * @param len           length of info related with OTA_ABORT command
 * @return OTA_STATUS_E status of OTA_ABORT command execution
 */
static OTA_STATUS_E _abort(const void *cmd, uint16_t len)
{
    OTA_STATUS_E status = OTA_STATUS_OK;

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    OTA_RELAY_STATE_E state = OTA_RELAY_OK;

    if (BT_IBRT_MASTER == bts_core_get_ui_role())
    {
        state = ota_common_relay_data_to_peer(OTA_COMMAND_ABORT, (const uint8_t *)cmd, len);

        if (OTA_RELAY_OK == state)
        {
            status = ota_common_receive_peer_rsp();
        }
    }
#endif

    return status;
}



/**
 * @brief MMA OTA init handler.
 *
 * This function is used to initialize the MMA OTA context, should be called
 * everytime OTA_BEGIN command is received.
 *
 */
static void _init_handler(void *beginParam)
{
    OTA_BEGIN_PARAM_T *pBegin = (OTA_BEGIN_PARAM_T *)beginParam;

    memset(&mmaOtaEnv, 0, sizeof(mmaOtaEnv));
    mmaOtaEnv.common = ota_common_get_env();

    if (OTA_DEVICE_APP == pBegin->device)
    {
        norflash_api_get_base_addr(NORFLASH_API_MODULE_ID_OTA, &pBegin->flashOffset);
        pBegin->flashOffset -= OTA_FLASH_LOGIC_ADDR;
        pBegin->startOffset = 0;
    }

    /// registor the customized OTA command handler
    ota_common_registor_command_handler(OTA_COMMAND_BEGIN, (void *)_begin);
    ota_common_registor_command_handler(OTA_COMMAND_DATA, (void *)_data);
    ota_common_registor_command_handler(OTA_COMMAND_APPLY, (void *)_apply);
    ota_common_registor_command_handler(OTA_COMMAND_ABORT, (void *)_abort);

#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
    /// registor the peer cmd received handler for data relay
    ota_common_registor_peer_cmd_received_handler((void*)_peer_cmd_recevied_handler);

    /// registor the customized relay needed check handler
    ota_common_registor_relay_needed_handler((void *)_relay_needed);
#endif
}



void app_mma_ota_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen, uint8_t device_id)
{
    AI_VOICE_TRACE(0,"[%s] opcode 0x%x",__func__, opcode);
    MMA_CMD_PACKET_T *payLoad = (MMA_CMD_PACKET_T*)ptrParam;
    if (NULL == payLoad->param)
    {
        AI_VOICE_TRACE(0,"[%s] param err",__func__);
        return;
    }
    app_mma_set_opcodeSN(payLoad->opcodeSN);

    switch (opcode)
    {
        case MMA_OP_OTA_GET_INFO:
        {
            MMA_OTA_INFO_RSP_T rspData;
            rspData.imageInfoOffset = 0x0;
            rspData.imageInfoLen = BigToLittle16(sizeof(IMAGE_INFO_T));
            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, (uint8_t*)&rspData, sizeof(rspData), device_id);
            break;
        }
        case MMA_OP_OTA_IF_UPDATE:
        {
#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
            if (BT_IBRT_SLAVE == bts_core_get_ui_role()){
                return;
            }
#endif
            OTA_BEGIN_PARAM_T otaBeginParam;
            
            if(mmaOtaEnv.common == NULL){
                IMAGE_INFO_T *imageInfo = (IMAGE_INFO_T*)payLoad->param;
                otaBeginParam.imageSize = BigToLittle32(imageInfo->imageSize);
                otaBeginParam.path = app_mma_get_connectPath()==SPP_CONNECT? OTA_PATH_BT:OTA_PATH_BLE;
                
                // set OTA user to XIAOMI
                otaBeginParam.user = OTA_USER_MI;

                // set device ID info
                otaBeginParam.device = OTA_DEVICE_APP;

                /// initializing the OTA context
                _init_handler((void *)&otaBeginParam);

                /// registor the OTA initializor for peer initializing the OTA
                /// context, will not be usful for non-relay system
                otaBeginParam.initializer = (CUSTOM_INITIALIZER_T)_init_handler;

                memcpy(otaBeginParam.version, &imageInfo->imageVersion, sizeof(imageInfo->imageVersion));
                AI_VOICE_TRACE(0,"[%s] size 0x%x  version 0x%x",__func__, otaBeginParam.imageSize, imageInfo->imageVersion);
                ota_common_command_received_handler(OTA_COMMAND_BEGIN,
                                                    (void *)&otaBeginParam,
                                                    sizeof(OTA_BEGIN_PARAM_T));
            }

            uint8_t rspData = ENTER_OTA_UPDATE;  //allow ota
            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, &rspData, 1, device_id);
            break;
        }
        case MMA_OP_OTA_ENTER_UPDATE:
        {
            MMA_OTA_OFFSET_RSP_T rspData;
            rspData.otaFail = false;
            rspData.imageBlockOffset = BigToLittle32(MMA_OTA_INFO_HEAD_LEN);
            mmaOtaEnv.recivedLenMax = app_ai_get_mtu(AI_SPEC_MMA)- MMA_CMD_HEAD_LEN - 10;
            AI_VOICE_TRACE(0,"recivedLenMax:%d",mmaOtaEnv.recivedLenMax);

            rspData.imageBlockLen = BigToLittle16(mmaOtaEnv.recivedLenMax);
            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, (uint8_t*)&rspData, sizeof(rspData), device_id);
            break;
        }
        case MMA_OP_OTA_EXIT_UPDATE:
        {
            OTA_STATUS_E status = OTA_STATUS_ERROR;
            OTA_ABORT_PARAM_T otaAbortParam;
            status = ota_common_command_received_handler(OTA_COMMAND_ABORT,
                                                        (void *)&otaAbortParam,
                                                        sizeof(OTA_ABORT_PARAM_T));
            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, (uint8_t*)&status, 1, device_id);
            break;
        } 
        case MMA_OP_OTA_SEND_BLOCK:
        {
#if defined(IBRT) && !defined(FREEMAN_ENABLED_STERO)
            if (BT_IBRT_SLAVE == bts_core_get_ui_role()){
                return;
            }
#endif
            OTA_STATUS_E status = OTA_STATUS_ERROR;
            MMA_OTA_OFFSET_RSP_T rspData;

            OTA_DATA_PARAM_T otaDataParam;

            // set data pointer
            otaDataParam.data = payLoad->param;

            // set data length
            otaDataParam.len = payLoad->length - sizeof(payLoad->opcodeSN);

            // pass the parameter to ota_common layer to handle
            status = ota_common_command_received_handler(OTA_COMMAND_DATA,
                                                        (void *)&otaDataParam,
                                                        sizeof(OTA_DATA_PARAM_T));
            // rsp
            rspData.otaFail = false;
            
            if(OTA_STATUS_OK == status){
                mmaOtaEnv.curFlashOffset += otaDataParam.len;
            }

            if(mmaOtaEnv.common->totalImageSize == mmaOtaEnv.curFlashOffset){
                rspData.imageBlockOffset = 0;
            }else{
                rspData.imageBlockOffset = BigToLittle32(mmaOtaEnv.curFlashOffset+MMA_OTA_INFO_HEAD_LEN);
            }
            AI_VOICE_TRACE(0,"RECIVE:%d",mmaOtaEnv.curFlashOffset);

            if(mmaOtaEnv.common->totalImageSize-mmaOtaEnv.curFlashOffset >= mmaOtaEnv.recivedLenMax){
                rspData.imageBlockLen = BigToLittle16(mmaOtaEnv.recivedLenMax);
            }else{
                rspData.imageBlockLen = BigToLittle16(mmaOtaEnv.common->totalImageSize-mmaOtaEnv.curFlashOffset);
            }
            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, (uint8_t*)&rspData, sizeof(rspData), device_id);
            break;
        }
        case MMA_OP_OTA_GET_STATUS:
        {
            OTA_STATUS_E status = OTA_STATUS_ERROR;
            OTA_APPLY_PARAM_T otaApplyParam;
            otaApplyParam.applyNow = true;

            // pass the parameter to ota_common layer to handle
            status = ota_common_command_received_handler(OTA_COMMAND_APPLY,
                                                        (void *)&otaApplyParam,
                                                        sizeof(OTA_APPLY_PARAM_T));

            app_mma_rsp_send(opcode, MMA_STAT_SUCCESS, (uint8_t*)&status, 1, device_id);
            break;
        }
        default:
            break;
    }

}



CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_GET_INFO,      app_mma_ota_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_IF_UPDATE,     app_mma_ota_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_ENTER_UPDATE,  app_mma_ota_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_EXIT_UPDATE,   app_mma_ota_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_SEND_BLOCK,    app_mma_ota_handler, false, 0, NULL );
CUSTOM_COMMAND_TO_ADD(MMA_OP_OTA_GET_STATUS,    app_mma_ota_handler, false, 0, NULL );







