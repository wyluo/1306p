#!/bin/bash

CHIPID="best1307ph"
COMMAND=$1

TARGET_LIST="best1307ph"
echo "best1307ph"


set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1307ph/PRO_0011"

BLE_CFG="BLE=1 TOTA_v2=1 TOTA_FACTORY_USED=1"

TRACE_CFG="DEBUG=1 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=40*1024"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0"

BASIC_BT_CFG="BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_EARBUDS POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 \
              BT_PAUSE_A2DP=1 BT_MUTE_A2DP=0 HFP_SUPPORT_LC3_SWB=0 ENHANCED_TWS_UI_ENABLED=1"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=1 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_TX_EQ=0"

ANC_CMD="ANC_APP=1 ANC_ENABLE=1 APP_ANC_TEST=1 OS_DYNAMIC_MEM_SIZE=0x6000 AUDIO_SECTION_ENABLE=1"

FLASH_CMD="FLASH_SIZE=0x200000 USE_TRACE_ID=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=1 "

RAM_CFG="RAMCPX_SIZE=20*1024 RAMCP_SIZE=196*1024"

SYS_CFG="ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1"

################################### end of var define #############################
DEFAULT_CFG="$RAM_CFG $BASIC_BT_CFG $DECODE_DECODER_CFG $TRACE_CFG $BLE_CFG $SPEECH_2MIC_CFG $APP_CUSTOMER_CFG $OTA_CFG $ANC_CMD $SYS_CFG"

build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $FLASH_CMD $LIB_DIR_CFG -j64"
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID $FLASH_CMD $OTA_CFG CHIP_HAS_CP=0 DEBUG=1 $LIB_DIR_CFG -j64"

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
