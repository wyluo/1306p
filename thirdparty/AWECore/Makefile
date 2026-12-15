cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.S))
obj_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.c))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.cpp))

obj-y := $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

ifeq ($(AUDIO_WAVER_ENABLE),1)
AWECORE_LIB_NAME := libAWECore
LIB_BIN_DIR := lib/thirdparty/AWECore
obj-y += $(AWECORE_LIB_NAME).a
endif

ccflags-y :=

# ---- Build options ----
AWE_BLOCK_SIZE ?= 32
AWE_DUAL_CORE_LAYOUT_ENABLE ?= 0
AWE_LOAD_DUALCORE_TEST_PROJECT ?= 0
AWE_LOAD_CUSTOM_PROJECT ?= 0
AWE_LOCK_SYSFREQ_208M ?= 0

ccflags-y += -DAWE_BLOCK_SIZE=$(AWE_BLOCK_SIZE)

ifeq ($(AWE_LOCK_SYSFREQ_208M),1)
ccflags-y += -DAWE_LOCK_SYSFREQ_208M
endif

ifeq ($(AWE_DUAL_CORE_LAYOUT_ENABLE),1)
ifneq ($(AWE_LOAD_DUALCORE_TEST_PROJECT),1)
$(error AWE_DUAL_CORE_LAYOUT_ENABLE requires AWE_LOAD_DUALCORE_TEST_PROJECT=1)
endif
ccflags-y += -DAWE_DUAL_CORE_LAYOUT_ENABLE
endif

# ---- AWB project selection ----
ifeq ($(AWE_LOAD_DUALCORE_TEST_PROJECT),1)
ifneq ($(AWE_LOAD_CUSTOM_PROJECT),1)
obj-y += dualcore_test/
ccflags-y += -DAWE_LOAD_DUALCORE_TEST_PROJECT
ccflags-y += -Ithirdparty/AWECore/dualcore_test
else
$(error AWE_LOAD_DUALCORE_TEST_PROJECT and AWE_LOAD_CUSTOM_PROJECT are mutually exclusive)
endif
else ifeq ($(AWE_LOAD_CUSTOM_PROJECT),1)
obj-y += passThrough/
ccflags-y += -DAWE_LOAD_CUSTOM_PROJECT
else
obj-y += biquad_test_code/
endif

# ---- Include paths ----
ccflags-y += \
	-Iutils/kfifo \
	-Iapps/common \
	-Iutils/heap \
	-Iplatform/drivers/cp_accel \
	-Iservices/norflash_api \
	-Ithirdparty/AWECore/Include \
	-Iutils/stream_mcps
