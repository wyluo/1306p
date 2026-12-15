#!/bin/bash

COMMAND=$1
set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0004"

GEN_LIB="GEN_LIB=1"

BASIC_BT_CFG=" \
IBRT=0 IBRT_UI=0 BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_SPEAKER \
FREEMAN_ENABLED_STERO=1 BLE=1 BLE_AUDIO_ENABLED=1 GATT_OVER_BR_EDR=1 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=1 \
LEA_ENABLE=1 GAF_CONVERSATIONAL_STREAM_PROCESS_ENABLE=1 IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 AUDIO_OUTPUT_ROUTE_SELECT=1 AUDIO_BT_TRACE_ENABLE=1 \
BLE_AUDIO_24BIT=0 AUDIO_PLAYBACK_24BIT=0 PLAYBACK_FORCE_48K=1 A2DP_EQ_24BIT=0 BT_SVC_MODULE_LEA_BC_SRC_ENABLED=1 APP_BLE_BIS_SRC_ENABLE=1 \
USB_AS_DONGLE=1 BLE_USB_AUDIO_SUPPORT=1 BT_SVC_LEA_BC_SRC_INPUT_USB=1 AUDIO_LINEIN=1 "

USB_CFG="USB_AUDIO_SEND_CHAN=1 USB_AUDIO_SEND_ENABLE=0 BT_USB_AUDIO_DUAL_MODE=1 APP_USB_AUDIO_SOURCE_SUPPORT=1 \
USB_AUDIO_DYN_CFG=1 USB_AUDIO_48K=1 USB_AUDIO_44_1K=0 USB_AUDIO_16BIT=0 USB_AUDIO_24BIT=1 USB_AUDIO_32BIT=0 \
BTUSB_DUAL_MODE_SUPPORT=1 PMU_USB_PIN_CHECK=0 USB_PLUGOUT_DET=1 KEEP_SAME_LATENCY=1"

GFPS_CFG="GFPS_ENABLE=1"

BES_OTA_CFG="BES_OTA=1 TEST_OVER_THE_AIR_v2=1 TOTA_v2=1"

DEBUG_CFG="APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG=0"

build_ota_copy_cmd="make T=prod_test/ota_copy DEBUG=0 -j8 OTA_BIN_COMPRESSED=1 CHIP=best1502p SINGLE_WIRE_DOWNLOAD=1 \
${LIB_DIR_CFG} \
"

build_cust_cmd="make T=best1502p \
${LIB_DIR_CFG} \
${BASIC_BT_CFG} \
${USB_CFG} \
${GFPS_CFG} \
${DEBUG_CFG} \
${BES_OTA_CFG} \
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

echo ""
echo "ota_cmd : "
echo $build_ota_copy_cmd
echo ""
echo "app_cmd : "
echo $build_cust_cmd 