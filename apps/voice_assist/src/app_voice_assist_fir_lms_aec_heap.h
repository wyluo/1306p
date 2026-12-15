#ifndef APP_VOICE_ASSIST_FIR_LMS_AEC_HEAP_H
#define APP_VOICE_ASSIST_FIR_LMS_AEC_HEAP_H

#include <stdint.h>
#include "custom_allocator.h"

#define HEAP_BUFF_AEC_SIZE (14 * 1024 * FIR_CHANNEL_NUM * (FIR_IIR_LMS_CAPTURE_SAMPLE_RATE / 16000))

int32_t anc_aec_heap_init(void *buff);

int32_t anc_aec_heap_deinit(void);

custom_allocator *anc_aec_allocator(void);

#endif
