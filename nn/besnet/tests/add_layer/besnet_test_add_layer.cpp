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
#include "besnet_test_add_layer.h"

void besnet_test_add_layer(custom_allocator *allocator)
{
    // Create model
    besnet::layer::BesnetBaseLayer **layer =
        (besnet::layer::BesnetBaseLayer**)allocator->malloc(3 * sizeof(besnet::layer::BesnetBaseLayer*));
    uint8_t *weight_data = (uint8_t *)allocator->calloc(add_layer_weight_data_len, sizeof(uint8_t));
    uint8_t *weight_data_orig = weight_data;
    memcpy(weight_data, add_layer_weight_data, add_layer_weight_data_len);
    uint8_t *quant_data = (uint8_t *)allocator->calloc(add_layer_quant_data_len, sizeof(uint8_t));
    uint8_t *quant_data_orig = quant_data;
    memcpy(quant_data, add_layer_quant_data, add_layer_quant_data_len);

    uint8_t *io_buffer = (uint8_t*)allocator->calloc(192, sizeof(uint8_t));
    uint8_t *share_buffer = (uint8_t*)allocator->calloc(256, sizeof(uint8_t));
    float *float_data = (float*)allocator->calloc(32, sizeof(float));
    float input_scale = ADD_LAYER_INPUT_SCALE;
    int32_t input_zp = ADD_LAYER_INPUT_ZP;
    float output_scale = ADD_LAYER_OUTPUT_SCALE;
    int32_t output_zp = ADD_LAYER_OUTPUT_ZP;

    besnet_data_params data_params;
    // fc1: 16 -> 32
    besnet_data_params_init(1, 1, 1, 16, 1, 1, 1, 32, io_buffer, io_buffer+64, NULL, share_buffer, &data_params);
    layer[0] = new(allocator) besnet::layer::BesnetFCLayer<(besnet_data_type)ADD_LAYER_DATA_TYPE, BESNET_QUANT_PER_TENSOR>(
        besnet_fc_attrs{.is_bias = true, .is_relu = false}, data_params, &weight_data, &quant_data);
    // fc2: 16 -> 32
    besnet_data_params_init(1, 1, 1, 16, 1, 1, 1, 32, io_buffer, io_buffer+128, NULL, share_buffer, &data_params);
    layer[1] = new(allocator) besnet::layer::BesnetFCLayer<(besnet_data_type)ADD_LAYER_DATA_TYPE, BESNET_QUANT_PER_TENSOR>(
        besnet_fc_attrs{.is_bias = true, .is_relu = false}, data_params, &weight_data, &quant_data);
    // add
    besnet_data_params_init(1, 1, 1, 32, 1, 1, 1, 32, io_buffer+64, io_buffer+128, NULL, share_buffer, &data_params);
    layer[2] = new(allocator) besnet::layer::BesnetAddLayer<(besnet_data_type)ADD_LAYER_DATA_TYPE>(
        false, data_params, &weight_data, &quant_data);

    // Process
    for (int i = 0; i < 16; i++) {
        float_data[i] = 1.f;
    }
    if (ADD_LAYER_DATA_TYPE == BESNET_DATA_S8) {
        quant_data_s8(float_data, input_scale, input_zp, 16, (int8_t *)io_buffer);
    } else {
        quant_data_s16(float_data, input_scale, 16, (int16_t *)io_buffer);
    }

    BESNET_GET_TIME_ENTER(1);
    layer[0]->forward(NULL);
    layer[1]->forward(NULL);
    layer[2]->forward(NULL);
    BESNET_GET_TIME_EXIT(1, __func__);
    if (ADD_LAYER_DATA_TYPE == BESNET_DATA_S8) {
        dequant_data_s8((int8_t *)(io_buffer+128), output_scale, output_zp, 32, float_data);
    } else {
        dequant_data_s16((int16_t *)(io_buffer+128), output_scale, 32, float_data);
    }
    for (int i = 0; i < 32; i++) {
        TRACE(3, "output[%d] = %d.%.8d", (i), (int)float_data[i], (int)((float_data[i]-(int)float_data[i])*100000000));
    }

    // Destroy
    for (int i = 0; i < 3; i++) {
        layer[i]->~BesnetBaseLayer();
        besnet::layer::BesnetBaseLayer::operator delete((void *)layer[i], allocator);
    }
    allocator->free(layer);
    allocator->free(weight_data_orig);
    allocator->free(quant_data_orig);
    allocator->free(io_buffer);
    allocator->free(share_buffer);
    allocator->free(float_data);
}
