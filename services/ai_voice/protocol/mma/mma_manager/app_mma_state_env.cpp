#include "app_mma_state_env.h"

#define DEVICE_VERSION  (uint16_t)0x1014
static APP_MMA_STATE_ENV_T app_mma_state_env;

void app_mma_state_env_reset(void)
{
    app_mma_state_env.devVersion = DEVICE_VERSION;
    app_mma_state_env.batteryBox.batteryValue = 100;
    app_mma_state_env.batteryLeft.batteryValue = 100;
    app_mma_state_env.batteryRight.batteryValue = 100;
}

uint8_t app_mma_get_opcodeSN()
{
    return app_mma_state_env.opcodeSN;
}

void app_mma_set_opcodeSN(uint8_t new_opcodeSN)
{
    app_mma_state_env.opcodeSN = new_opcodeSN;
}

uint8_t app_mma_get_appType()
{
    return app_mma_state_env.appType;
}

void app_mma_set_appType(uint8_t new_appType)
{
    app_mma_state_env.appType = new_appType;
}

void app_mma_set_phoneType(uint8_t new_phoneType)
{
    app_mma_state_env.phoneType = new_phoneType;
}

void app_mma_set_connectPath(CONNECT_PATH new_connectPath)
{
    app_mma_state_env.connectPath = new_connectPath;
}

CONNECT_PATH app_mma_get_connectPath()
{
    return app_mma_state_env.connectPath;
}

uint8_t app_mma_get_batteryRight()
{
    return (uint8_t)app_mma_state_env.batteryRight.batteryValue;
}

void app_mma_set_batteryRight(BATTERY_LEVEL new_battery)
{
    app_mma_state_env.batteryRight = new_battery;
}

uint8_t app_mma_get_batteryLeft()
{
    return (uint8_t)app_mma_state_env.batteryLeft.batteryValue;
}

void app_mma_set_batteryLeft(BATTERY_LEVEL new_battery)
{
    app_mma_state_env.batteryLeft = new_battery;
}

uint8_t app_mma_get_batteryBox()
{
    return (uint8_t)app_mma_state_env.batteryBox.batteryValue;
}

void app_mma_set_batteryBox(BATTERY_LEVEL new_battery)
{
    app_mma_state_env.batteryBox = new_battery;
}

uint16_t app_mma_get_devVersion()
{
    return app_mma_state_env.devVersion;
}






