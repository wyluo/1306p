#!/bin/bash

COMMAND=$1
set -e

################################### var define ###################################
# NOTE: configs below are aligned with ../lg-speaker-pre/code/tools/build_1306p_bis.sh
#       (LG speaker project, CHIP=best1306p, T=best1306p_ibrt)
LIB_DIR_CFG="BES_LIB_DIR=lib/bes/best1505/PRO_0003"

GEN_LIB="GEN_LIB=1"

# aligned with build_1306p_bis.sh:
#   AUD_PLL_DOUBLE=1 AUDIO_RESAMPLE=0 (old SLAVE_PARAM default)
#   OSC_26M_X8_AUD2BB is best1306p-only (best1505 uses OSC_26M_X4_AUD2BB, default 1)
#   FLASH_SIZE=0x800000 (8M flash) FLASH_LOW_SPEED=0 FLASH_CLK_DIV_1=1
#   NO_OVERLAY must NOT be set when A2DP_CP_ACCEL/SCO_CP_ACCEL are enabled:
#   SCO_CP_ACCEL emits .overlay_sco_cache.* sections, which are only placed by the
#   linker script's .overlay_data0 output section. NO_OVERLAY=1 removes that section,
#   turning the sections into orphans whose LMA collides with .build_info.
#   PMU_DCDC_PWM=1 (old=1, consumed by best1505 pmu_best1505.c, default unset)
#   OS_DYNAMIC_MEM_SIZE=0x8000 (old=0x8000, RTX5 default also 0x8000)
#   RAMCP_SIZE/RAMCPX_SIZE are best1505-specific (0x40000/0x20000), NOT taken from old
#   FAST_XRAM_SECTION_SIZE keeps best1505 value 0x8000 (old 1306p uses 24*1024,
#     but best1505 memory layout is different and 0x8000 is the validated value)
# NOTE: old AUDIO_CUSTOMER_ALGO_RUN_IN_CP=1 is a customer-specific standalone CP
#   demo; best1505's AUDIO_ALGO_CP_ACCEL is NOT equivalent because it is coupled to
#   A2DP_CP_ACCEL (a2dp_cp_register_pre_proc) while old project sets A2DP_CP_ACCEL=0.
BASIC_SYS_CFG=" AUD_PLL_DOUBLE=1 CP_AS_SUBSYS=0 AUDIO_RESAMPLE=0 A2DP_CP_ACCEL=1 SCO_CP_ACCEL=1 \
 FLASH_LOW_SPEED=0 FLASH_CLK_DIV_1=1 PMU_DCDC_PWM=1 OS_DYNAMIC_MEM_SIZE=0x8000 FAST_XRAM_SECTION_SIZE=0xA000 -j8 "

# aligned with build_1306p_bis.sh:
#   BLE_CONNECTION_MAX=3 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=0
#   GATT_OVER_BR_EDR=0 (disabled in old project)
#   GAF_CONVERSATIONAL_STREAM_PROCESS_ENABLE=0 (old BLE_AUDIO_UNICAST_ENABLED=0, BIS-broadcast only)
#   BIS broadcast: BT_SVC_MODULE_LEA_BC_SRC_ENABLED / APP_BLE_BIS_SRC_ENABLE /
#                  BIS_SELFSCAN_ENABLED=1 / APP_BLE_BIS_DELEG_ENABLE=1
#                  (old BLE_BIS_TRANSPORT=1 BIS_SELFSCAN_ENABLED=1 APP_BLE_BIS_DELEG_ENABLE=1)
#   BQB_PROFILE_TEST=1 (old=1, bthost default 0)
#   CUSTOMER_DEFINE_ADV_DATA=1 IS_AUTOPOWEROFF_ENABLED=0
BASIC_BT_CFG=" \
IBRT=0 IBRT_UI=0 BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_SPEAKER \
FREEMAN_ENABLED_STERO=1 BLE=1 BLE_AUDIO_ENABLED=1 GATT_OVER_BR_EDR=1 CTKD_ENABLE=1 IS_CTKD_OVER_BR_EDR_ENABLED=0 \
BLE_CONNECTION_MAX=3 CUSTOMER_DEFINE_ADV_DATA=1 BTADDR_FOR_DEBUG=0 BQB_PROFILE_TEST=1 \
GAF_CONVERSATIONAL_STREAM_PROCESS_ENABLE=0 IGNORE_POWER_ON_KEY_DURING_BOOT_UP=1 AUDIO_OUTPUT_ROUTE_SELECT=1 AUDIO_BT_TRACE_ENABLE=1 \
BLE_AUDIO_24BIT=0 AUDIO_PLAYBACK_24BIT=0 PLAYBACK_FORCE_48K=1 A2DP_EQ_24BIT=0 MEDIA_PLAY_24BIT=0 \
BT_SVC_MODULE_LEA_BC_SRC_ENABLED=1 APP_BLE_BIS_SRC_ENABLE=1 BIS_SELFSCAN_ENABLED=1 APP_BLE_BIS_DELEG_ENABLE=1 \
USB_AS_DONGLE=1 BLE_USB_AUDIO_SUPPORT=1 BT_SVC_LEA_BC_SRC_INPUT_USB=1 AUDIO_LINEIN=1 \
MIX_AUDIO_PROMPT_WITH_A2DP_MEDIA_ENABLED=1 TWS_PROMPT_SYNC=0 AUDIO_PROMPT_USE_DAC2_ENABLED=0 PROMPT_SELF_MANAGEMENT=0 \
IS_AUTOPOWEROFF_ENABLED=0"

# aligned with build_1306p_bis.sh:
#   BT_HFP_SUPPORT=1 BT_HFP_DONT_SUPPORT_3WAY_CALL_FEATURE=1 BT_DIP_SUPPORT=1
#   HFP_SUPPORT_LC3_SWB=0 (old default), LEA_CAPTURE_SUPPORT=0 (no LE unicast capture)
ENHANCE_BT_CFG="HFP_SUPPORT_LC3_SWB=0 BT_HFP_SUPPORT=1 BT_HFP_DONT_SUPPORT_3WAY_CALL_FEATURE=1 LEA_CAPTURE_SUPPORT=0 BT_DIP_SUPPORT=1"

# aligned with build_1306p_bis.sh:
#   BTUSB_DUAL_MODE_SUPPORT=1 USB_AUDIO_SEND_ENABLE=0
#   (old USB_OTA_ENABLE / USB_AUDIO_CUSTOM_USB_HID / USB_AUDIO_HID_OTA_ENABLE are
#    not defined in best1505, dropped as no-op)
USB_CFG="USB_AUDIO_SEND_CHAN=1 USB_AUDIO_SEND_ENABLE=0 BT_USB_AUDIO_DUAL_MODE=1 APP_USB_AUDIO_SOURCE_SUPPORT=1 \
USB_AUDIO_DYN_CFG=1 USB_AUDIO_48K=1 USB_AUDIO_44_1K=0 USB_AUDIO_16BIT=0 USB_AUDIO_24BIT=1 USB_AUDIO_32BIT=0 \
BTUSB_DUAL_MODE_SUPPORT=1 PMU_USB_PIN_CHECK=0 USB_PLUGOUT_DET=1 KEEP_SAME_LATENCY=1"

# aligned with build_1306p_bis.sh: GFPS_ENABLE=1
GFPS_CFG="GFPS_ENABLE=1"

SWFIT_PAIR_CFG="SWIFT_ENABLE=1 "

# IOS_FINDMY_CFG="IOS_IAP2_BLUETOOTH=1"

# aligned with build_1306p_bis.sh: BES_OTA=1 FREEMAN_OTA_ENABLE=1 OTA_BIN_COMPRESSED=0
#   PROMPT_IN_FLASH=1 (old=1, prompt resources in flash; DEMO_PLAY does not exist in best1505)
BES_OTA_CFG="BES_OTA=1 FREEMAN_OTA_ENABLE=1 OTA_BIN_COMPRESSED=1 TEST_OVER_THE_AIR_v2=1 TOTA_v2=1 PROMPT_IN_FLASH=0"

# aligned with build_1306p_bis.sh: APP_TRACE_RX_ENABLE=1
DEBUG_CFG="APP_TRACE_RX_ENABLE=1 APP_RX_API_ENABLE=1 AUDIO_DEBUG=0"

# AWE_CFG=" \
# SIGNAL_GENERATOR=1 HAL_CMD_FOR_AWE=1 AUDIO_WAVER_ENABLE=1 AWE_LOAD_CUSTOM_PROJECT=1 \
# PLAYBACK_FORCE_48K=0 AWE_CP_ACCEL=1 CP_IN_SAME_EE=1 FAST_XRAM_SECTION_SIZE=0x2000 \
# RAMCPX_SIZE=0x2000 \
# "
# DEBUG_AWE_CFG="DEBUG_PORT=2 UART1_IOMUX_INDEX=20"

# aligned with build_1306p_bis.sh:
#   PLAYBACK_USE_I2S=0 AUDIO_OUTPUT_I2S_SW_GAIN=0 KEEP_I2S_MCLK_ALWAYS_OUT=0
#   KEEP_I2S_ALWAYS_USED=0 (I2S playback disabled in old project, keep off here)
I2S_CFG="PLAYBACK_USE_I2S=0 AUDIO_OUTPUT_I2S_SW_GAIN=0"

# aligned with build_1306p_bis.sh:
#   AF_STREAM_ID_0_PLAYBACK_FADEOUT=1 (playback fadeout)
#   MEDIA_PLAY_24BIT=0 already set in BASIC_BT_CFG
#     (old I2S_FIX_32BIT=1 is best1306p-only, not supported on best1505)
#   HW_AGC=1 AFH_ASSESS=1 (also best1505 bt_config.mk defaults, kept explicit)
#   HW_VERSION_STRING=1 (old=1, product build-info id, consumed by utils/build_info)
# Not repeated here (same as best1505 defaults):
#   AUDIO_BUFFER_SIZE=150*1024 TRACE_BUF_SIZE=32*1024
#   A2DP_AVDTP_CP=0 BT_BROWSING_SUPPORT=0 RESAMPLE_ANY_SAMPLE_RATE=1
#   SECURE_BOOT=0 AOB_MOBILE_ENABLED=0 (best1505 defaults already 0/unset)
# Not portable to best1505 (old-project-only vars, no effect in this tree):
#   ROM_UTILS_ON/AAC_IN_ROM/CVSD_IN_ROM/LC3_IN_ROM_V2 (best1505 CHIP_RAM_BOOT,
#     rom-utils layout differs), REPORT_TWS_CONN_TO_UI,
#   BLE_MUSIC_PRIORITY_HIGHER_THAN_BT_MUSIC, APP_PROMPT_SINGLE_PLAY,
#   BIS_TRANSPORT_ADAPT_LG_OLD_PROJECT, BIS_TRANSPORT_STEREO_USE_TWO_BIS,
#   BTC_SPECIAL_FA_MACRO, BES2710IA_FLASH_REDUCE, SPEAKER_I2S_ACT_SLAVE, BBPLL_MHZ,
#   MCU_HIGH_PERFORMANCE_MODE (conflicts with AUDIO_USE_BBPLL=1 on best1505)
# Old APP_BT_SPEAKER/APP_SPEAKER_UI_ENABLE/APP_SOUND_ENABLE -> best1505 speaker is
#   covered by BT_SVC_FW_PRODUCT=BT_SVC_FW_PRODUCT_SPEAKER (bta_apps/speaker), so
#   APP_SOUND_ENABLE (standalone sound module) must NOT be set here.
#   CPPOBJ_ENABLE=1 (old) is not needed: best1505 speaker does not use CppObject pool.
EXTRA_CFG="AF_STREAM_ID_0_PLAYBACK_FADEOUT=1 HW_AGC=1 AFH_ASSESS=1 HW_VERSION_STRING=1"

# AUDIO_DEBUG_CFG="AUDIO_DEBUG=1"

# aligned with build_1306p_bis.sh ota_copy build:
#   make T=prod_test/ota_copy -j CHIP=best1306p OTA_REBOOT_FLASH_REMAP=1 FLASH_REMAP=1 FLASH_SIZE=0x800000
#   -> best1505: CHIP=best1505 FLASH_SIZE=0x800000 (remap handled by BES_OTA flow)
build_ota_copy_cmd="make T=prod_test/ota_copy DEBUG=0 -j8 OTA_BIN_COMPRESSED=1 CHIP=best1505 SINGLE_WIRE_DOWNLOAD=1 \
${LIB_DIR_CFG} \
"

build_cust_cmd="make T=best1505 \
${LIB_DIR_CFG} \
${BASIC_SYS_CFG} \
${BASIC_BT_CFG} \
${ENHANCE_BT_CFG} \
${USB_CFG} \
${GFPS_CFG} \
${SWFIT_PAIR_CFG} \
${IOS_FINDMY_CFG} \
${DEBUG_CFG} \
${I2S_CFG} \
${EXTRA_CFG} \
${BES_OTA_CFG} \
${AWE_CFG} \
-j64"

#default: 1mic off + 2mic on + AVSS off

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
echo $build_cust_cmd $default_cfg
