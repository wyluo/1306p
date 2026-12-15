#ifndef __APP_MMA_STATE_ENV_H
#define __APP_MMA_STATE_ENV_H

#ifdef __cplusplus
extern "C" {
#endif

#include "plat_types.h"

#define APP_MMA_VID                (uint16_t)0x5A4D
#define APP_MMA_PID                (uint16_t)0xEA03

#define BYTE0(x)    ((uint8_t)(sizeof(x)==2? 0x00ff&(x) : 0x000000ff&(x)))
#define BYTE1(x)    ((uint8_t)(sizeof(x)==2? (0xff00&(x))>>8 : (0x0000ff00&(x))>>8))
#define BYTE2(x)    ((uint8_t)(0x00ff0000&(x))>>16)
#define BYTE3(x)    ((uint8_t)(0xff000000&(x))>>24)

typedef enum {
    BLE_CONNECT,
    SPP_CONNECT,
} CONNECT_PATH;

typedef struct {
    uint8_t batteryLevel : 7;
    uint8_t isCharger : 1;
} CHARGER_BATTERY_LEVEL;

typedef union {
    uint8_t batteryValue;
    CHARGER_BATTERY_LEVEL chargerBatteryLevel;
} BATTERY_LEVEL;

typedef struct
{
    uint16_t    devVersion;
    uint8_t     opcodeSN;
    uint8_t     appType;
    uint8_t     phoneType;      //01:xiaomi 02:iphone else:else android
    CONNECT_PATH      connectPath;
    BATTERY_LEVEL     batteryRight;
    BATTERY_LEVEL     batteryLeft;
    BATTERY_LEVEL     batteryBox;
} APP_MMA_STATE_ENV_T;



uint8_t app_mma_get_opcodeSN();
void app_mma_set_opcodeSN(uint8_t new_opcodeSN);
uint8_t app_mma_get_appType();
void app_mma_set_appType(uint8_t new_appType);
void app_mma_set_phoneType(uint8_t new_phoneType);
void app_mma_set_connectPath(CONNECT_PATH new_connectPath);
CONNECT_PATH app_mma_get_connectPath();
uint16_t app_mma_get_devVersion();
uint8_t app_mma_get_batteryRight();
void app_mma_set_batteryRight(BATTERY_LEVEL new_battery);
uint8_t app_mma_get_batteryLeft();
void app_mma_set_batteryLeft(BATTERY_LEVEL new_battery);
uint8_t app_mma_get_batteryBox();
void app_mma_set_batteryBox(BATTERY_LEVEL new_battery);


void app_mma_state_env_reset(void);


#ifdef __cplusplus
    }
#endif
#endif