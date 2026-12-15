cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj-y += bta_apps/config/

ifeq ($(CUSTOMER_ADAPTER_HM_SUPPORT),1)
ifneq (,$(findstring EARBUDS,$(BT_SVC_FW_PRODUCT))$(findstring HEADSET,$(BT_SVC_FW_PRODUCT)))
obj-y += bta_apps/adapter/hm/earphone/
endif
endif # CUSTOMER_ADAPTER_HM_SUPPORT

ifneq (,$(findstring EARBUDS,$(BT_SVC_FW_PRODUCT)))
ifneq ($(wildcard $(cur_dir)bta_apps/earbuds/Makefile),)
obj-y += bta_apps/earbuds/
obj-y += bta_apps/deprecated/
endif

ifeq ($(CUSTOMER_ADAPTER_VV_SUPPORT),1)
obj-y += bta_apps/adapter/vivo/earbuds/
endif

ifeq ($(CUSTOMER_ADAPTER_OPPO_SUPPORT),1)
obj-y += bta_apps/adapter/oppo/earbuds/
endif
endif  # EARBUDS

ifneq (,$(findstring DONGLE,$(BT_SVC_FW_PRODUCT)))
ifneq ($(wildcard $(cur_dir)bta_apps/dongle/Makefile),)
obj-y += bta_apps/dongle/
endif
endif

ifneq (,$(findstring SOUND,$(BT_SVC_FW_PRODUCT)))
ifneq ($(wildcard $(cur_dir)bta_apps/sound/Makefile),)
obj-y += bta_apps/sound/
endif
endif

ifneq (,$(findstring HEADSET,$(BT_SVC_FW_PRODUCT)))
ifneq ($(wildcard $(cur_dir)bta_apps/headset/Makefile),)
obj-y += bta_apps/headset/
obj-y += bta_apps/deprecated/
endif
endif

ifneq (,$(findstring BLE_ONLY,$(BT_SVC_FW_PRODUCT)))
ifneq ($(wildcard $(cur_dir)bta_apps/ble_only/Makefile),)
obj-y += bta_apps/ble_only/
endif
endif
