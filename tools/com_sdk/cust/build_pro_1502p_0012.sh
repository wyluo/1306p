#!/bin/bash
[ -z "$1" ] &&{
    echo The Chip is Null !!!

    echo USAGE:
    echo e.g :
    echo "**************    build     **************"
    echo headset lea case ./tools/com_sdk/cust/build_pro_1502p_0012.sh best1502p null headset

    exit
}

CHIPID=$1
COMMAND=$2
ROLE=$3

single_dac=0
SYS_CFG=" "
if [[ $CHIPID == "best1306p" ]];
then
    TARGET_LIST="best1306p"
    echo "1306p"
elif [[ $CHIPID == "best1502x" ]];
then
    TARGET_LIST="best1502x"
    echo "1502x"
elif [[ $CHIPID == "best1502p" ]];
then
    TARGET_LIST="best1502p"
    echo "1502p"
elif [[ $CHIPID == "best1503" ]];
then
    TARGET_LIST="best1503"
    single_dac=1
    echo "1503"
elif [[ $CHIPID == "best1503p" ]];
then
    TARGET_LIST="best1503p"
    single_dac=1
    echo "1503p"
elif [[ $CHIPID == "best1307p" ]];
then
    TARGET_LIST="best1307p"
    single_dac=1
    echo "1307p"
elif [[ $CHIPID == "best1307ph" ]];
then
    TARGET_LIST="best1307ph"
    single_dac=1
    echo "best1307ph"
elif [[ $CHIPID == "best1306" ]];
then
    TARGET_LIST="best1306"
    echo "best1306"
elif [[ $CHIPID == "best1505" ]];
then
    TARGET_LIST="best1505"
    SYS_CFG="CP_AS_SUBSYS=0 DAC_DRE_ENABLE=0 AUDIO_RESAMPLE=1 AUDIO_OUTPUT_DC_AUTO_CALIB=0 "
    echo "best1505"
fi

if [[ $CHIPID == "best1307p" ]];
then
    LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 HOST_GEN_FULL_ECDH_KEY=1 APP_BLE_BIS_DELEG_ENABLE=1 APP_BLE_BIS_SINK_ENABLE=1"
elif [[ $CHIPID == "best1307ph" ]];
then
    LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 HOST_GEN_FULL_ECDH_KEY=1 APP_BLE_BIS_DELEG_ENABLE=1 APP_BLE_BIS_SINK_ENABLE=1"
else
    LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1" #lst all
fi

set -e

################################### var define ###################################
APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=1 SINGLE_WIRE_DOWNLOAD=1"

BLE_CFG="BLE=1 GATT_OVER_BR_EDR=0 GFPS_ENABLE=0 SPOT_ENABLE=0"

AUDIO_PROCESS_CFG="A2DP_VIRTUAL_SURROUND_STEREO=1 AUDIO_DRC=1 APP_DEBUG_TOOL=TOTA" # To be added

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1"

HEADSET_CFG="POWER_ON_OPEN_BOX_ENABLED=1 FREEMAN_ENABLED_STERO=1 BLE_USB_AUDIO_IS_HEADSET_ROLE=1 BLE_AUDIO_STEREO_CHAN_OVER_CIS_CNT=1 \
BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_HEADSET IBRT=0 IBRT_UI=0"

SPEECH_1MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1" 

SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_TX_EQ=1"

SPEECH_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1" #1mic +2mic

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG="$SYS_CFG ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 "

USB_CFG="USB_AUDIO_SEND_CHAN=1 USB_AUDIO_SEND_ENABLE=0 BT_USB_AUDIO_DUAL_MODE=1 APP_USB_AUDIO_SOURCE_SUPPORT=1 \
USB_AUDIO_DYN_CFG=1 USB_AUDIO_48K=1 USB_AUDIO_44_1K=0 USB_AUDIO_16BIT=0 USB_AUDIO_24BIT=1 USB_AUDIO_32BIT=0 \
BTUSB_DUAL_MODE_SUPPORT=1 PMU_USB_PIN_CHECK=0 USB_PLUGOUT_DET=1 KEEP_SAME_LATENCY=1"

LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0012"

ANC_CFG="ANC_APP=1 ANC_ENABLE=1 ANC_ASSIST_ENABLED=0 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 TOTA_v2=1"
if [[ $CHIPID == "best1307ph" ]];
then
    ANC_CFG="$ANC_CFG OS_DYNAMIC_MEM_SIZE=0x6000"
fi

ANC_USB_CFG="USB_AUDIO_APP=1 ULTRA_LOW_POWER=1 PMU_USB_PIN_CHECK=0 OSC_26M_X4_AUD2BB=1 USB_AUDIO_DYN_CFG=0 RTOS=0" # Unused

################################### end of var define ###################################
DEFAULT_CFG="$APP_CUSTOMER_CFG $BLE_CFG $OTA_CFG $DECODE_DECODER_CFG $SYS_CFG"
if [[ $ROLE == "headset" ]];
then
    build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $HEADSET_CFG $ANC_CFG $LEA_CFG $USB_CFG $LIB_DIR_CFG -j64"
else
    build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $TWS_CFG $ANC_CFG $LEA_CFG $LIB_DIR_CFG -j64"
fi
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID BES_OTA=1 OTA_BIN_COMPRESSED=1 DEBUG=1 SINGLE_WIRE_DOWNLOAD=1 $LIB_DIR_CFG -j64"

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
