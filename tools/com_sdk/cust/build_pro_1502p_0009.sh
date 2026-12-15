#!/bin/bash

COMMAND=$1
set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0009"

build_ota_copy_cmd="make T=prod_test/ota_copy -j CHIP=best1502p OTA_BIN_COMPRESSED=0 OTA_CODE_OFFSET=0x18000 SINGLE_WIRE_DOWNLOAD=0 USB_CDC_DOWNLOAD=1 DEBUG=1 FLASH_SIZE=0x800000 \
PROGRAMMER_WATCHDOG=1 ALLOW_WARNING=1 $LIB_DIR_CFG "

build_cust_cmd="make T=best1502p -j SUPPORT_SINGLE_WIRE_COM=1 SENSOR_HUB=1 LARGE_SENS_RAM=1 \
SENSORHUB_START_WHEN_MAIN_MCU_ON=1 SENS_TRC_TO_MCU=0 FREEMAN_ENABLED_STERO=1 \
DEBUG=1 APP_TRACE_RX_ENABLE=0 APP_RX_API_ENABLE=0 TRACE_BUF_SIZE=16*1024 \
BES_OTA=1 OTA_BIN_COMPRESSED=0 TOTA_v2=0 BLE=1 BLE_ONLY_ENABLED=1 BT_SERVICE_ENABLE=0 GFPS_ENABLE=0 SPOT_ENABLE=0 \
POWER_ON_OPEN_BOX_ENABLED=1 ANC_ENABLE=0 ANC_FF_ENABLED=0 ANC_FB_ENABLED=0 \
APP_ANC_TEST=0 SPEECH_TX_1MIC_NS=1 RTC_CALENDAR=1 ALLOW_WARNING=1 $LIB_DIR_CFG -j64"

if [[ "$COMMAND" == "clean" ]];
then
    $build_ota_copy_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_ota_copy_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_cust_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
else
    $build_ota_copy_cmd   ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd       ||{ echo "$LINENO command failed"; exit 1; }
fi
echo $build_ota_copy_cmd
echo $build_cust_cmd
