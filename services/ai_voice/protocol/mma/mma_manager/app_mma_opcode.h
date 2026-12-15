#ifndef __APP_GMA_CMD_CODE_H__
#define __APP_GMA_CMD_CODE_H__

#ifdef __cplusplus
extern "C" {
#endif
#include "stdint.h"

#define MMA_DATA_LEN_MAX    0x300
#define MMA_CMD_HEAD_LEN    0x05
#define MMA_PACKET_HEAD_LEN 0x04

extern uint32_t __custom_handler_table_start[];
extern uint32_t __custom_handler_table_end[];


/**
 * @brief status
 *
 */
typedef enum
{
    MMA_STAT_SUCCESS = 0,
    MMA_STAT_FAIL,
    MMA_STAT_UNKOWN_CMD,
    MMA_STAT_BUSY,
    MMA_STAT_NO_RESP,
    MMA_STAT_CRC_ERROR,
    MMA_STAT_ALL_DATA_CRC_ERROR,
    MMA_STAT_PARAM_ERROR,
    MMA_STAT_RESPONSE_DATA_OVER_LIMIT,
    MMA_STAT_NOT_SUPPORT,
    MMA_STAT_NOT_PARTIAL_OPERATION_FAILED,
    MMA_STAT_NOT_UNREACHABLE, 
} APP_MMA_STAT_E;

/**
 * @brief The opcode
 *
 */
typedef enum {
    /***protocol***/
    MMA_OP_DATA_TRANSFER           = 0x01, //data transfor
    MMA_OP_GET_DEV_INFO            = 0x02, //getdeviceinfor
    MMA_OP_DEV_REBOOT              = 0x03, //reboot
    MMA_OP_SET_PHONE_INFO          = 0x04, //mobilephone information
    MMA_OP_SET_PRO_MTU             = 0x05, //MTU information
    MMA_OP_NOTIFY_DISCONN_EDR      = 0x06, //APP notify device disconnect BT
    MMA_OP_F2A_EDR_STAT            = 0x07, //device notify APP BT connection status
    MMA_OP_SET_DEV_INFO            = 0x08, //APP set device information
    MMA_OP_GET_DEVICE_RUN_INFO     = 0x09, //APP get device run information
    MMA_OP_NOTIFY_CONNECT_PATH     = 0x0A, //APP notify device connect path
    MMA_OP_WAKEUP_CLASSIC_BT       = 0x0B, //APP wakeup device's BT
    MMA_OP_NOTIFY_PHONE_VIRTUAL_ADDR = 0x0C, //APP notify device phone's virtual address
    MMA_OP_NOTIFY_F2A_BT_OP        = 0x0D, //device notify APP BT operation
    MMA_OP_REPORT_DEVICE_STATUS    = 0x0E, //device report its status to app
    MMA_OP_NOTIFY_UNBOUND          = 0x0F, //APP notify device to let device un bond
    MMA_OP_NOTIFY_A2F_STATUS       = 0x10, //APP notify its status to device
    
    /***ASR/TTS/NLP***/
    MMA_OP_ASR_REQUEST             = 0x30, //device request asr
    MMA_OP_ASR_RESULT              = 0x31, //app send asr result to device
    MMA_OP_TTS_REQUEST             = 0x32, //device request tts
    MMA_OP_TTS_RESULT              = 0x33, //app send tts result to device
    MMA_OP_NLP_REQUEST             = 0x34, //device request nlp
    MMA_OP_NLP_RESULT              = 0x35, //app send nlp result to device
    
    /***extended***/
    MMA_OP_CLICK_KEY               = 0x40, //device send key status to app when the key is clicked
    MMA_OP_HEARTBEAT               = 0x41, //send heartbeat between device and app
    MMA_OP_SET_BOND_STATUS         = 0x42, //app set device bound status
    MMA_OP_GET_BOND_STATUS         = 0x43, //app get device bound status
    
    /***Protocol authentication***/
    MMA_OP_AUTH_CHECK              = 0x50, //device send key status to app when the key is clicked
    MMA_OP_AUTH_SEND_CHECK_RESULT  = 0x51, //send heartbeat between device and app

    /***speech***/
    MMA_OP_SPEECH_START            = 0xD0, //speech start
    MMA_OP_SPEECH_STOP             = 0xD1, //speech stop
    MMA_OP_SPEECH_CANCEL           = 0xD2, //speech cancel
    MMA_OP_SPEECH_LONG_HOLD        = 0xD3, //speech long hold

    /***OTA****/
    MMA_OP_OTA                     = 0xE0, //OTA
    MMA_OP_OTA_GET_INFO            = 0xE1, //get device update file information offset
    MMA_OP_OTA_IF_UPDATE           = 0xE2, //inquire device if can update
    MMA_OP_OTA_ENTER_UPDATE        = 0xE3, //enter update mode
    MMA_OP_OTA_EXIT_UPDATE         = 0xE4, //exit update mode
    MMA_OP_OTA_SEND_BLOCK          = 0xE5, //send firmware update block
    MMA_OP_OTA_GET_STATUS          = 0xE6, //get device refresh firmware status
    MMA_OP_OTA_NOTIFY_UPDATE       = 0xE7, //notify update mode

    /***vendor****/
    APP_OPCODE_VENDOR_SPEC_RESERVED     = 0xF1, //vendor specific cmd reserved for general
    AIVS_XM_OPCODE_SET_DEVICE_CONFIG    = 0xF2,
    AIVS_XM_OPCODE_GET_DEVICE_CONFIG    = 0xF3,
    AIVS_XM_OPCODE_NOTIFY_DEVICE_CONFIG = 0xF4,
} APP_MMA_OPCODE_E;

typedef enum {
    MMA_RSP,
    MMA_CMD,
} MMA_PACKET_TYPE;


typedef struct {
    uint8_t appType : 3;    // 000:XiaoAi 001:MIUI 010:XiaoAi Wear 111:adv
    uint8_t reserved : 3;
    uint8_t needRsp : 1;    // 1:need rsp
    uint8_t packetType : 1; // 1:cmd 0:rsp
    uint8_t opcode : 8;
} MMA_HEAD_T;



typedef struct {
    MMA_HEAD_T dataHead;
    uint16_t length;
    uint8_t opcodeSN;
    uint8_t param[MMA_DATA_LEN_MAX];
} __attribute__((packed)) MMA_CMD_PACKET_T;

typedef struct {
    MMA_HEAD_T dataHead;
    uint16_t length;
    APP_MMA_STAT_E status;
    uint8_t opcodeSN;
    uint8_t param[MMA_DATA_LEN_MAX];
} __attribute__((packed)) MMA_RSP_PACKET_T;

typedef struct {
    MMA_HEAD_T dataHead;
    uint16_t length;
    uint8_t param[MMA_DATA_LEN_MAX];
} __attribute__((packed)) MMA_PACKET_T;



/**
 * @brief Format of the Gma voice command handler function, called when the command is received
 *
 * @param opcode    Opcode
 * @param ptrParam  Pointer of the received parameter
 * @param paramLen  Length of the recevied parameter
 * 
 */
typedef void (*app_mma_packet_handler_t)(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen,uint8_t device_id);

/**
 * @brief Format of the Gma voice command response handler function, 
 *  called when the response to formerly sent command is received
 *
 * @param retStatus Handling return status of the command
 * @param ptrParam  Pointer of the received parameter
 * @param paramLen  Length of the recevied parameter
 * 
 */
typedef void (*app_mma_rsp_handler_t)(APP_MMA_STAT_E retStatus, uint8_t* ptrParam, uint32_t paramLen,uint8_t device_id);

/**
 * @brief Gma voice command definition data structure
 *
 */
typedef struct
{
    uint8_t                 opcode;
    app_mma_packet_handler_t   handler;             /**< handler function */
    uint16_t                isNeedResponse;         /**< true if needs the response from the peer device */
    uint16_t                timeoutWaitingRspInMs;  /**< time-out of waiting for response in milli-seconds */
    app_mma_rsp_handler_t   rspHandler;             /**< response handler function */
} APP_MMA_CMD_INSTANCE_T;


#define CUSTOM_COMMAND_TO_ADD(opcode, handler, isNeedResponse, timeoutWaitingRspInMs, rspHandler)    \
    static APP_MMA_CMD_INSTANCE_T opcode##_entry __attribute__((used, section(".custom_handler_table"))) =     \
        {(opcode), (handler), (isNeedResponse), (timeoutWaitingRspInMs), (rspHandler)};

#define CUSTOM_COMMAND_PTR_FROM_ENTRY_INDEX(index)  \
    ((APP_MMA_CMD_INSTANCE_T *)((uint32_t)__custom_handler_table_start + (index)*sizeof(APP_MMA_CMD_INSTANCE_T)))


#ifdef __cplusplus
    }
#endif


#endif // #ifndef __APP_GMA_CMD_CODE_H__

