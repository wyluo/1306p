#!/bin/bash

###############################################################################
# Build script for GetMeet
# Usage:
# tools/com_sdk/cust/build_pro_1502p_0019.sh [clean|gen_lib|lst]
###############################################################################

COMMAND=$1

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0019"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=1 \
                 TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0 TOTA_v2=1"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=1"

RAM_CFG="RAMCP_SIZE=0x4B000 RAMCPX_SIZE=0xE000"

BLE_CFG="BLE=1 GATT_OVER_BR_EDR=0 GFPS_ENABLE=1 SPOT_ENABLE=1 SASS_ENABLE=0 BT_SVC_MODULE_TWS_BLE_SEAMLESS_SWITCH=1 BLE_SEEMLESS_ENABLED=1"

# FIND_CFG="FINDMY_ENABLE=1" Pending application

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1"

ALGO_CFG="A2DP_VIRTUAL_SURROUND=1 HEAD_TRACK_ENABLE=1 AUDIO_ADAPTIVE_VOLUME=1 AUDIO_BASS_ENHANCER=1 \
AUDIO_DRC=1 AUDIO_LIMITER=1 AUDIO_DYNAMIC_EQ=1 HW_DAC_IIR_EQ_PROCESS=1"

SPEECH_1MIC_CFG="SPEECH_TX_1MIC_NS=1 SPEECH_RX_COMPEXP=1 SPEECH_RX_AGC=0"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG="ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1"

ANC_CFG="ANC_APP=0 ANC_ENABLE=0 ANC_ASSIST_ENABLED=1 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0"

VAD_CFG="NN_VAD=1"

OTHER_CFG="BT_PBAP_SUPPORT=1 BT_MAP_SUPPORT=1 RTC_CALENDAR=1"

#----------------------------------------------------------------------------------------------------------
# OPUS encode/decode reference (added by patch "add opus_1003 lib")
#   Header : services/multimedia/audio/codec/opus_1003/opus_api.h
#   Source : services/multimedia/audio/codec/opus_1003/opus_api_test.cpp
#   Lib    : lib/bes/libaudiocodecopus.a
#   Note   : OPUS codec is provided as a prebuilt lib and needs no extra make macro to enable;
#            include "opus_api.h" and call the opus_api_* interfaces below.
#     - Encoder: opus_api_create_encoder / opus_api_encoder_set / opus_api_encoder_run / opus_api_destory_encoder
#     - Decoder: opus_api_create_decoder / opus_api_decoder_set / opus_api_decoder_run / opus_api_destory_decoder
#----------------------------------------------------------------------------------------------------------
################################### end of var define ###################################
build_ota_cmd="make T=prod_test/ota_copy -j64 CHIP=best1502p BES_OTA=1 OTA_BIN_COMPRESSED=1 SINGLE_WIRE_DOWNLOAD=1 \
${LIB_DIR_CFG} "

# Suspended temporarily
# build_sensorhub_cmd="make T=sensor_hub CHIP=best1502p \ 
#     VOICE_DETECTOR_EN=1 VAD_ADPT_CLOCK_FREQ=2 \
#     SENS_TRC_TO_MCU=1 \
#     $LIB_DIR_CFG -j64"

build_app_cmd="make T=best1502p \
${LIB_DIR_CFG} \
${OTA_CFG} \
${RAM_CFG} \
${BLE_CFG} \
${TWS_CFG} \
${ALGO_CFG} \
${SPEECH_1MIC_CFG} \
${DECODE_DECODER_CFG} \
${APP_CUSTOMER_CFG} \
${SYS_CFG} \
${ANC_CFG} \
${VAD_CFG} \
${OTHER_CFG} \
-j64"

###############################################################################
# Dispatch by COMMAND
###############################################################################
if [[ "$COMMAND" == "clean" ]]; then
    $build_ota_cmd clean || { echo "$LINENO command failed"; exit 1; }
    # $build_sensorhub_cmd clean || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd clean || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]]; then
    $build_ota_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
    # $build_sensorhub_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "lst" ]]; then
    $build_ota_cmd lst all || { echo "$LINENO command failed"; exit 1; }
    # $build_sensorhub_cmd lst all || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd lst all || { echo "$LINENO command failed"; exit 1; }
else
    $build_ota_cmd || { echo "$LINENO command failed"; exit 1; }
    # $build_sensorhub_cmd || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd || { echo "$LINENO command failed"; exit 1; }
fi

echo "-------------------------"
echo "   Building for GetMeet   "
echo "-------------------------"
echo $build_ota_cmd
echo $build_app_cmd
