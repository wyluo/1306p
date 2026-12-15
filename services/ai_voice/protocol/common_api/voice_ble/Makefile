cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj_s := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.S))
obj_c := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.c))
obj_cpp := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.cpp))

obj-y := $(obj_c:.c=.o) $(obj_s:.S=.o) $(obj_cpp:.cpp=.o)

subdir-ccflags-y += \
	-Iapps/key \
	-Iapps/main \
	-Iservices/bt_app/ \
        -Iservices/bt_app/a2dp_codecs/include \
	$(BLUETOOTH_ADAPTER_INCLUDES) \
	-Iservices/app_ai/inc \
	-Iservices/ai_voice/manager \
	-Iservices/ai_voice/transport \
	-Iservices/ai_voice/protocol/common_api/voice_gatt \
	-Iservices/ai_voice/protocol/common_api/voice_manager \
	-Iutils/cqueue
	
