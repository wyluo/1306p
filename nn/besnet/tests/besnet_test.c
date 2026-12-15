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

#include "besnet_test.h"

#define BESNET_TEST_HEAP_BUFF_SIZE  (150*1024)
static uint8_t besnet_test_heap_buff[BESNET_TEST_HEAP_BUFF_SIZE];
#include "heap_api.h"

void besnet_test(void)
{
    TRACE(3, "========== %s START ==========", __func__);
    // Init buffer
    med_heap_init(besnet_test_heap_buff, BESNET_TEST_HEAP_BUFF_SIZE);
    custom_allocator *allocator = default_allocator();

    besnet_test_fc_layer(allocator);
    besnet_test_conv_layer(allocator);
    besnet_test_dwconv_layer(allocator);
    besnet_test_add_layer(allocator);
    besnet_test_mul_layer(allocator);
    besnet_test_prelu_layer(allocator);
    besnet_test_instant_layernorm_layer(allocator);
    besnet_test_gru_layer(allocator);
    TRACE(3, "========== %s END ==========", __func__);
}
