#!/bin/bash
#build command "./tools/com_sdk/cust/build_pro_1307p_0015.sh"

COMMAND=$1

TARGET_LIST="best1307p"
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1307p/PRO_0015"

build_ota_cmd="make T=prod_test/ota_copy CHIP=$TARGET_LIST OTA_BIN_COMPRESSED=1 DEBUG=1 \
CHIP_HAS_CP=0 -j64 $BES_LIB_DIR"

build_app_cmd="make T=$TARGET_LIST -j64 \
A2DP_CP_ACCEL=0 SCO_CP_ACCEL=0 CHIP_HAS_CP=1 \
TRACE_BUF_SIZE=15*1024 NO_OVERLAY=1 \
BES_OTA=1 OTA_BIN_COMPRESSED=1 \
TOTA_v2=1 BLE=1 \
BTH_IN_ROM=1 BTH_ROM_VERSION=3 \
POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 \
SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS8=1 SPEECH_TX_2MIC_PREAF=1 SPEECH_TX_EQ=1 \
$BES_LIB_DIR"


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
elif [[ "$COMMAND" == "ota" ]]; then
    # Generate the compressed OTA package only
    TIMESTAMP=$(date +"%Y%m%d%H%M")
    APP_BIN="./out/$TARGET_LIST/$TARGET_LIST.bin"
    OTA_OUTPUT="./out/$TARGET_LIST/${TARGET_LIST}_${TIMESTAMP}.bin"

    if [ -f "$APP_BIN" ]; then
        echo "Generating compressed OTA package: $OTA_OUTPUT"
        ./tools/build_compressed_ota.sh $APP_BIN $OTA_OUTPUT || { echo "$LINENO OTA compression failed"; exit 1; }
        echo "Compressed OTA package generated successfully: $OTA_OUTPUT"
        # Display file size information
        APP_SIZE=$(stat -c %s "$APP_BIN")
        OTA_SIZE=$(stat -c %s "$OTA_OUTPUT")
        COMPRESS_RATIO=$(echo "scale=2; $OTA_SIZE * 100 / $APP_SIZE" | bc)
        echo "Original firmware size: $APP_SIZE bytes"
        echo "Compressed size: $OTA_SIZE bytes"
        echo "Compression ratio: ${COMPRESS_RATIO}%"
    else
        echo "Error: APP firmware files not found: $APP_BIN"
        echo "Please build first: ./tools/com_sdk/cust/build_pro_1307p_0015.sh"
        exit 1
    fi
else
    $build_ota_cmd || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd || { echo "$LINENO command failed"; exit 1; }
fi

echo "-------------------------"
echo "   Building for 0015     "
echo "-------------------------"
echo $build_ota_cmd
echo $build_app_cmd
