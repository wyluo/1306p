#!/bin/bash

###############################################################################
# Build script for PRO_1307p_0005
# Usage:
#   ./build_pro_1307p_0005.sh [clean|gen_lib|lst]
###############################################################################

COMMAND=$1

TARGET_LIST="best1307p"
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1307p/PRO_0008"

# 基础 OTA 编译命令
build_ota_cmd="make T=prod_test/ota_copy CHIP=$TARGET_LIST -j DEBUG=1 BES_OTA=1 OTA_BIN_COMPRESSED=1 FLASH_REMAP=0 \
FLASH_SIZE=0x200000 OTA_BOOT_SIZE=0x18000 CHIP_HAS_CP=0 SINGLE_WIRE_DOWNLOAD=1 $BES_LIB_DIR"

echo "|***********************************************|"
echo "|                start build app                |"
echo "|***********************************************|"
build_app_cmd="make T=$TARGET_LIST -j64 DEBUG=1 \
A2DP_VIRTUAL_SURROUND=0 AUDIO_LIMITER=1 AUDIO_DRC=1 A2DP_LDAC_ON=0 EQ_SET_CUSTOMER_EN=1 \
CAPSENSOR_ENABLE=1 CAPSENSOR_AT_MCU=1 CAP_CHNL_BONDING_WITH_GPIO=1 CHIP_CAPSENSOR_VER=4 CAPSENSOR_FP_MODE=1 \
CAPSENSOR_TOUCH=1 CAPSENSOR_WEAR=0 CAPSENSOR_SLIDE=0 CAPSENSOR_TRACE_DEBUG=0 CAPSENSOR_SPP_SERVER=1 \
A2DP_CP_ACCEL=0 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 UNIFY_HEAP_ENABLED=1 \
BESUI_APP_EN=1 TOTA_v2=1 BLE=1 \
BES_OTA=1 TRACE_BUF_SIZE=4*1024 RAMCPX_SIZE=0xC000 RAMCP_SIZE=0x2C000 OS_DYNAMIC_MEM_SIZE=0x6000 FLASH_SIZE=0x200000 \
BES_TWSPRO_EN=1 BESUI_TWS_EN=1 \
ANC_APP=0 ANC_ENABLE=0 APP_ANC_TEST=0 SPP_EQ_TUNING=1 \
BTLE_NAME_FIXED_EN=0 BTLENAME_USE_SCANRSP_EN=0 BLE_ADDR_SET_LR_SAME_EN=1 \
USER_SPEECH_DUMP_EN=0 CRASH_FAST_RST_EN=0 PAIRMODE_AUTO_POWEROFF_EN=1 \
USER_BURN_ADDR_PAIR_EN=1 EVB_DEMO_EN=1 \
BESUI_NTC_EN=1 BESUI_TOUCH_POWERON_EN=1 \
BATTERY_SWITCH_ROLE_EN=1 \
SOFTWARE_VERSION_INFO=1 BESUI_PARAM_FILE=param_twspro.h PARAM_CAP_CH=CAP_CH1 \
BESUI_PROJECT_ID=PRO0005 BESUI_BT_NAME=PRO0005 BESUI_BLE_NAME=PRO0005_BLE \
BESUI_TOUCH_KEYDOWN_TH=-18000 BESUI_TOUCH_KEYUP_TH=-12000 \
PARAM_NTC_CH=HAL_GPADC_CHAN_3 \
BESUI_FMD_MANU_NAME=bestechnic BESUI_FMD_MODEL_NAME=bestechnic BESUI_FMD_DEV_TYPE=0x96 \
BESUI_PRECHG_CURRENT=CHARGER_CHARGE_PRECHARGE_CURRENT_20MA \
BESUI_CC_CURRENT=CHARGER_CHARGE_CONSTANT_CURRENT_80MA \
BESUI_STOP_CURRENT=CHARGER_CHARGE_STOP_CURRENT_6MA \
BESUI_CV_VOLT=CHARGER_CHARGE_CONSTANT_VOLTAGE_4450MV \
BESUI_RECHG_VOLT=CHARGER_CHARGE_RECHARGE_VOLTAGE_200MV \
PARAM_ENC_MIC_CH=AUD_CHANNEL_MAP_CH0 \
BESUI_ANC_COEF_LIST_NUM=1 BESUI_ANC_FF_MIC_CH_L=AUD_CHANNEL_MAP_CH0 \
BESUI_ANC_FB_MIC_CH_L=AUD_CHANNEL_MAP_CH1 BESUI_ANC_TALK_MIC_CH_L=AUD_CHANNEL_MAP_CH0 \
$BES_LIB_DIR"

if [[ "$COMMAND" == "clean" ]]; then
    make T=$TARGET_LIST clean ||{ echo "$LINENO command failed"; exit 1; }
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
echo "   Building for 0005     "
echo "-------------------------"
echo $build_ota_cmd
echo $build_app_cmd
