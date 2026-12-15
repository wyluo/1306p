cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

export SUPPORT_DYNAMIC_MULTIPOINT ?= 0
ifeq ($(SUPPORT_DYNAMIC_MULTIPOINT),1)
KBUILD_CPPFLAGS += -DSUPPORT_DYNAMIC_MULTIPOINT
endif

export HEARABLE_CTRL_ENABLED ?= 0
ifeq ($(HEARABLE_CTRL_ENABLED),1)
KBUILD_CPPFLAGS += -DHEARABLE_CTRL_ENABLED
endif

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/*.S))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/gfps.cpp))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/gfps_ble.cpp))
obj_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/gfps_rfcomm.cpp))

obj_lib_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/gfps_crypto.c))
obj_lib_cpp += $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)src/gfps_sass.cpp))
#CRYPTO_LIB_NAME := libgfps_crypto
#$(CRYPTO_LIB_NAME)-y := $(obj_c:.c=.o)

libgfps_crypto-y := $(obj_lib_c:.c=.o) $(obj_lib_cpp:.cpp=.o)
obj-y := libgfps_crypto.a
obj-y += $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

subdir-ccflags-y += \
    $(BLUETOOTH_ADAPTER_INCLUDES) \
    $(BES_MULTIMEDIA_INCLUDES) \
    -Iservices/gfps/inc \
    -Iutils/cqueue \
    -Iutils/encrypt \
    -Iplatform/drivers/bt \
    -Iplatform/drivers/ana \
    -Iapps/key \
    -Iapps/main \
    -Iservices/audio_manager/inc \
    -Iservices/audio_bt \
    -Iutils/hwtimer_list \
    -Iservices/nv_section/customparam_section \
    -Iutils/hsm

ifeq ($(BESUI_TWS_EN),1)
subdir-ccflags-y += -Iapps/besui
ccflags-y += -Iapps/besui/tws_ui
endif
ifeq ($(BESUI_STEREO_EN),1)
subdir-ccflags-y += -Iapps/besui \
		  	        -Iapps/besui/stereo_ui
endif



