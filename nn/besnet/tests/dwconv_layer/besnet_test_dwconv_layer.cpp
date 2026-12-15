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
#include "besnet_test_dwconv_layer.h"

void besnet_test_dwconv_layer(custom_allocator *allocator)
{
    // Create model
    besnet::layer::BesnetBaseLayer **layer =
        (besnet::layer::BesnetBaseLayer**)allocator->malloc(2 * sizeof(besnet::layer::BesnetBaseLayer*));
    uint8_t *weight_data = (uint8_t *)allocator->calloc(dwconv_layer_weight_data_len, sizeof(uint8_t));
    uint8_t *weight_data_orig = weight_data;
    memcpy(weight_data, dwconv_layer_weight_data, dwconv_layer_weight_data_len);
    uint8_t *quant_data = (uint8_t *)allocator->calloc(dwconv_layer_quant_data_len, sizeof(uint8_t));
    uint8_t *quant_data_orig = quant_data;
    memcpy(quant_data, dwconv_layer_quant_data, dwconv_layer_quant_data_len);

    uint8_t *io_buffer = (uint8_t*)allocator->calloc(4096, sizeof(uint8_t));
    uint8_t *share_buffer = (uint8_t*)allocator->calloc(4464, sizeof(uint8_t));
    float *float_data = (float*)allocator->calloc(16*16*4, sizeof(float));
    float input_scale = DWCONV_LAYER_INPUT_SCALE;
    int32_t input_zp = DWCONV_LAYER_INPUT_ZP;
    float output_scale = DWCONV_LAYER_OUTPUT_SCALE;
    int32_t output_zp = DWCONV_LAYER_OUTPUT_ZP;

    besnet_data_params data_params;
    // dwconv1: 1x16x16x4 -> 1x16x16x4, kernel 3x3, stride 1, pad 1
    besnet_data_params_init(1, 16, 16, 4, 1, 16, 16, 4, io_buffer, io_buffer+2048, NULL, share_buffer, &data_params);
    layer[0] = new(allocator) besnet::layer::BesnetDWConvLayer<(besnet_data_type)DWCONV_LAYER_DATA_TYPE, BESNET_QUANT_PER_CHANNEL>(
        besnet_conv_attrs{.kernel_h = 3, .kernel_w = 3, .stride_h = 1, .stride_w = 1,
                          .pad_h = 1, .pad_w = 1, .dilation_h = 1, .dilation_w = 1,
                          .groups = 4, .is_bias = true, .is_relu = true},
        data_params, &weight_data, &quant_data);
    // dwconv2: 1x16x16x4 -> 1x8x8x4, kernel 3x3, stride 2, pad 1
    besnet_data_params_init(1, 16, 16, 4, 1, 8, 8, 4, io_buffer+2048, io_buffer, NULL, share_buffer, &data_params);
    layer[1] = new(allocator) besnet::layer::BesnetDWConvLayer<(besnet_data_type)DWCONV_LAYER_DATA_TYPE, BESNET_QUANT_PER_CHANNEL>(
        besnet_conv_attrs{.kernel_h = 3, .kernel_w = 3, .stride_h = 2, .stride_w = 2,
                          .pad_h = 1, .pad_w = 1, .dilation_h = 1, .dilation_w = 1,
                          .groups = 4, .is_bias = true, .is_relu = false},
        data_params, &weight_data, &quant_data);

    // Process
    for (int i = 0; i < 16*16*4; i++) {
        float_data[i] = 1.f;
    }
    if (DWCONV_LAYER_DATA_TYPE == BESNET_DATA_S8) {
        quant_data_s8(float_data, input_scale, input_zp, 16*16*4, (int8_t *)io_buffer);
    } else {
        quant_data_s16(float_data, input_scale, 16*16*4, (int16_t *)io_buffer);
    }

    BESNET_GET_TIME_ENTER(1);
    layer[0]->forward(NULL);
    layer[1]->forward(NULL);
    BESNET_GET_TIME_EXIT(1, __func__);

    if (DWCONV_LAYER_DATA_TYPE == BESNET_DATA_S8) {
        dequant_data_s8((int8_t *)io_buffer, output_scale, output_zp, 8*8*4, float_data);
    } else {
        dequant_data_s16((int16_t *)io_buffer, output_scale, 8*8*4, float_data);
    }
    for (int i = 0; i < 16; i++) {
        TRACE(3, "output[%d] = %d.%.8d", (i), (int)float_data[i], (int)((float_data[i]-(int)float_data[i])*100000000));
    }

    // Destroy
    for (int i = 0; i < 2; i++) {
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
