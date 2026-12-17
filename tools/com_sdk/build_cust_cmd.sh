#!/bin/bash
[ -z "$1" ] &&{
    echo The Chip is Null !!!
    exit
}

CHIPID=$1
COMMAND=$2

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
    LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1"
fi

set -e

################################### var define ###################################
APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=0"

BLE_CFG="BLE=1 GATT_OVER_BR_EDR=0 GFPS_ENABLE=0 SPOT_ENABLE=0 SASS_ENABLE=0 BT_SVC_MODULE_TWS_BLE_SEAMLESS_SWITCH=0 BLE_SEEMLESS_ENABLED=0 "

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1"

HEADSET_CFG="POWER_ON_OPEN_BOX_ENABLED=1 FREEMAN_ENABLED_STERO=1 BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_HEADSET IBRT=0 IBRT_UI=0"

SPEECH_1MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1"

SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_TX_EQ=1"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG="$SYS_CFG ALLOW_WARNING=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 "

ANC_CFG="ANC_APP=1 ANC_ENABLE=1 ANC_ASSIST_ENABLED=0 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 TOTA_v2=1"
if [[ $CHIPID == "best1307ph" ]];
then
    ANC_CFG="$ANC_CFG OS_DYNAMIC_MEM_SIZE=0x6000"
fi

ANC_USB_CFG="USB_AUDIO_APP=1 ULTRA_LOW_POWER=1 PMU_USB_PIN_CHECK=0 OSC_26M_X4_AUD2BB=1 USB_AUDIO_DYN_CFG=0 RTOS=0"

# [USER_PROGRAM] M50xNC (best1502p): USB-powered wired headphone, TWS off, USB audio on.
# Plug in USB to boot: BTUSB_AUDIO_MODE skips BT and enters USB audio (apps/main/apps.cpp, app_init).
# UAC1 (default): full speed, 48k/16bit, links against the existing lib/bes/best1502p/libusbdev_ble_anc.a.
# UAC2 (USB_AUDIO_UAC2_BUILD=1 bash build_best1502p.sh): spec rows 13-18, high speed + UAC2 + dynamic sample rate.
#   It needs lib/bes/best1502p/libusbdev_dyn_uac2_ble_anc.a from BES; until then the link fails.
#   88.2k has no USB_AUDIO_88_2K option in the SDK; BES has to add it to the lib and to uaud_cfg_flags.mk.
# [USER_PROGRAM] USB_ISO=1 is required: it compiles hal_usb.c with -DUSB_ISO (RX FIFO sized for iso packets,
#   even/odd frame set before each iso transfer). common.mk only sets it for BT_USB_AUDIO_DUAL_MODE, not BTUSB_AUDIO_MODE.
#   Without it the board receives no USB OUT audio packets (silent playback) and sends IN packets at
#   half rate (mic "send: Error" + RESET CODEC every ~0.3 s).
USB_AUDIO_UAC1_CFG="BTUSB_AUDIO_MODE=1 USB_AUDIO_APP=1 USB_ISO=1"
USB_AUDIO_UAC2_CFG="BTUSB_AUDIO_MODE=1 USB_AUDIO_APP=1 USB_ISO=1 USB_HIGH_SPEED=1 USB_AUDIO_UAC2=1 USB_AUDIO_DYN_CFG=1 \
                    USB_AUDIO_16K=0 USB_AUDIO_352_8K=0 USB_AUDIO_16BIT=1 USB_AUDIO_24BIT=1 USB_AUDIO_32BIT=1"
if [[ "$USB_AUDIO_UAC2_BUILD" == "1" ]];
then
    USB_AUDIO_CFG="$USB_AUDIO_UAC2_CFG"
else
    USB_AUDIO_CFG="$USB_AUDIO_UAC1_CFG"
fi

################################### end of var define ###################################
DEFAULT_CFG="$APP_CUSTOMER_CFG $BLE_CFG $OTA_CFG $DECODE_DECODER_CFG $SYS_CFG"
build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $TWS_CFG $ANC_CFG -j64"
if [[ $CHIPID == "best1502p" ]];
then
    # [USER_PROGRAM] best1502p: HEADSET_CFG (IBRT=0) instead of TWS_CFG, plus USB audio
    build_app_cmd="make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $HEADSET_CFG $ANC_CFG $USB_AUDIO_CFG -j64"
fi
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID OTA_BIN_COMPRESSED=0 DEBUG=0 -j64"

if [[ "$COMMAND" == "clean" ]];
then
    rm -rf out/*
elif [[ "$COMMAND" == "gen_lib" ]];
then
    make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $TWS_CFG -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $TWS_CFG $ANC_CFG -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    if [[ $single_dac == 0 ]];
    then
        make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $HEADSET_CFG -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
        make T=$TARGET_LIST $DEFAULT_CFG $SPEECH_1MIC_CFG $HEADSET_CFG $ANC_CFG -j64 GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    fi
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
