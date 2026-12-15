cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))

obj-y := $(patsubst $(cur_dir)%,%,$(wildcard $(cur_dir)test_case/*/*.cpp))
obj-y := $(obj-y:.cpp=.o)
