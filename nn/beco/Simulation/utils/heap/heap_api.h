/***************************************************************************
*
* Copyright 2015-2026 BES.
* All rights reserved. All unpublished rights reserved.
*
* No part of this work may be used or reproduced in any form or by any
* means, or stored in a database or retrieval system, without prior written
* permission of BES.
*
* Use of this work is governed by a license granted by BES.
* This work contains confidential and proprietary information of
* BES. which is protected by copyright, trade secret,
* trademark and other intellectual property rights.
*
****************************************************************************/

#ifndef __SIM_HEAP_API_H__
#define __SIM_HEAP_API_H__

#include <stddef.h>

#include "custom_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Host-simulation heap API.
 *
 * Self-contained replacement for utils/heap/heap_api.h that does not pull in
 * the chip-bound multi-heap implementation. The actual implementation lives in
 * sim_heap.c and is a plain first-fit allocator over a caller-provided buffer.
 *
 *   uint8_t buf[HEAP_BUFF_SIZE];
 *   med_heap_init(buf, HEAP_BUFF_SIZE);
 *   custom_allocator *a = default_allocator();
 *   void *p = a->malloc(n);   // or a->calloc / a->free
 */

void med_heap_init(void *begin_addr, size_t size);

void *med_malloc(size_t size);
void *med_calloc(size_t nmemb, size_t size);
void med_free(void *p);

#ifdef __cplusplus
}
#endif

#endif /* __SIM_HEAP_API_H__ */
