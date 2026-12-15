#ifndef __HM_ADAPT_THREAD_SEND_H__
#define __HM_ADAPT_THREAD_SEND_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t hm_adapt_send_message(uint32_t   id,
                                     uint32_t   param0,
                                     uint32_t   param1,
                                     uint32_t   param2,
                                     uint32_t   param3);

#define HM_ADAPT_SEND_MESSAGE_0(id) \
    hm_adapt_send_message(id, 0, 0, 0, 0)
#define HM_ADAPT_SEND_MESSAGE_1(id, param0) \
    hm_adapt_send_message(id, param0, 0, 0, 0)
#define HM_ADAPT_SEND_MESSAGE_2(id, param0, param1) \
    hm_adapt_send_message(id, param0, param1, 0, 0)
#define HM_ADAPT_SEND_MESSAGE_3(id, param0, param1, param2) \
    hm_adapt_send_message(id, param0, param1, param2, 0)
#define HM_ADAPT_SEND_MESSAGE_4(id, param0, param1, param2, param3) \
    hm_adapt_send_message(id, param0, param1, param2, param3)

#define HM_ADAPT_PARAM_2_8BITS_TO_16BITS(low, high)   ((high << 8) | (low))

#ifdef __cplusplus
}
#endif

#endif /* __HM_ADAPT_THREAD_SEND_H__ */
