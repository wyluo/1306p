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
#include "besnet_nn_layer.hpp"
#include "besnet_test_gru_layer.h"

void besnet_test_gru_layer(custom_allocator *allocator)
{
    // Create model
    besnet::layer::BesnetBaseLayer **layer =
        (besnet::layer::BesnetBaseLayer**)allocator->malloc(1 * sizeof(besnet::layer::BesnetBaseLayer*));
    uint8_t *weight_data = (uint8_t *)allocator->calloc(gru_layer_weight_data_len, sizeof(uint8_t));
    uint8_t *weight_data_orig = weight_data;
    memcpy(weight_data, gru_layer_weight_data, gru_layer_weight_data_len);
    uint8_t *quant_data = (uint8_t *)allocator->calloc(gru_layer_quant_data_len, sizeof(uint8_t));
    uint8_t *quant_data_orig = quant_data;
    memcpy(quant_data, gru_layer_quant_data, gru_layer_quant_data_len);

    uint8_t *io_buffer = (uint8_t*)allocator->calloc(256, sizeof(uint8_t));
    uint8_t *share_buffer = (uint8_t*)allocator->calloc(704, sizeof(uint8_t));
    uint8_t *history_buffer = (uint8_t*)allocator->calloc(64, sizeof(uint8_t));
    uint8_t *history_org = history_buffer;
    float *float_data = (float*)allocator->calloc(64, sizeof(float));
    float input_scale = GRU_LAYER_INPUT_SCALE;
    int32_t input_zp = GRU_LAYER_INPUT_ZP;
    float output_scale = GRU_LAYER_OUTPUT_SCALE;
    int32_t output_zp = GRU_LAYER_OUTPUT_ZP;

    besnet_data_params data_params;
    besnet_data_params_init(1, 1, 4, 16, 1, 4, 4, 8, io_buffer, io_buffer+128,
                            &history_buffer, share_buffer, &data_params);
    layer[0] = new(allocator) besnet::layer::BesnetGRULayer<(besnet_data_type)GRU_LAYER_DATA_TYPE, BESNET_QUANT_PER_TENSOR>(
        besnet_gru_attrs{.num_times = 1,
                         .num_batches = 4,
                         .num_inputs = 16,
                         .num_outputs = 8,
                         .num_layers = 1,
                         .is_bias = true,
                         .reset_state = false},
        data_params, &weight_data, &quant_data);

    // Process
    for (int i = 0; i < 64; i++) {
        float_data[i] = (float)(i % 16 - 8) * 0.1f;
    }
    quant_data_s16(float_data, input_scale, 64, (int16_t *)io_buffer);

    BESNET_GET_TIME_ENTER(1);
    layer[0]->forward(NULL);
    BESNET_GET_TIME_EXIT(1, __func__);
    dequant_data_s16((int16_t *)(io_buffer+128), output_scale, 32, float_data);
    for (int i = 0; i < 32; i++) {
        TRACE(3, "output[%d] = %d.%.8d", (i), (int)float_data[i], (int)((float_data[i]-(int)float_data[i])*100000000));
    }

    // Destroy
    for (int i = 0; i < 1; i++) {
        layer[i]->~BesnetBaseLayer();
        besnet::layer::BesnetBaseLayer::operator delete((void *)layer[i], allocator);
    }
    allocator->free(layer);
    allocator->free(weight_data_orig);
    allocator->free(quant_data_orig);
    allocator->free(io_buffer);
    allocator->free(share_buffer);
    allocator->free(history_org);
    allocator->free(float_data);
}
