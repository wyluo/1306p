
cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.S))
obj_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.c))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_config.cpp))
obj_c += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)findmy_api/*.c))

obj_lib_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_crypto.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_config_ctrl_point.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_debug_ctrl_point.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_non_owner_ctrl_point.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_pair_ctrl_point.cpp))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/findmy_paired_owner_ctrl_point.cpp))

libfindmy_crypto-y := $(obj_lib_c:.c=.o) $(obj_lib_cpp:.cpp=.o)
obj-y := libfindmy_crypto.a
obj-y += $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

subdir-ccflags-y += \
    $(BLUETOOTH_ADAPTER_INCLUDES) \
    -Ithirdparty/ios-find-my/inc \
    -Ithirdparty/ios-find-my/findmy_api \
    -Iutils/cqueue \
    -Iutils/encrypt \
    -Imultimedia/inc/audio/codec/sbc/inc \
    -Iplatform/drivers/bt \
    -Iapps/key \
    -Iapps/main \
    -Iapps/common \
    -Iapps/battery \
    -Iservices/audio_manager \
    -Iservices/audio_bt \
    -Iutils/kfifo \
    -Iutils/hwtimer_list \
    -Iplatform/drivers/ana \
    -Iservices/norflash_api \
    -Iservices/nv_section/factory_section \
    -Iutils/heap \
    -Iutils/mbedtls/include/ \
    -Iutils/mbedtls/include/mbedtls \
    -Iutils/mbedtls/library \
    -Iutils/mbedtls/include/psa \
    -Iutils/hsm

