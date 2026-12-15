#!/bin/bash
#build command "./tools/com_sdk/cust/build_pro_1306p_0017.sh"

COMMAND=$1
echo "COMMAND = "$COMMAND

TARGET_LIST="best1306p"
CHIPID="best1306p"
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1306p/PRO_0017"
################################### var define ###################################
LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 HOST_GEN_FULL_ECDH_KEY=1 APP_BLE_BIS_DELEG_ENABLE=1 APP_BLE_BIS_SINK_ENABLE=1 BLE_PERIPHERAL_ONLY=0"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=40*1024 USE_TRACE_ID=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=0"

BLE_CFG="BLE=1"

HEADSET_CFG="POWER_ON_OPEN_BOX_ENABLED=1 FREEMAN_ENABLED_STERO=1 BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_HEADSET IBRT=0 IBRT_UI=0"

SPEECH_1MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG="ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 "

################################### end of var define ###################################
DEFAULT_CFG="$APP_CUSTOMER_CFG $SPEECH_1MIC_CFG $BLE_CFG $OTA_CFG $DECODE_DECODER_CFG $SYS_CFG"

build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $LIB_DIR_CFG $LEA_CFG $HEADSET_CFG -j64"
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID $OTA_CFG DEBUG=1 $LIB_DIR_CFG -j64"

if [[ "$COMMAND" == "clean" ]];
then
    rm -rf out/*
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_app_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_ota_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_app_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_app_cmd lst all
else
    $build_app_cmd ||{ echo "$LINENO command failed"; exit 1; }
    $build_ota_cmd ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_app_cmd
    echo $build_ota_cmd
fi
