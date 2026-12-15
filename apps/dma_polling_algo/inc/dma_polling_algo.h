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
#ifndef __DMA_POLLING_ALGO_H__
#define __DMA_POLLING_ALGO_H__

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DMA_POLLING_CONCAT2(a, b)       a##b
#define DMA_POLLING_CONCAT(a, b)        DMA_POLLING_CONCAT2(a, b)

#define DMA_POLLING_STRINGIFY2(x)       #x
#define DMA_POLLING_STRINGIFY(x)        DMA_POLLING_STRINGIFY2(x)

/* DECLARE: prototype for the algo headers; REGISTER: definition for the
 * algo .c files. `arg` names the bool parameter explicitly so its origin
 * is visible at the definition site instead of being hidden in the macro */
#define DMA_POLLING_ALGO_DECLARE(name) \
    int32_t DMA_POLLING_CONCAT(dma_polling_algo_, DMA_POLLING_CONCAT(name, _register_cb))(bool en)

#define DMA_POLLING_ALGO_REGISTER(name, arg) \
    int32_t DMA_POLLING_CONCAT(dma_polling_algo_, DMA_POLLING_CONCAT(name, _register_cb))(bool arg)

#define DMA_POLLING_ALGO_FUNC(name)     DMA_POLLING_CONCAT(dma_polling_algo_, DMA_POLLING_CONCAT(name, _register_cb))

/* used in the algo .c files: DMA_POLLING_SELECTED(<algo>) expands to the
 * build time -DDMA_POLLING_<ALGO> selector flag; DMA_POLLING_STRINGIFY /
 * DMA_POLLING_CHECK serve the IS_ALGO_SELECTED / .name initializers there */
#define DMA_POLLING_SELECTED(name)      DMA_POLLING_CONCAT(DMA_POLLING_ALGO_, name)
#define DMA_POLLING_CHECK(x)            (x)

/* object-like macro expanding to the build-selected register callback;
 * fail early at preprocessing time instead of a mangled link error */
#if defined(DMA_POLLING_ON_DSP) && !defined(DMA_POLLING_ALGO)
#error "DMA_POLLING_ALGO is not defined: pass -DDMA_POLLING_ALGO=<name> (e.g. anc)"
#endif

#define DMA_CUR_REGISTER_CB       DMA_POLLING_ALGO_FUNC(DMA_POLLING_ALGO)

int32_t dma_polling_algo_user_init(void);

#ifdef __cplusplus
}
#endif

#endif
