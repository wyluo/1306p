#!/bin/bash

MIC_NUM=1 #set the mic_num in {1,2} 
COMMAND=$1

set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1306p/PRO_0013"

SPEECH_CFG="A2DP_CP_ACCEL=1 SCO_CP_ACCEL=0 CHIP_HAS_CP=1 SPEECH_TX_AEC2FLOAT=1 SPEECH_TX_DC_FILTER=1 SPEECH_TX_EQ=1 "

if [[ "$COMMAND" == "gen_lib1" ]];
then
    MIC_NUM=1
elif [[ "$COMMAND" == "gen_lib2" ]];
then
    MIC_NUM=2
fi

if [[ "$MIC_NUM" == "1" ]];
then
    LIB_DIR_CFG="$LIB_DIR_CFG/SPEECH_1MIC"
    SPEECH_CFG="$SPEECH_CFG SPEECH_TX_1MIC_PREAF=1 SPEECH_TX_1MIC_NS=1 "
elif [[ "$MIC_NUM" == "2" ]];
then
    LIB_DIR_CFG="$LIB_DIR_CFG/SPEECH_2MIC"
    SPEECH_CFG="$SPEECH_CFG SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 "
else
    echo "MIC_NUM must be 1 or 2"
    exit 1
fi

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG_CMD=0 \
                 TRACE_BUF_SIZE=20*1024 USE_TRACE_ID=0"

BASIC_BT_CFG="GATT_OVER_BR_EDR=1 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=1 AUDIO_BT_TRACE_ENABLE=1 POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 "

BLE_CFG="BLE=1 GFPS_ENABLE=0 SPOT_ENABLE=0 SASS_ENABLE=0 BT_SVC_MODULE_TWS_BLE_SEAMLESS_SWITCH=0 BLE_SEEMLESS_ENABLED=0 "

ANC_CFG="ANC_APP=1 ANC_ENABLE=1 ANC_ASSIST_ENABLED=0 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 TOTA_v2=1 "

CAP_CFG="CAPSENSOR_ENABLE=1 CAPSENSOR_AT_MCU=1 CAPSENSOR_TOUCH=1 CAPSENSOR_WEAR=1 CAPSENSOR_SPP_SERVER=1 \
         CAPSENSOR_SLIDE=0 CAPSENSOR_TRACE_DEBUG=0 CAPSENSOR_FP_MODE=1 CAPSENSOR_READ_DATA_POLLING=1 "

LEA_CFG="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 "

DEFAULT_CFG="ALLOW_WARNING=1 $APP_CUSTOMER_CFG OPUS_UNSUPPORT=1"

build_ota_copy_cmd="make T=prod_test/ota_copy DEBUG=0 -j8 OTA_BIN_COMPRESSED=1 CHIP=best1306p SINGLE_WIRE_DOWNLOAD=1 \
${LIB_DIR_CFG} \
"
build_cust_cmd="make T=best1306p \
${LIB_DIR_CFG} \
${SPEECH_CFG} \
${BASIC_BT_CFG} \
${BLE_CFG} \
${DEFAULT_CFG} \
-j64"

anc_lib_cfg="ANC_APP=1 ANC_ENABLE=1 ANC_ASSIST_ENABLED=0 VOICE_ASSIST_NOISE=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 VOICE_ASSIST_CUSTOM_LEAK_DETECT=0 TOTA_v2=1 "

cap_lib_cfg="CAPSENSOR_ENABLE=1 CAPSENSOR_AT_MCU=1 CAPSENSOR_TOUCH=1 CAPSENSOR_WEAR=1 \
         CAPSENSOR_SLIDE=0 CAPSENSOR_TRACE_DEBUG=0 CAPSENSOR_FP_MODE=1 CAPSENSOR_READ_DATA_POLLING=1 "

lea_lib_cfg="BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 "

if [[ "$COMMAND" == "clean" ]]; then
    $build_ota_copy_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib1" ]] || [[ "$COMMAND" == "gen_lib2" ]];
then
    $build_ota_copy_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $anc_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $cap_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $lea_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $anc_lib_cfg $cap_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $anc_lib_cfg $lea_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $anc_lib_cfg $cap_lib_cfg $lea_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd $cap_lib_cfg $lea_lib_cfg GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }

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