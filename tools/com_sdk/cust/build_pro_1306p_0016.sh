#!/bin/bash

TARGET_LIST="best1306p"
CHIPID="best1306p"
COMMAND=$1

LIB_DIR_CFG="BES_LIB_DIR=lib/bes/"$CHIPID"/PRO_0016"

POWER_ON_CFG="POWER_ON_ENTER_FREEMAN_PAIRING_ENABLED=1 POWER_ON_OPEN_BOX_ENABLED=1 "

COM_CFG="APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 "

OTA_UART3_CFG="DOWNLOAD_UART=3 UART3_IOMUX_INDEX=24 PROGRAMMER_HAL_FULL_INIT=1"

APP_UART3_CFG="UART3_IOMUX_INDEX=24 "

APP_OTA_CFG="FLASH_SIZE=0x800000 BES_OTA=1 FLASH_REMAP=0 OTA_REBOOT_FLASH_REMAP=0 OTA_CODE_OFFSET=0x20000 OTA_BIN_COMPRESSED=1 TOTA_v2=1 OTA_OVER_TOTA_ENABLED=1 BLE=1 BLE_TOTA_ENABLED=1 IS_BLE_TOTA_ENABLED=1 FREEMAN_OTA_ENABLE=1"

BOOTLOADER_OTA_CFG="FLASH_SIZE=0x800000 BES_OTA=1 FLASH_REMAP=0 OTA_REBOOT_FLASH_REMAP=0 OTA_CODE_OFFSET=0x20000 OTA_BIN_COMPRESSED=1 "

BT_APP_FEATURE_CFG="CTKD_ENABLE=1 BT_DEVICE_NUM=1 IOS_IAP2_BLUETOOTH=1 BT_HID_DEVICE=1 GATT_OVER_BR_EDR=1 FINDMY_ENABLE=1 SUPPORT_SIRI=1 "

SPEECH_CFG="SPEECH_TX_AEC2FLOAT=1 SPEECH_TX_COMPEXP=1 SPEECH_TX_AEC_CODEC_REF=1 SPEECH_TX_DC_FILTER=1 SPEECH_TX_2MIC_NS10=1 "

# emmc + file system (AOS_FS: vfs/fatfs/littlefs; sdemmc block driver registers /dev/emmc0)
EMMC_FS_CFG="AOS_FS_ENABLE=1 SDMMC_ENABLE=1 SDMMC_PARTITION_ENABLE=1 AOS_SDMMC_PART_NUM=2 AOS_FS_SDMMC_CACHE_ENABLE=1"

HEADSET_CFG="FREEMAN_ENABLED_STERO=1 BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_HEADSET IBRT=0 IBRT_UI=0 CHIP_HAS_CP=0 A2DP_CP_ACCEL=0 SCO_CP_ACCEL=0 NO_CP=1 "

RECORD_CFG="DUAL_MIC_RECORDING=1 RECORDING_USE_OPUS=1 OPUS_SUPPORT=1 "

BOOT_SE_FLASH="SECURE_BOOT=1 USER_SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1 SECURE_BOOT_RAM_FLASH=1 TRACE_CPU_IDLE_OUTPUT=1 DEBUG_PORT=1 TRACE_BAUD_RATE=1152000"
APP_SE_FLASH="SECURE_BOOT=1 FLASH_SECURITY_REGISTER=1 FLASH_UNIQUE_ID=1"

set -e

BUILD_CUSTOMER_CFG="FREEMAN_ENABLED_STERO=$FREEMAN_ENABLED_STERO \
                    $POWER_ON_CFG \
                    $HEADSET_CFG \
                    $COM_CFG \
                    $RECORD_CFG \
                    $EMMC_FS_CFG \
                    $APP_UART3_CFG \
                    $SPEECH_CFG \
                    $APP_OTA_CFG $BT_APP_FEATURE_CFG "

build_otacopy_cmd="make T=prod_test/ota_copy CHIP=$CHIPID DEBUG=1 -j8 \
                    $BOOTLOADER_OTA_CFG \
                    $OTA_UART3_CFG \
                    $LIB_DIR_CFG "

build_app_cmd="make T=$TARGET_LIST -j8 DEBUG=1 $BUILD_CUSTOMER_CFG $LIB_DIR_CFG "


if [[ "$COMMAND" == "clean" ]];
then
    make T=$TARGET_LIST clean ||{ echo "$LINENO command failed"; exit 1; }
    make T=prod_test/ota_copy CHIP=$CHIPID clean ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == "gen_lib" ]];
then
    $build_otacopy_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_otacopy_cmd $BOOT_SE_FLASH GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_cmd $APP_SE_FLASH GEN_LIB=1 ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'lst' ]];
then
    $build_app_cmd lst all ||{ echo "$LINENO command failed"; exit 1; }
elif [[ "$COMMAND" == 'secure_boot' ]];
then
    build_ota_secure="$build_otacopy_cmd $BOOT_SE_FLASH "
    build_app_secure="$build_app_cmd $APP_SE_FLASH "
    $build_ota_secure ||{ echo "$LINENO command failed"; exit 1; }
    $build_app_secure ||{ echo "$LINENO command failed"; exit 1; }
    echo $build_ota_secure
    echo $build_app_secure
else
    echo "Build Bootloader"
    $build_otacopy_cmd ||{ echo "$LINENO command failed"; exit 1; }

    echo "Build App"
    $build_app_cmd ||{ echo "$LINENO command failed"; exit 1; }

    echo $build_otacopy_cmd
    echo $build_app_cmd
fi
