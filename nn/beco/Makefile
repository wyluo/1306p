cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

BECO_ROOT := $(cur_dir)

ifneq ($(wildcard $(BECO_ROOT)Source),)
obj-y := Source/
else
LIB_BIN_DIR := nn/beco/libs
endif

ifeq ($(CPU),m55)
BECO_LIB_NAME := lib_beco_$(CPU)
else

ifneq ($(filter $(CHIP), best1306 best1603), )
BECO_LIB_NAME := lib_beco_fixed_$(CPU)
else ifneq ($(filter $(CHIP), best1501), )
BECO_LIB_NAME := lib_beco_v10_$(CPU)
else ifneq ($(filter $(CHIP), best1501p best1502 best1600), )
BECO_LIB_NAME := lib_beco_v11_$(CPU)
else ifneq ($(filter $(CHIP), best1306p best1502p best1503 best1503p best1307p best1307ph best2007hs), )
BECO_LIB_NAME := lib_beco_v14cp_$(CPU)
else
BECO_LIB_NAME := lib_beco_v14_$(CPU)
endif

endif # ifeq ($(CPU),m55)

$(BECO_LIB_NAME)-y := $(obj-y)
obj-y := $(BECO_LIB_NAME).a


ifeq ($(BECO_TEST),1)
obj-y += Tests/
endif

subdir-ccflags-y := $(NN_INCLUDES)
