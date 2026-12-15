cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

#***********************************
# Version Information
#***********************************
BTH_VERSION_DATE := $(shell git -C $(cur_dir) log -1 --format="%cd" --date=format:"%a %b %d %H:%M:%S %Y %z" 2>/dev/null | sed 's/ /_/g' || echo "unknown")
BTH_VERSION_COMMIT := $(shell git -C $(cur_dir) rev-parse HEAD || echo "unknown")
KBUILD_CPPFLAGS += -DBTH_VERSION=\"Date:$(BTH_VERSION_DATE)\ Commit:$(BTH_VERSION_COMMIT)\"

#***********************************
# Add configuration
#***********************************
export BTHOST_CONFIG_PRIVATE := 1
include $(cur_dir)/config.mk

#***********************************
# Build source code
#***********************************
ifeq ($(BUILD_BTH_ROM),1)
obj-y += host/src/stack/
else
obj-y := host/

ifeq ($(BTHOST_MIDDLEWARE),)
obj-y += apps/
else
ifneq ($(BT_FRAMEWORK),)
obj-y += apps/
endif
endif
endif
