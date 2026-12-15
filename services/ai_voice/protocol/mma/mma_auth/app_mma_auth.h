
#ifndef __APP_MMA_AUTH_H__
#define __APP_MMA_AUTH_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "plat_types.h"
#include "app_mma_handle.h"
#include "app_mma_opcode.h"

typedef enum{
    MMA_CERT_RANDOM,
    MMA_CERT_RESULT,
    MMA_RESULT_PASS,

    MMA_AUTH_INVAILD
}AuthCmd;


void app_mma_auth_handler(APP_MMA_OPCODE_E opcode, MMA_PACKET_T* ptrParam, uint16_t paramLen,uint8_t device_id);


#ifdef __cplusplus
}
#endif
#endif
