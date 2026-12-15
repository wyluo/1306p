#!/bin/bash
#build command "./tools/com_sdk/cust/build_pro_1307p_0002.sh"

COMMAND=$1
echo "COMMAND = "$COMMAND

CPU_TYPE="BES2710IUC"
TARGET_LIST="best1307p"

PRONAME="PRO0010"
BTNAME="(PRO0010)"
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1307p/PRO_0010"
#-------------------------------------------------------------------------------------------------------------------------
#-------------------------------------------------------------------------------------------------------------------------
# DUT_CMD="FORCE_SIGNALINGMODE=1 FORCE_NOSIGNALINGMODE=0"
# BQB_CMD="FORCE_SIGNALINGMODE=0 FORCE_NOSIGNALINGMODE=1"
# I2C_CMD="DEBUG_PORT=2 MCU_I2C_SLAVE=1 NO_SLEEP=1"
CAP_CMD="CAPSENSOR_ENABLE=1 CAPSENSOR_AT_MCU=1 CAP_CHNL_BONDING_WITH_GPIO=1 CHIP_CAPSENSOR_VER=4 CAPSENSOR_FP_MODE=1 \
CAPSENSOR_TOUCH=0 CAPSENSOR_WEAR=1 CAPSENSOR_SLIDE=0 CAPSENSOR_TRACE_DEBUG=0 CAPSENSOR_SPP_SERVER=1"
RAM_CMD="RAMCPX_SIZE=0xC000 RAMCP_SIZE=0x2C000 OS_DYNAMIC_MEM_SIZE=0x6000 \
A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 UNIFY_HEAP_ENABLED=1"
FLASH_CMD="FLASH_SIZE=0x200000"
BT_CMD="IBRT_SEARCH_UI=0 BT_DISC_ACL_AFTER_AUTH_KEY_MISSING=1 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=0"
ANC_CMD="ANC_APP=1 ANC_ENABLE=1 APP_ANC_TEST=1"
SPEECH_CMD="SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1 SPEECH_TX_DC_FILTER=1 SPEECH_RX_NS2FLOAT=1 SPEECH_RX_EQ=0"
SPEECH_TUNE_CMD="APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1"
AUDIO_CMD="HW_DAC_IIR_EQ_PROCESS=0 SPP_EQ_TUNING=1 \
AUDIO_OUTPUT_SW_GAIN=1 AUDIO_OUTPUT_SW_GAIN_BEFORE_DRC=1 USER_DAC_REDUCE_EN=1 DAC_REDUCE_DB=$DAC_REDUCE_DB"
GFPS_CMD="GFPS_ENABLE=1 SASS_ENABLE=0 SPOT_ENABLE=0 SWIFT_ENABLE=1"

#-------------------------------------------------------------------------------------------------------------------------
build_ota_cmd="make T=prod_test/ota_copy CHIP=$TARGET_LIST -j DEBUG=1 BES_OTA=1 OTA_BIN_COMPRESSED=1 FLASH_REMAP=0 \
$FLASH_CMD OTA_BOOT_SIZE=0x18000 CHIP_HAS_CP=0 SINGLE_WIRE_DOWNLOAD=1"

build_app_cmd="make T=$TARGET_LIST -j DEBUG=1 TRACE_BUF_SIZE=16*1024 TRACE_BAUD_RATE=1152000 \
$AUDIO_CMD $ANC_CMD $RAM_CMD $FLASH_CMD $SPEECH_CMD \
$BT_CMD $GFPS_CMD $CAP_CMD \
$DUT_CMD $BQB_CMD $I2C_CMD $SPEECH_TUNE_CMD \
TOTA_v2=1 BLE=1 BES_OTA=1 OTA_BIN_COMPRESSED=1"

#-------------------------------------------------------------------------------------------------------------------------
if [[ "$COMMAND" == "clean" ]];
then
    make T=$TARGET_LIST clean ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_ota_cmd $BES_LIB_DIR -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd $BES_LIB_DIR -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_app_cmd $BES_LIB_DIR lst all ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_app_cmd $BES_LIB_DIR lst all
else
    $build_ota_cmd $BES_LIB_DIR ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd $BES_LIB_DIR ||{ echo "$LINENO command failed"; exit 1; }
fi
