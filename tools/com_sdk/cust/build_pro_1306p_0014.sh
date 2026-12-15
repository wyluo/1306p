#!/bin/bash
COMMAND=$1

TARGET_LIST="best1306p"
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1306p/PRO_0014"
set -e

################################### var define ###################################
APP_CUSTOMER_CFG=(IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0
                  'TRACE_BUF_SIZE=4*1024' USE_TRACE_ID=0 RAMCPX_SIZE=0xD000 RAMCP_SIZE=0x4B000 OS_DYNAMIC_MEM_SIZE=0x6000)


BLE_CFG=(BLE=1 TOTA_v2=1 GATT_OVER_BR_EDR=0 GFPS_ENABLE=0 SPOT_ENABLE=0)

OTA_CFG=(BES_OTA=1 OTA_BIN_COMPRESSED=1 SINGLE_WIRE_DOWNLOAD=1)

TWS_CFG=(POWER_ON_ENTER_TWS_PAIRING_ENABLED=1)

CAPSENSOR_CFG=(CAPSENSOR_ENABLE=1 CAPSENSOR_SPP_SERVER=1 CAPSENSOR_WEAR_USE_ONE_PAD=1 CAPSENSOR_WEAR=0 CAPSENSOR_TOUCH=1 CAPSENSOR_SLIDE=0 CAPSENSOR_TRACE_DEBUG=0)

AUDIO_CFG=(AUDIO_DRC=1 AUDIO_LIMITER=1 HW_DAC_IIR_EQ_PROCESS=1)

AUDIO_TEST_CMD=(SPP_EQ_TUNING=1 APP_DEBUG_TOOL=TOTA)

DECODE_DECODER_CFG=(A2DP_AAC_ON=1 A2DP_LHDCV5_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0)

SYS_CFG=(ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1)

# I2C_CMD="DEBUG_PORT=2 MCU_I2C_SLAVE=1 NO_SLEEP=1"

################################### end of var define ###################################
build_app_cmd=(make T="$TARGET_LIST" "${APP_CUSTOMER_CFG[@]}" "${BLE_CFG[@]}" "${OTA_CFG[@]}" "${DECODE_DECODER_CFG[@]}" "${SYS_CFG[@]}" "${CAPSENSOR_CFG[@]}" "${TWS_CFG[@]}" "${AUDIO_CFG[@]}" "${AUDIO_TEST_CMD[@]}" "$BES_LIB_DIR" -j64)
build_ota_cmd=(make T=prod_test/ota_copy CHIP=best1306p BES_OTA=1 OTA_BIN_COMPRESSED=1 SINGLE_WIRE_DOWNLOAD=1 DEBUG=1 "$BES_LIB_DIR" -j64)

if [[ "$COMMAND" == "clean" ]];
then
    rm -rf out/*
elif [[ "$COMMAND" == "gen_lib" ]];
then
    "${build_app_cmd[@]}" GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    "${build_ota_cmd[@]}" GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    "${build_app_cmd[@]}" lst all ||{ echo "$LINENO command failed"; exit 1; }
    echo "${build_app_cmd[@]}" lst all
else
    "${build_ota_cmd[@]}" ||{ echo "$LINENO command failed"; exit 1; }
    "${build_app_cmd[@]}" ||{ echo "$LINENO command failed"; exit 1; }
    echo "${build_ota_cmd[@]}"
    echo "${build_app_cmd[@]}"
fi
