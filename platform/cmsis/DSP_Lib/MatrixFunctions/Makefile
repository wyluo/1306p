cur_dir := $(dir $(lastword $(MAKEFILE_LIST)))
ifneq ($(SPEECH_ROM),1)
obj-y := MatrixFunctions.o
else
obj-y += arm_mat_trans_f32.o
endif
obj-y += MatrixFunctionsF16.o
