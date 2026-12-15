cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj-y := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)*.c $(cur_dir)*.cpp))
obj-y := $(obj-y:.c=.o)
obj-y := $(obj-y:.cpp=.o)

obj-y += besnet_layer/src/
obj-y += kws_demo_nn/
obj-y += mfcc/

subdir-ccflags-y := $(NN_INCLUDES) \
					-Itests/kws_demo \
					-Itests/kws_demo/kws_demo_nn \
					-Itests/kws_demo/besnet_layer/inc \
					-Itests/kws_demo/mfcc
subdir-ccflags-y += -DDATA_TYPE_S8
