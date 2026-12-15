#!/bin/bash
[ -z "$1" ] &&{
    echo The Chip is Null !!!
    exit
}

CHIPID=$1
COMMAND=$2

single_dac=0

if [[ $CHIPID == "best1502p" ]];
then
    TARGET_LIST="best1502p"
    echo "1502p"
fi

set -e

################################### var define ###################################
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1502p/PRO_0008"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0 "

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=0"

BLE_CFG="BLE=1 GATT_OVER_BR_EDR=0"

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1"

LEA_CMD="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 HOST_GEN_FULL_ECDH_KEY=1 APP_BLE_BIS_DELEG_ENABLE=1 APP_BLE_BIS_SINK_ENABLE=1 BLE_PERIPHERAL_ONLY=0"

USB_CMD="USB_AUDIO_UAC2=1 USB_HIGH_SPEED=1"

SPEECH_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1"

# SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_EQ=0"

# SPEECH_3MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_EQ=1 SPEECH_TX_3MIC_NS=1"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG="ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1"

################################### end of var define ###################################

DEFAULT_CFG="$APP_CUSTOMER_CFG $BLE_CFG $OTA_CFG $DECODE_DECODER_CFG $SYS_CFG"
build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_CFG $TWS_CFG $USB_CMD $BES_LIB_DIR $LEA_CMD-j64"
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID $BES_LIB_DIR OTA_BIN_COMPRESSED=0 DEBUG=0 -j64"

if [[ "$COMMAND" == "clean" ]];
then
    rm -rf out/*
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_ota_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd $ANC_CFG GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_app_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_app_cmd lst all
else
    $build_ota_cmd ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_ota_cmd
    echo $build_app_cmd
fi
