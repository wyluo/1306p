cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj-y := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)layers/src/*.c $(cur_dir)layers/src/*.cpp))
obj-y := $(obj-y:.c=.o)
obj-y := $(obj-y:.cpp=.o)

ifeq ($(BESNET_TEST),1)
obj-y += tests/
endif

subdir-ccflags-y := -Inn/besnet/kernels \
                    -Inn/besnet/layers \
                    -Iutils/heap

C++_ONLY_FLAGS += -std=gnu++17

ifeq ($(BESNET_USE_BECO),1)
subdir-ccflags-y += $(NN_INCLUDES)
endif

ifeq ($(BESNET_USE_CMSIS),1)
subdir-ccflags-y += $(NN_INCLUDES)
endif

ifeq ($(BESNET_USE_HIFI),1)
subdir-ccflags-y += $(HIFI_NN_INCLUDE) $(HIFI_DSP_INCLUDE)
endif
