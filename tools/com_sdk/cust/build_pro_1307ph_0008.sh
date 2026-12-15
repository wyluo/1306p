#!/bin/bash

###############################################################################
# Build script for Party
# Usage:
# tools/com_sdk/cust/build_pro_1307ph_0008.sh
###############################################################################

COMMAND=$1

BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1307ph/PRO_0008"

PROMPT_OFFLINE_LOG="USE_TRACE_ID=0 PROMPT_IN_FLASH=0 DUMP_LOG_ENABLE=0"
RAM_CFG="RAMCP_SIZE=200*1024 RAMCPX_SIZE=36*1024 FAST_XRAM_SECTION_SIZE=2*1024"

build_ota_cmd="make T=prod_test/ota_copy -j CHIP=best1307ph BES_OTA=1 OTA_BIN_COMPRESSED=1 DEBUG=1 CHIP_HAS_CP=0 $BES_LIB_DIR"

build_app_cmd="make T=best1307ph -j AF_STREAM_ID_0_PLAYBACK_FADEOUT=0 GFPS_ENABLE=1 SWIFT_ENABLE=1 GATT_OVER_BR_EDR=1 \
A2DP_LHDCV5_ON=1 A2DP_VIRTUAL_SURROUND=1 AUDIO_LIMITER=0 AUDIO_DYNAMIC_EQ=1 HW_DAC_IIR_EQ_PROCESS=1 \
CAPSENSOR_ENABLE=1 CAPSENSOR_TOUCH=1 CAPSENSOR_WEAR=1 CAPSENSOR_SPP_SERVER=1 CAPSENSOR_FAC_CALCULATE=1 CONFIG_FRAMEWORK_CUSTOM=1 \
SPEECH_TX_2MIC_PREAF=0 SPEECH_TX_2MIC_NS8=0 SPEECH_TX_DC_FILTER=1 SPEECH_TX_3MIC_NS=1 SPEECH_TX_3MIC_PREAF=1 SPEECH_ROM_PATCH_1307P_3MIC=1 SPEECH_RX_EQ=1 SPEECH_TX_EQ=1 \
ASSIST_FB_HOWLING=1 ASSIST_FF_HOWLING=1 \
ANC_APP=1 ANC_ENABLED=1 ANC_ASSIST_ENABLED=1 VOICE_ASSIST_FF_IIR_LMS=1 USE_CMSIS_FFT_LEN_1024=1 AUDIO_ANC_FIR_HW=1 ANC_ASSIST_16BIT=1 \
VOICE_ASSIST_CUSTOM_LEAK_DETECT=1 APP_ANC_TEST=0 ANC_FB_CHECK=1 VOICE_ASSIST_FF_IIR_LMS_EXCLUDE_MUSIC=1 \
FLASH_SIZE=0x200000 BES_OTA=1 OTA_BIN_COMPRESSED=1 NORMAL_TEST_MODE_SWITCH=0 BT_MUTE_A2DP=1 BT_PAUSE_A2DP=0 \
$RAM_CFG $PROMPT_OFFLINE_LOG POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 \
ALLOW_WARNING=1 TRACE_BUF_SIZE=1*1024 $BES_LIB_DIR"



###############################################################################
# Dispatch by COMMAND 
###############################################################################
if [[ "$COMMAND" == "clean" ]]; then
    $build_ota_cmd clean || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd clean || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]]; then
    $build_ota_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "lst" ]]; then
    $build_ota_cmd lst all || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd lst all || { echo "$LINENO command failed"; exit 1; }
else
    $build_ota_cmd || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd || { echo "$LINENO command failed"; exit 1; }
fi

echo "-------------------------"
echo "   Building for Party   "
echo "-------------------------"
    echo $build_ota_cmd
    echo $build_app_cmd
