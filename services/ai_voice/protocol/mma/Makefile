cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.S))
obj_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.c))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.cpp))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_manager/*.cpp))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_auth/*.cpp))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_bt/*.cpp))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_ble/*.c))
# obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_stream/*.c))
# obj_s += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_protobuf/*.S))
# obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_protobuf/*.c))
# obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_protobuf/*.cpp))
# obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_protobuf/protobuf-c/*.c))

obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_gatt_v2/*.c))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)mma_auth/*.c))

src_obj := $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

GEN_LIB_NAME := lib_mma
root_dir := $(abspath $(dir $(realpath $(firstword $(MAKEFILE_LIST))))/..)
sinclude $(root_dir)/config/lib.mk

$(GEN_LIB_NAME)-y := $(src_obj)

obj-y :=  $(GEN_LIB_NAME).a

LIB_BIN_DIR := lib/thirdparty/mma
# include the xiaomi_auth
obj-y += xiaomi_auth.a

AMA_BLE_INCLUDES += \
              -Iservices/ai_voice/protocol/mma/mma_gatt_v2

ccflags-y +=  -Iapps/main \
              -Iapps/app_anker/device_drivers/bes_hal \
              -Iapps/audioplayers \
              -Iapps/key \
              -Iplatform/hal \
              -Iplatform/drivers/bt \
              -Iservices/ai_voice/algorithm \
              -Iservices/ai_voice/protocol/mma/mma_ble \
              -Iservices/ai_voice/protocol/mma/mma_bt \
              $(AMA_BLE_INCLUDES) \
              -Iservices/ai_voice/protocol/mma/mma_manager \
              -Iservices/ai_voice/protocol/mma/mma_auth \
              -Iservices/ai_voice/protocol/mma/mma_protobuf \
              -Iservices/ai_voice/protocol/mma/mma_stream \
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
              -Iutils/cqueue \
              -Iutils/crc \
              -Iutils/heap  \
              -Iapps/ota \
              -Iservices/ota/ai_ota \
              -Iservices/norflash_api


