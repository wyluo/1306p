#!/bin/bash

###############################################################################
# Build script for PRO_1307p_0007
# Usage:
#   ./build_pro_1307p_0007.sh [clean|gen_lib|lst|ota]
###############################################################################

COMMAND=$1

TARGET_LIST="best1307p"
BES_LIB_DIR="BES_LIB_DIR=lib/bes/best1307p/PRO_0007"

# 基础 OTA 编译命令
build_ota_cmd="make T=prod_test/ota_copy CHIP=$TARGET_LIST OTA_BIN_COMPRESSED=1 \
CHIP_HAS_CP=0 -j64 $BES_LIB_DIR"

# 基础 APP 编译命令，整合了原有的宏配置
build_app_cmd="make T=$TARGET_LIST -j64 \
A2DP_CP_ACCEL=0 SCO_CP_ACCEL=0 CHIP_HAS_CP=1 A2DP_AAC_ON=0 HW_DAC_IIR_EQ_PROCESS=0 \
DEBUG=0 OPT_LEVEL=s TRACE_BUF_SIZE=8*1024 NO_OVERLAY=1 \
BES_OTA=1 OTA_BIN_COMPRESSED=1 \
TOTA_v2=1 BLE=1 CUSTOMER_DEFINE_ADV_DATA=1 GATT_OVER_BR_EDR=0 \
BTH_IN_ROM=1 BTH_ROM_VERSION=3 \
POWER_ON_ENTER_TWS_PAIRING_ENABLED=1 \
$BES_LIB_DIR"


###############################################################################
# Dispatch by COMMAND 
###############################################################################
if [[ "$COMMAND" == "clean" ]]; then
    $build_ota_cmd clean || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd clean || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]]; then
    $build_ota_cmd DEBUG=1 GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd GEN_LIB=1 || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "lst" ]]; then
    $build_ota_cmd lst all || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd lst all || { echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "ota" ]]; then
    # 仅生成OTA压缩包
    TIMESTAMP=$(date +"%Y%m%d%H%M")
    APP_BIN="./out/$TARGET_LIST/$TARGET_LIST.bin"
    OTA_OUTPUT="./out/$TARGET_LIST/${TARGET_LIST}_${TIMESTAMP}.bin"
    
    if [ -f "$APP_BIN" ]; then
        echo "正在生成OTA压缩包: $OTA_OUTPUT"
        ./tools/build_compressed_ota.sh $APP_BIN $OTA_OUTPUT || { echo "$LINENO OTA压缩失败"; exit 1; }
        echo "OTA压缩包生成成功: $OTA_OUTPUT"
        
        # 显示文件大小信息
        APP_SIZE=$(stat -c %s "$APP_BIN")
        OTA_SIZE=$(stat -c %s "$OTA_OUTPUT")
        COMPRESS_RATIO=$(echo "scale=2; $OTA_SIZE * 100 / $APP_SIZE" | bc)
        echo "原始固件大小: $APP_SIZE 字节"
        echo "压缩后大小: $OTA_SIZE 字节"
        echo "压缩比: ${COMPRESS_RATIO}%"
    else
        echo "错误: 未找到APP固件文件 $APP_BIN"
        echo "请先执行编译: ./build_pro_1307p_0007.sh"
        exit 1
    fi
else
    $build_ota_cmd DEBUG=0 || { echo "$LINENO command failed"; exit 1; }
    $build_app_cmd || { echo "$LINENO command failed"; exit 1; }
fi

echo "-------------------------"
echo "   Building for 0007     "
echo "-------------------------"
echo $build_ota_cmd
echo $build_app_cmd