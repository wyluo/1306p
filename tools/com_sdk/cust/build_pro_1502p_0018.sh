#!/bin/bash

COMMAND=$1
LDAC_OPT=$2
set -e

################################### var define ###################################
case "$LDAC_OPT" in
    ldac_on|"")
        LDAC_SWITCH=1
        LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0018/LDAC_ON "
        ;;
    ldac_off)
        LDAC_SWITCH=0
        LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1502p/PRO_0018/LDAC_OFF "
        ;;
    *)
        echo "invalid second param: $LDAC_OPT (only ldac_on/ldac_off supported)"
        exit 1
        ;;
esac


BOOT_SE_FLASH="SECURE_BOOT=1 USER_SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1"
APP_SE_FLASH="SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1 FLASH_UNIQUE_ID=1"

APP_CUSTOMER_CFG="IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 IS_AUTOPOWEROFF_ENABLED=0 APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 \
TRACE_BUF_SIZE=40*1024 AUDIO_DEBUG_CMD=0 BT_MULTIPOINT_NUMBER=3 TOTA_v2=1 GATT_OVER_BR_EDR=1 "

OTA_CFG="BES_OTA=1 OTA_CODE_OFFSET=0x20000 OTA_BIN_COMPRESSED=1 "

TWS_CFG="POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 "

GFPS_CFG="GFPS_ENABLE=1 "

SPEECH_CFG="SPEECH_RX_NS2FLOAT=1 SPEECH_RX_EQ=1 "

ANC_CFG="ANC_ENABLE=1 ANC_ASSIST_ENABLED=1 ANC_FF_ENABLED=1 ANC_FB_ENABLED=1 ANC_FB_CHECK=1 AMB_HOWLING_ENABLED=1 "

SYS_CFG="A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 CHIP_HAS_CP=1 "

AUDIO_CODEC_CFG="A2DP_AAC_ON=1 A2DP_LDAC_ON=${LDAC_SWITCH}"

##############################################################################

build_ota_copy_cmd="make T=prod_test/ota_copy -j64 CHIP=best1502p OTA_BIN_COMPRESSED=1 SINGLE_WIRE_DOWNLOAD=1 PROGRAMMER_WATCHDOG=1 OTA_CODE_OFFSET=0x20000 DEBUG=1 TRACE_BAUD_RATE=1152000 \
${LIB_DIR_CFG} ${BOOT_SE_FLASH}"

build_cust_cmd="make T=best1502p \
${LIB_DIR_CFG} \
${APP_CUSTOMER_CFG} \
${OTA_CFG} \
${APP_SE_FLASH} \
${TWS_CFG} \
${GFPS_CFG} \
${SPEECH_CFG} \
${ANC_CFG} \
${SYS_CFG} \
${AUDIO_CODEC_CFG} \
-j8"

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
echo $build_ota_copy_cmd
echo $build_cust_cmd
