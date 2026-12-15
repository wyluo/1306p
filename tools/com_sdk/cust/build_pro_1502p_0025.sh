#!/bin/bash

COMMAND=$1
set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0025 "

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 \
TRACE_BUF_SIZE=40*1024 AUDIO_DEBUG_CMD=0 AUDIO_LINEIN=1 TOTA_v2=1 "

OTA_CFG="BES_OTA=1 OTA_CODE_OFFSET=0x18000 OTA_BIN_COMPRESSED=1 "

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 "

LEA_CFG="BLE=1 GATT_OVER_BR_EDR=1 BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 "

SPEECH_1MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1 SPEECH_RX_NS2FLOAT=1 SPEECH_RX_EQ=1"

IOS_API_CFG="IOS_IAP2_BLUETOOTH=1"

AUDIO_PROCESS_CFG="AUDIO_SECTION_ENABLE=1 APP_DEBUG_TOOL=TOTA A2DP_VIRTUAL_SURROUND=1 \
                 SW_IIR_EQ_PROCESS=0 HW_DAC_IIR_EQ_PROCESS=1 AUDIO_DYNAMIC_EQ=0 AUDIO_DRC=0 HW_DAC_DRC=1 AUDIO_LIMITER=0 HW_DAC_IIR_LIMITER=1 \
                AUDIO_BASS_ENHANCER=1"

SYS_CFG="A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 A2DP_LDAC_ON=1 "
##############################################################################

build_ota_copy_cmd="make T=prod_test/ota_copy -j CHIP=best1502p OTA_BIN_COMPRESSED=1 OTA_CODE_OFFSET=0x18000 SINGLE_WIRE_DOWNLOAD=1 FREEMAN_OTA_ENABLED=1 USB_CDC_DOWNLOAD=1 DEBUG=1 PROGRAMMER_WATCHDOG=1 \
${LIB_DIR_CFG} "

build_cust_cmd="make T=best1502p \
${LIB_DIR_CFG} \
${APP_CUSTOMER_CFG} \
${OTA_CFG} \
${TWS_CFG} \
${LEA_CFG} \
${SPEECH_1MIC_CFG} \
${IOS_API_CFG} \
${AUDIO_PROCESS_CFG} \
${SYS_CFG}\
-j64"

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
    $build_ota_copy_cmd ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd ||{ echo "$LINENO command failed"; exit 1; }
fi
echo $build_ota_copy_cmd
echo $build_cust_cmd