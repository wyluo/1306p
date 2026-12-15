cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_c :=
obj_cpp :=
obj_s :=

obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_ota/*.c))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_manager/*.cpp))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_manager/*.c))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_crypto/*.c))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_ble/*.c))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_bt/*.cpp))

obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)gma_gatt_v2/*.c))

GMA_BLE_INCLUDES += \
              -Iservices/ai_voice/protocol/gma/gma_gatt_v2


src_obj := $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

GEN_LIB_NAME := lib_gma
root_dir := $(abspath $(dir $(realpath $(firstword $(MAKEFILE_LIST))))/..)
sinclude $(root_dir)/config/lib.mk

$(GEN_LIB_NAME)-y := $(src_obj)

obj-y := $(GEN_LIB_NAME).a

ccflags-y +=  -Iapps/key \
			  -Iapps/main \
			  -Iapps/common   \
			  -Iapps/audioplayers \
			  -Iapps/app_anker/device_drivers/bes_hal \
			  -Iapps/battery \
			  -Iplatform/drivers/bt \
			  -Iplatform/hal \
			  -Iplatform/drivers/ana \
			  -Iplatform/drivers/norflash \
			  -Iservices/ai_voice/protocol/gma/gma_ble \
			  -Iservices/ai_voice/protocol/gma/gma_bt \
			  -Iservices/ai_voice/protocol/gma/gma_gatt \
              -Iservices/ai_voice/protocol/gma/gma_ota \
			  -Iservices/ai_voice/protocol/gma/gma_crypto \
			  -Iservices/ai_voice/protocol/gma/gma_manager \
			  $(GMA_BLE_INCLUDES) \
			  -Iservices/ai_voice/algorithm \
			  -Iservices/ai_voice/audio \
			  -Iservices/ai_voice/codec/compression \
              -Iservices/ai_voice/codec/opus121/include \
              -Iservices/ai_voice/transport \
              -Iservices/ai_voice/manager \
              -Iservices/ai_voice/codec/sbc \
              -Iservices/app_ai/inc \
			  -Iservices/bt_app \
			  -Iservices/bt_app/a2dp_codecs/include \
              -Iservices/resources \
              -Iservices/norflash_api   \
			  -Iservices/apps/common    \
			  -Itests/rom_cust \
			  -Iutils/cqueue \
			  -Iutils/heap \
			  -Iutils/kfifo \
			  $(BLUETOOTH_ADAPTER_INCLUDES) \
			  -Iservices/nv_section/factory_section \
			  -Iutils/encrypt \
			  -Iutils/crc  \
			  -Iutils/sha256
