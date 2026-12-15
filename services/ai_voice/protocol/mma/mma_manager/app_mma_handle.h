
#ifndef __APP_MMA_HANDLE_H__
#define __APP_MMA_HANDLE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "plat_types.h"
#include "app_mma_opcode.h"
#include "app_mma_state_env.h"

#define BigToLittle16(A)    ((((uint16_t)(A) & 0xff00) >> 8) |\
                             (((uint16_t)(A) & 0x00ff) << 8))

#define BigToLittle32(A)    ((((uint32_t)(A) & 0xff000000) >> 24) |\
                             (((uint32_t)(A) & 0x000000ff) << 24) |\
                             (((uint32_t)(A) & 0x00ff0000) >> 8)  |\
                             (((uint32_t)(A) & 0x0000ff00) << 8))

typedef struct {
    uint8_t isRight : 1;
    uint8_t minorID : 3;
    uint8_t leftIsDiscoverable : 1;
    uint8_t rightIsDiscoverable : 1;
    uint8_t leftIsConnectable : 1;
    uint8_t rightIsConnectable : 1;
} LR_STATUS;

typedef struct {
    uint8_t reserved : 1;
    uint8_t chargercaseIsOpen : 1;
    uint8_t bt3IsConnected : 1;
    uint8_t bt3IsDiscoverable : 1;
    uint8_t macIsEncryption : 1;
    uint8_t earburdsIsOuOfCase : 1;
    uint8_t twsIsConnected : 1;
    uint8_t twsIsConnecting : 1;
} TWS_STATUS;

typedef union {
    uint8_t twsStateU8;
    TWS_STATUS twsState;
} TWS_STATUS_UNION;


typedef struct {
    uint8_t adTypeFlagLength;
    uint8_t adTypeFlag;
    uint8_t adTypeFlagValue;
    uint8_t adTypeManuLength;
    uint8_t adTypeManu;
    uint16_t companyID;
    uint8_t dataLength;
    uint8_t type;
    uint8_t majorID;
    LR_STATUS lrStatus;
    TWS_STATUS_UNION twsStatus;
    BATTERY_LEVEL leftEarburdsBattery;
    BATTERY_LEVEL rightEarburdsBattery;
    BATTERY_LEVEL chargercaseBattery;
    uint8_t mobileAddrLap[3];
    uint8_t rightAddr[6];
    uint8_t advTimes;
    uint8_t leftAddr[6];
} __attribute__((packed)) MMA_ADV_DATA;

typedef struct {
    uint8_t reserved : 3;
    uint8_t type : 4;
    uint8_t passageWayIsConnected : 1;
} RSP_TYPE;

typedef struct {
    uint8_t rspdataLength;
    uint8_t vendorInfo;
    uint16_t VID;
    uint8_t valueLength;
    uint8_t type;
    uint8_t version;
    uint16_t productID;
    uint8_t virtualAddr[4];
    RSP_TYPE status;
} __attribute__((packed)) MMA_SCAN_RSP_DATA;


/// Table of mma handlers function
extern const struct ai_handler_func_table mma_handler_function_table;

uint8_t app_mma_get_opcodeSN();
void app_mma_set_opcodeSN(uint8_t new_opcodeSN);

int32_t app_mma_event_notify(uint32_t msgID,uint32_t msgPtr, uint32_t param0, uint32_t param1);
void app_mma_manual_disconnect(uint8_t deviceID);
uint32_t app_mma_cmd_send(APP_MMA_OPCODE_E opcode, bool needRsp, uint8_t* ptrParam, uint16_t paramLen,uint8_t device_id);
uint32_t app_mma_rsp_send(APP_MMA_OPCODE_E opcode, APP_MMA_STAT_E status, uint8_t* ptrParam, uint16_t paramLen,uint8_t device_id);
void mma_get_bt_local_address(uint8_t* bt_addr);
void mma_get_ble_local_address(uint8_t* ble_addr);

#ifdef __cplusplus
}
#endif
#endif
