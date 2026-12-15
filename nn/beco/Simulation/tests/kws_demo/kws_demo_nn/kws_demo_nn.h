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

#ifndef __KWS_DEMO_NN_H__
#define __KWS_DEMO_NN_H__

#include "custom_allocator.h"

struct KwsDemoNNState_;
typedef struct KwsDemoNNState_ KwsDemoNNState;

#ifdef __cplusplus
extern "C" {
#endif

KwsDemoNNState *kws_demo_nn_create(custom_allocator *allocator);
void kws_demo_nn_run(KwsDemoNNState *st, float *input, float* ouput);
void kws_demo_nn_reset(KwsDemoNNState *st);
void kws_demo_nn_destroy(KwsDemoNNState *st);

#ifdef __cplusplus
}
#endif

#endif


