#include "app_voice_assist_fir_lms_aec_heap.h"
#include "anc_fir_lms_common.h"

#define EXT_HEAP_ENABLE_MULTI_HEAP
#define HEAP_BUFF_SIZE HEAP_BUFF_AEC_SIZE
#include "ext_heap.h"

int32_t anc_aec_heap_init(void *buff)
{
    return ext_heap_init(buff);
}

int32_t anc_aec_heap_deinit(void)
{
    return ext_heap_deinit();
}

custom_allocator *anc_aec_allocator(void)
{
    return &ext_allocator;
}
