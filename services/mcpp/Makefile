cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_c := app_mcpp.c mcpp_fifo.c

mcpp_server_obj = mcpp_server.c mcpp_srv_heap.c
mcpp_server_coprocessor_obj = mcpp_server_cp.c
mcpp_cli_obj = mcpp_client.c
mcpp_cmd_obj = mcpp_cmd.c

core_map_BTH        := mcpp_core_bth.c
core_map_M55        := mcpp_core_m55.c
core_map_SENS       := mcpp_core_sens.c
core_map_CP_SUBSYS  := mcpp_core_cp_subsys.c
core_map_CP_SUBSYS1 := mcpp_core_cp_subsys1.c
core_map_CP_SUBSYS2 := mcpp_core_cp_subsys2.c
core_map_BT_HOST    := mcpp_core_bt_host.c

obj_c += $(core_map_$(APP_MCPP_CLI))

ifndef core_map_$(APP_MCPP_CLI)
$(error Unknown APP_MCPP_CLI value: $(APP_MCPP_CLI))
endif

ifeq ($(or $(filter 1,$(MCPP_CLI_SIMPLE_COMPILATION)),$(filter 1,$(MCPP_SRV_CORE_SIMPLE_COMPILATION))),)
obj_c += $(mcpp_cli_obj)
endif

ifneq ($(MCPP_CMD_SIMPLE_COMPILATION),1)
obj_c += $(mcpp_cmd_obj)
endif

ifeq ($(MCPP_COPROCESSOR_FLAG),1)
obj_c += $(mcpp_server_coprocessor_obj)
endif

ifneq ($(APP_MCPP_SRV),)
obj_c += $(mcpp_server_obj)
endif

obj-y := $(obj_c:.c=.o)

subdir-ccflags-y += -Iplatform/hal \
                    -Iapps/common \
                    -Iapps/audioplayers \
                    -Iapps/dsp_m55 \
                    -Iapps/cross_core_common \
                    -Iapps/dsp_hifi4 \
                    -Iapps/dsp_bt_host \
                    -Iapps/sensorhub \
                    -Iapps/app_rpc \
                    -Iapps/anc/inc \
                    -Iapps/anc/src \
                    -Iapps/anc_assist/inc \
                    -Iapps/anc_assist/src \
                    -Iapps/voice_assist/inc \
                    -Iapps/app_rpc/rpc_bth_dsp \
                    -Iapps/app_rpc/rpc_m55_dsp \
                	-Imultimedia/inc \
                    $(AUDIO_ALGORITHMS_INCLUDES) \
                    -Imultimedia/algorithms/src/speech/src/process/common/inc \
                    $(CODEC_DSP_INCLUDES) \
                    -Iplatform/hifi/include/ \
                    -Iutils/heap \
                    -Iutils/kfifo \
                    -Iutils/mfifo \
                    -Iutils/stream_mcps \
                    -Iutils/anc_fir_coeff_config\
                    -Iinclude/cmsis_dsp \
                    -Iservices/norflash_api \
                    -Iservices/nv_section/aud_section \
                    -Iservices/nv_section/include \
                    -Iservices/audio_dump/include \
                    -Iplatform/drivers/sensor_hub \
                    -Itests/sensor_hub/core \
                    -Iplatform/drivers/bt_host \
                    -Iplatform/drivers/hifi4 \
                    -Iplatform/drivers/cp_subsys \
                    -Iplatform/drivers/cp_subsys1 \
                    -Iplatform/drivers/cp_subsys2 \
                    -Iplatform/drivers/cp_accel

ifeq ($(DSP_HIFI4_TRC_TO_MCU),1)
CFLAGS_mcpp_core_bth.o += -DDSP_HIFI4_TRC_TO_MCU
ifeq ($(RMT_TRC_IN_MSG_CHAN),1)
CFLAGS_mcpp_core_bth.o += -DRMT_TRC_IN_MSG_CHAN
endif
endif
