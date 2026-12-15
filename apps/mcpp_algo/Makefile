cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_c := app_mcpp_algo.c app_mcpp_algo_demo.c

ifneq ($(MCPP_SPEECH_ALGO),)
obj_c += app_mcpp_algo_call_$(MCPP_SPEECH_ALGO).c
endif

ifneq ($(MCPP_AUDIO_ALGO),)
obj_c += app_mcpp_algo_audio_$(MCPP_AUDIO_ALGO).c
endif

ifeq ($(MCPP_KWS_ALGO),1)
obj_c += app_mcpp_algo_kws.c
endif

ifeq ($(FIR_ADAPT_ANC_DSP),$(APP_MCPP_CLI))
obj_c += app_mcpp_algo_voice_assist.c
endif

ifeq ($(USB_AUDIO_SPEECH),1)
obj_c += app_mcpp_algo_usb_audio.c
endif

obj-y := $(obj_c:.c=.o)

subdir-ccflags-y += -Iplatform/hal \
                    -Iapps/common \
                    -Iapps/anc/inc \
                    -Iapps/audioplayers \
                    -Iplatform/hifi/include/ \
                    -Iinclude/cmsis_dsp \
                    -Iinclude/cmsis_nn \
                    -Iutils/heap \
                    -Iutils/kfifo \
                    -Iutils/simo_fifo \
                    -Iutils/stream_mcps \
                    -Iservices/mcpp \
                    -Iservices/audio_dump/include \
                    -Iservices/nv_section/aud_section \
                    -Iservices/nv_section/include \
                    -Iapps/anc_assist/inc\
                    -Iapps/voice_assist/inc \
                    -Iapps/anc_assist/src/assist \
                    -Iapps/anc/inc \
                    -Iapps/anc/src \
                    -Iapps/anc_assist/inc \
                    -Iapps/anc_assist/src \
                    -Iapps/app_rpc/rpc_bth_dsp \
                    -Iapps/app_rpc/rpc_m55_dsp \
                    -Iapps/app_rpc/rpc_m55_bth \
                	-Imultimedia/inc \
                    $(AUDIO_ALGORITHMS_INCLUDES) \
                    -Imultimedia/algorithms/src/speech/src/process/common/inc \
                    $(CODEC_DSP_INCLUDES) \
                    -Iutils/anc_fir_coeff_config \
                    -Itests/sensor_hub/core
