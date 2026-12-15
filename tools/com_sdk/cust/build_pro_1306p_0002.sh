#!/bin/bash
[ -z "$1" ] &&{
    echo The Chip is Null !!!
    exit
}

CHIPID=$1
COMMAND=$2

single_dac=0

if [[ $CHIPID == "best1306p" ]];
then
    TARGET_LIST="best1306p"
    single_dac=1
    echo "1306p"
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
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1306p/PRO_0002"

# APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
#                  TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0"
APP_CUSTOMER_CFG="TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0 GAF_MUSIC_PLC_ON=1 DEBUG_SLEEP_USER=1 A2DP_MUTE_FRAME_DETECT=1 APP_TRACE_RX_ENABLE=1 \
                    TOTA_v2=1 BESBT_STACK_SIZE=9*1024 AUDIO_SECTION_ENABLE=1 AUDIO_SECTION_SUPPT=1 APP_RSSI=1 AUDIO_ADC_DC_AUTO_CALIB=1 ADC_DC_CALIB_USE_FIXED_DC=1 \
                 LEA_CALL_FIX_DAC_SAMPLE_RATE=1 AOB_CODEC_CP=0"

OTA_CFG="BES_OTA=1 OTA_BIN_COMPRESSED=1"

BLE_CFG="BLE=1 GATT_OVER_BR_EDR=0"

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 ENHANCED_TWS_UI_ENABLED=1"

# FREEMAN_CFG="POWER_ON_ENTER_FREEMAN_PAIRING_ENABLED=1 FREEMAN_ENABLED_STERO=1"

# SPEECH_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 SPEECH_TX_EQ=1"

# SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_EQ=0"

DECODE_DECODER_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=0 A2DP_LHDC_ON=0 A2DP_LHDC_V3=0 A2DP_LHDCV5_ON=0"

SYS_CFG=" ALLOW_WARNING=0"

# default close
# EQ_UART_TURNING_CFG="DEBUG_PORT=2 PC_CMD_UART=1 AUDIO_SECTION_ENABLE=1 AUDIO_SECTION_SUPPT=1"

# default close
# EQ_TOTA_TURNING_CFG="SPP_EQ_TUNING=1 APP_DEBUG_TOOL=TOTA AUDIO_SECTION_ENABLE=1 AUDIO_SECTION_SUPPT=1"

# ANC_CFG="ANC_APP=1 ANC_ASSIST_ENABLED=1 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 TOTA_v2=1"

# CAP_CFG="CAPSENSOR_WEAR=0 CAPSENSOR_SPP_SERVER=1 CAPSENSOR_ENABLE=1 CAPSENSOR_TRACE_DEBUG=0"

# ANC_USB_CFG="USB_AUDIO_APP=1 ULTRA_LOW_POWER=1 PMU_USB_PIN_CHECK=0 OSC_26M_X4_AUD2BB=1 USB_AUDIO_DYN_CFG=0 RTOS=0"

BOOT_SE_FLASH="SECURE_BOOT=1 USER_SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1 SECURE_BOOT_RAM_FLASH=1 TRACE_CPU_IDLE_OUTPUT=1 DEBUG=1 DEBUG_PORT=1 TRACE_BAUD_RATE=1152000"
APP_SE_FLASH="SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1 FLASH_UNIQUE_ID=1"
BOOT_HM_SE_FLASH="USER_SE_RSA_SUPPORT=1"
APP_HM_SE_FLASH="USER_SE_RSA_SUPPORT=1"

PRJ_FEAT="GFPS_ENABLE=1 SASS_ENABLE=1 SPOT_ENABLE=1 SWIFT_ENABLE=1 BLE_AUDIO_ENABLED=1 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=1 BIS_SELFSCAN_ENABLED=1 APP_BLE_BIS_SINK_ENABLE=1 APP_BLE_BIS_DELEG_ENABLE=1"
################################### end of var define ###################################
build_app_cmd="make T=$TARGET_LIST $APP_CUSTOMER_CFG $BLE_CFG $OTA_CFG $TWS_CFG $CAP_CFG $SPEECH_CFG $DECODE_DECODER_CFG $SYS_CFG $ANC_CFG $ROM_CFG $PRJ_FEAT $BES_LIB_DIR $EQ_TOTA_TURNING_CFG $EQ_UART_TURNING_CFG -j64 \
            "
build_ota_cmd="make T=prod_test/ota_copy CHIP=$CHIPID $ROM_CFG OTA_BIN_COMPRESSED=1 DEBUG=1 SINGLE_WIRE_DOWNLOAD=1 $BES_LIB_DIR -j64 \
               "

if [[ "$COMMAND" == "clean" ]];
then
    make T=$TARGET_LIST clean ||{ echo "$LINENO command failed";  }
elif [[ "$COMMAND" == "gen_lib" ]];
then 
    $build_app_cmd GEN_LIB=1 ||{ echo "$LINENO command failed";  }
    $build_app_cmd $APP_SE_FLASH $APP_HM_SE_FLASH GEN_LIB=1 ||{ echo "$LINENO command failed";  }
    $build_ota_cmd GEN_LIB=1 ||{ echo "$LINENO command failed";  }
    $build_ota_cmd $BOOT_SE_FLASH $BOOT_HM_SE_FLASH GEN_LIB=1 ||{ echo "$LINENO command failed";  }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_app_cmd lst all ||{ echo "$LINENO command failed";  }
    echo $build_app_cmd lst all
elif [[ "$COMMAND" == 'secure_boot' ]];
then
    buld_ota_secure="$build_ota_cmd $BOOT_SE_FLASH $BOOT_HM_SE_FLASH"
    buld_app_secure="$build_app_cmd $APP_SE_FLASH $APP_HM_SE_FLASH"
    $buld_ota_secure ||{ echo "$LINENO command failed";  }
    $buld_app_secure ||{ echo "$LINENO command failed";  }
    echo $buld_app_secure
else
    $build_ota_cmd ||{ echo "$LINENO command failed";  }
    $build_app_cmd ||{ echo "$LINENO command failed";  }
    echo $build_app_cmd
fi

echo ""
echo "build_app_cmd"
echo $build_app_cmd
echo ""
echo "build_ota_cmd"
echo $build_ota_cmd
echo ""
echo "buld_app_secure"
echo $buld_app_secure
echo ""
echo "buld_ota_secure"
echo $buld_ota_secure
