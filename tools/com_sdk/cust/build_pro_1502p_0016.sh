#!/bin/bash

COMMAND=$1
set -e

################################### var define ###################################
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0016 "

ANC_FIR_CFG="APP_MCPP_CLI=BTH APP_MCPP_BTH_SENS=1 SENSOR_HUB=1 APP_RPC_ENABLE=1 SENS_TRC_TO_MCU=1 VOICE_ASSIST_FF_FIR_LMS=1 \
            FIR_ADAPT_ANC_DSP=SENS \
            ANC_ASSIST_ENABLED=1 VOICE_ASSIST_FF_FIR_LMS_BTH_SENS=1 LARGE_SENS_RAM=1 SENS_PRI_RAM_AS_BUFFER_SECTION=1 VOICE_ASSIST_FF_FIR_LMS_CP_ACCEL=1 \
            APP_ANC_ASSIST_THREAD=1 AUDIO_ANC_TT_HW=1 SENSORHUB_START_WHEN_MAIN_MCU_ON=0 AUDIO_DEBUG=0 BT_RAMRUN=0"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 \
TRACE_BUF_SIZE=40*1024 AUDIO_DEBUG_CMD=0 AUDIO_LINEIN=1 TOTA_v2=1 "

OTA_CFG="BES_OTA=1 OTA_CODE_OFFSET=0x18000 OTA_BIN_COMPRESSED=1 "

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 "

LEA_CFG="BLE=1 BLE_AUDIO_ENABLED=1 LEA_ENABLE=1 "

GFPS_CFG="GFPS_ENABLE=1 "

SPEECH_2MIC_CFG="SPEECH_TX_DC_FILTER=1 SPEECH_TX_EQ=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_RX_NS2FLOAT=1 SPEECH_RX_EQ=1 "

ANC_CFG="ANC_ENABLE=1 ANC_FF_ENABLED=1 ANC_FB_ENABLED=1 "

CAPSENSOR_CFG="CAPSENSOR_ENABLE=1 CAPSENSOR_WEAR=1 CAPSENSOR_TOUCH=1 CAPSENSOR_SLIDE=1 CAPSENSOR_TRACE_DEBUG=0 CAPSENSOR_SPP_SERVER=0"

SYS_CFG="A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 "

build_speech_lib_cmd="make T=noapp_test -j64 CHIP=best1502p RTOS=0 COMPILE_ONLY=1 DSP_LIB=1 SPEECH_LIB=1 multimedia/algorithms/src/speech/src/ TOOLCHAIN=armclang ALLOW_WARNING=1 \
AUDIO_ANC_FIR_HW=1 SPEECH_ARMCC_LIB=1 VOICE_ASSIST_FF_FIR_LMS_CP_ACCEL=1 ${LIB_DIR_CFG}"
##############################################################################

build_ota_copy_cmd="make T=prod_test/ota_copy -j64 CHIP=best1502p OTA_BIN_COMPRESSED=1 OTA_CODE_OFFSET=0x18000 SINGLE_WIRE_DOWNLOAD=1 USB_CDC_DOWNLOAD=0 DEBUG=1 PROGRAMMER_WATCHDOG=1 \
${LIB_DIR_CFG} "

build_sensorhub_cmd="make T=sensor_hub -j64 SENS_TRC_TO_MCU=1 CHIP=best1502p VOICE_ASSIST_FF_FIR_LMS=1 FIR_ADAPT_ANC_DSP=SENS MCU_I2C_SLAVE=1 LARGE_SENS_RAM=1 SENS_USE_SENS_MAIN=1 SPEECH_ARMCC_LIB=1 \
APP_MCPP_CLI=SENS APP_MCPP_SRV=1 APP_MCPP_BTH_SENS=1 AUDIO_ANC_FIR_HW=1 FIR_LMS_AEC_ENABLED=1 CP_IN_SAME_EE=1 SENS_PRI_RAM_AS_BUFFER_SECTION=1 VOICE_ASSIST_FF_FIR_LMS_CP_ACCEL=1 VOICE_ASSIST_FF_FIR_LMS_MULTI_THREAD=0 
PCM_PROCESS_HEAP_USE_EXTERNAL_BUFF=1 SUBSYS_IMAGE_SEGMENT=1 ${LIB_DIR_CFG}"

build_cust_cmd="make T=best1502p \
${LIB_DIR_CFG} \
${ANC_FIR_CFG} \
${APP_CUSTOMER_CFG} \
${OTA_CFG} \
${TWS_CFG} \
${LEA_CFG} \
${GFPS_CFG} \
${SPEECH_2MIC_CFG} \
${ANC_CFG} \
${CAPSENSOR_CFG} \
${SYS_CFG}\
-j64"

if [[ "$COMMAND" == "clean" ]];
then
    $build_ota_copy_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
    $build_sensorhub_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd clean ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_speech_lib_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_ota_copy_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_sensorhub_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_sensorhub_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
else
    # $build_speech_lib_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_ota_copy_cmd ||{ echo "$LINENO command failed"; exit 1; }
    $build_sensorhub_cmd ||{ echo "$LINENO command failed"; exit 1; }
    $build_cust_cmd ||{ echo "$LINENO command failed"; exit 1; }
fi
echo $build_ota_copy_cmd
echo $build_sensorhub_cmd
echo $build_cust_cmd