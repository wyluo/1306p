
#ifndef __APP_MMA_AUTH_H__
#define __APP_MMA_AUTH_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "plat_types.h"
#include "app_mma_handle.h"
#include "app_mma_opcode.h"

typedef struct
{
   uint32_t imageInfoOffset;
   uint16_t imageInfoLen;
} __attribute__ ((__packed__))MMA_OTA_INFO_RSP_T;

typedef struct
{
   bool     otaFail;
   uint32_t imageBlockOffset;
   uint16_t imageBlockLen;
} __attribute__ ((__packed__))MMA_OTA_OFFSET_RSP_T;


#ifdef __cplusplus
}
#endif
#endif
