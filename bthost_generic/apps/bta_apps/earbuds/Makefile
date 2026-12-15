cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.s))
obj_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.c))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.cpp))

src_obj := $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

obj-y := $(src_obj)

subdir-ccflags-y += \
    $(BLUETOOTH_ADAPTER_INCLUDES) \
    -Ibthost/apps/bta_apps/config/bt/a2dp_codecs \
    -Ibthost/apps/bta_apps/config/le \
    -Ibthost/apps/bta_apps/config/tws_only \
    -Ibthost/host/src/service/ble_app_new/inc \
    -Ithirdparty/userapi \
    -Ithirdparty/audio_codec_lib/liblhdc-dec/inc \
    $(AUDIO_ALGORITHMS_INCLUDES) \
    -Imultimedia/inc/audio/process/resample/include \
    -Iservices/resources \
    -Iservices/audio_manager/inc \
    -Iplatform/drivers/bt \
    -Iplatform/drivers/ana \
    -Iplatform/drivers/uarthci \
    -Iplatform/drivers/usb/usb_dev/inc \
    -Iplatform/drivers/sensor_hub \
    -Iplatform/hal \
    -Iservices/osif \
    -Iservices/nv_section/factory_section \
    -Iservices/app_ai/inc \
    -Iservices/ai_voice/transport \
    -Iservices/ai_voice/manager \
    -Iutils/cqueue \
    -Iutils/list \
    -Iutils/heap \
    -Iutils/crc \
    -Iutils/cppobject \
    -Iutils/eshell \
    -Iutils/rom_utils \
    -Iutils/hsm \
    -Iutils/kfifo \
    -Iutils/cfifo \
    -Iservices/audioflinger \
    -Iutils/lockcqueue \
    -Iutils/hwtimer_list \
    -Iapps \
    -Iapps/key \
    -Iapps/main \
    -Iapps/battery \
    -Iapps/bt_sync \
    -Iapps/common \
    -Iapps/factory \
    -Iapps/anc/inc	\
    -Iapps/btspeaker \
    -Iapps/audioplayers \
    -Iapps/audioplayers/a2dp_decoder \
    -Iapps/audioplayers/audio_trigger/version1 \
    -Iapps/audioplayers/audio_trigger/version1 \
    -Iapps/sensorhub \
    -Iapps/app_test/ble_audio_test \
    -Ibthost/apps/bta_apps/earbuds/src \
    -Iapps/anc/inc \
    -Iapps/common/uart_dma \
    -Iapps/common/chip_bridge \
    -Iapps/psap/inc \
    -Iapps/ble_audio_central_app/ble_audio_usb \
    -Iservices/audio_manager/audio_policy/bredr_policy/inc \
    -Iservices/audio_manager/inc \
    -Iservices/fs/fat \
    -Iservices/fs/sd \
    -Iservices/fs/fat/ChaN \
    -Iservices/audio_bt \
    -I$(LEA_PLAYER_PATH)/inc \
    -Iservices/ai_voice/manager \
    -Iservices/ai_voice/transport \
    -Iservices/nv_section/factory_section \
    -Iservices/nv_section/log_section \
    -Iservices/norflash_api \
    -Iservices/bt_app/a2dp_codecs/include \
    -Iservices/multimedia/audio/process/resample/include \
    -Iservices/interconnection/green \
    -Iservices/voicepath	\
    -Iservices/app_ai/inc \
    -Iservices/audio_manager \
    -Iservices/audio_manager/test \
    -Iservices/bis_transport/inc \
    -Iservices/overlay \
    -Iservices/ota \
    -Iservices/tota_v2 \
    -Iservices/ota/ai_ota \
    -Iservices/ota/bes_ota/inc \
    -Iservices/voicepath/gsound/gsound_target_api_read_only \
    -Iservices/voicepath/gsound/gsound_custom/inc \
    -Iservices/voicepath/gsound/gsound_target \
    -Iservices/ai_voice/protocol/bixbyvoice \
    -Iservices/ai_voice/protocol/bixbyvoice/bixbyvoice_manager \
    -Iservices/ai_voice/protocol/gma/gma_manager \
    -Iservices/ai_voice/protocol/gma/gma_crypto \
    -Iservices/ai_voice/protocol/dual_mic_recording/voice_manager \
    -Iservices/ai_voice/codec/compression \
    -Iservices/ai_voice/codec/opus121/include \
    -Iservices/app_debug_info_system/inc \
    -Iservices/bt_app \
    -Iservices/bt_sync \
    -Iservices/gfps/inc \
    -Ibthost/apps/bta_apps/deprecated/inc \
    -Ibthost/apps/bta_apps/bta_test

ifeq ($(FINDMY_ENABLE),1)
subdir-ccflags-y += -Ithirdparty/ios-find-my/inc \
    -Iutils/kfifo
endif

ifeq ($(BES_OTA),1)
subdir-ccflags-y += \
    -Iservices/ota/bes_ota/inc
endif

ifeq ($(SPA_AUDIO_ENABLE),1)
subdir-ccflags-y += -Ithirdparty/userapi/spa_dummy_app/inc
ifeq ($(SPA_AUDIO_SEC),1)
ccflags-y += -Ithirdparty/userapi/spa_dummy_app/sec
endif
endif

ifeq ($(BISTO_ENABLE),1)
subdir-ccflags-y += \
    -Iservices/ai_voice/protocol/gva/gsound_custom/inc \
    -Iservices/ai_voice/protocol/gva/gsound_target_api_read_only
endif

ifeq ($(BESUI_APP_EN),1)
subdir-ccflags-y += -Iservices/tota_v2
endif

ifeq ($(BESUI_TWS_EN),1)
ccflags-y += -Iapps/besui/tws_ui
subdir-ccflags-y += -Iplatform/drivers/capsensor/best1306 \
                    -Iplatform/hal/best1306 \
                    -Iplatform/drivers/ana/best1501p
endif

ifeq ($(BESUI_COMM_EN),1)
ccflags-y += -Iapps/besui
endif

ifeq ($(MIMI_USE_MD5_EN),1)
subdir-ccflags-y += -Ithirdparty/mimi
endif

ifeq ($(A2DP_AUDIO_STEREO_MIX_CTRL),1)
CFLAGS_app_earbuds.o += -DA2DP_AUDIO_STEREO_MIX_CTRL
endif
