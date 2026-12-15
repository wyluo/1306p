#!/bin/bash
[ -z "$1" ] &&{
    echo The Chip is Null !!!
    exit
}


CHIPID=$1
COMMAND=$2

if [[ $CHIPID == "best1502p" ]];
then
    TARGET_LIST="best1502p"
    echo "1502p"
fi

set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0021"

BASIC_BT_CFG="BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_EARBUDS POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 \
              BT_PAUSE_A2DP=1 BT_MUTE_A2DP=0 HFP_SUPPORT_LC3_SWB=0 ENHANCED_TWS_UI_ENABLED=1"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

AI_RECORDING_CFG="SMART_VOICE=1 IS_CTKD_OVER_BR_EDR_ENABLED=1 CTKD_ENABLE=1 DUAL_MIC_RECORDING=1 \
                  RECORDING_USE_OPUS=1 OPUS_SUPPORT=1 AI_VOICE_TRACE_ENABLE=1 TOTA_v2=1"

IOS_IAP2_CFG="IOS_IAP2_BLUETOOTH=1"

SPEECH_1MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1"

GFPS_CFG="BLE=1 GFPS_ENABLE=1 GATT_OVER_BR_EDR=1 SPOT_ENABLE=1"

AUDIO_PROCESS_CFG="AUDIO_SECTION_ENABLE=1 APP_DEBUG_TOOL=TOTA"

ANC_CFG="ANC_APP=1 ANC_ENABLE=1"

ALGO_CFG="A2DP_VIRTUAL_SURROUND=1 HEAD_TRACK_ENABLE=1"

TRACE_CFG="DEBUG=1 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=1 \
           TRACE_BUF_SIZE=40*1024 USE_TRACE_ID=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=1"

SYS_CFG="ALLOW_WARNING=0 A2DP_CP_ACCEL=0 SCO_CP_ACCEL=0 CHIP_HAS_CP=1"

################################### end of var define #############################
DEFAULT_CFG="$BASIC_BT_CFG $DECODE_DECODER_CFG $AUDIO_PROCESS_CFG $ANC_CFG $SPEECH_1MIC_CFG \
             $IOS_IAP2_CFG $GFPS_CFG $TRACE_CFG $OTA_CFG $SYS_CFG"

build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $LIB_DIR_CFG $ALGO_CFG $AI_RECORDING_CFG -j64"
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
