cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

#***********************************
# Build source
#***********************************
ifeq ($(BT_FRAMEWORK), 1)
obj-y += src/framework/
export BTHOST_MIDDLEWARE ?= LOCAL
endif

ifneq ($(BTHOST_MIDDLEWARE),)
obj-y += src/middleware/
else
obj-y += src/service/
endif

ifneq ($(BTH_IN_ROM), 1)
obj-y += src/stack/
endif
