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

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "hal_trace.h"

#include "kws_demo_nn.h"
#include "model_weights.h"
#include "besnet_nn_layer.hpp"
#include "arm_math.h"
#include "arm_nnfunctions.h"
#include "beco_nn/beco_nnsupportfunctions.h"

struct KwsDemoNNState_
{
    custom_allocator *allocator;

    uint8_t *weight_data;
    uint8_t *quant_data;
    uint8_t *share_buffer;
    uint32_t share_buffer_len;
    uint8_t *history_buffer;
    uint32_t history_buffer_len;
    uint8_t *transpose_buffer;
    void     *ctx_buffer;

    float input_scale;
    int32_t input_zp;
    float output_scale;
    int32_t output_zp;

    besnet::BesnetBaseLayer **layer;
};

static void CNNBlock_init(besnet::BesnetBaseLayer **base_layer,
                          const uint8_t *&weights_data,
                          const uint8_t *&quant_data,
                          io_data_type *io_buffer,
                          io_data_type *&history_buffer,
                          void *ctx_buffer,
                          custom_allocator *allocator,
                          int &layer_index,
                          int input_dim)
{
    besnet::BesnetDataParams data_params;

    // hidden1
    base_layer[layer_index] = new(allocator) besnet::BesnetFCLayer(1, input_dim, NHID1,
                                                                   true, true, false, &weights_data,
                                                                   &quant_data, ctx_buffer);
    besnet_data_params_init(&data_params, 1, 1, 1, input_dim,
                            1, 1, 1, NHID1,
                            io_buffer, io_buffer+MAX_DATA_LEN, &history_buffer);
    base_layer[layer_index]->create(&data_params);
    layer_index++;

    // hidden2
    base_layer[layer_index] = new(allocator) besnet::BesnetFCLayer(1, NHID1, NHID2,
                                                                   false, false, false, &weights_data,
                                                                   &quant_data, ctx_buffer);
    besnet_data_params_init(&data_params, 1, 1, 1, NHID1,
                            1, 1, 1, NHID2,
                            io_buffer+MAX_DATA_LEN, io_buffer, &history_buffer);
    base_layer[layer_index]->create(&data_params);
    layer_index++;

    // cnn
    base_layer[layer_index] = new(allocator) besnet::BesnetFCLayer(1, KERNEL_SIZE*NHID2, NHID2,
                                                                   false, false, true,
                                                                   &weights_data, &quant_data, ctx_buffer);
    besnet_data_params_init(&data_params, 1, 1, KERNEL_SIZE, NHID2,
                            1, 1, 1, NHID2,
                            io_buffer+MAX_DATA_LEN, io_buffer, &history_buffer);
    base_layer[layer_index]->create(&data_params);
    layer_index++;

    // add
    base_layer[layer_index] = new(allocator) besnet::BesnetAddLayer(NHID2, false,
                                                                    &weights_data, &quant_data, ctx_buffer);
    besnet_data_params_init(&data_params, 1, 1, 1, NHID2,
                            1, 1, 1, NHID2,
                            io_buffer+MAX_DATA_LEN, io_buffer, &history_buffer);
    base_layer[layer_index]->create(&data_params);
    layer_index++;
}

static void kws_nn_model_init(besnet::BesnetBaseLayer **base_layer,
                              const uint8_t *weights_data,
                              const uint8_t *quant_data,
                              io_data_type *io_buffer,
                              io_data_type *history_buffer,
                              void *ctx_buffer,
                              custom_allocator *allocator)
{
    int layer_index = 0;
    // CNNBlock 0
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NINP);

    // CNNBlock 1
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);

    // CNNBlock 2
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);

    // CNNBlock 3
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);

    // CNNBlock 4
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);

    // CNNBlock 5
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);

    // CNNBlock 6
    CNNBlock_init(base_layer, weights_data, quant_data, io_buffer, history_buffer,
                  ctx_buffer, allocator, layer_index, NHID2);
    
    besnet::BesnetDataParams data_params;
    // output
    base_layer[layer_index] = new(allocator) besnet::BesnetFCLayer(1, NHID2, NVOCAB,
                                                                   true, false, false, &weights_data,
                                                                   &quant_data, ctx_buffer);
    besnet_data_params_init(&data_params, 1, 1, 1, NHID2,
                            1, 1, 1, NVOCAB,
                            io_buffer, io_buffer+MAX_DATA_LEN, &history_buffer);
    base_layer[layer_index]->create(&data_params);
    layer_index++;
}

void kws_nn_model_deinit(besnet::BesnetBaseLayer **layer,
                         uint16_t num_layers,
                         custom_allocator* allocator)
{
    for(int i = 0; i < num_layers; i++) {
        layer[i]->~BesnetBaseLayer();
        besnet::BesnetBaseLayer::operator delete((void *)layer[i], allocator);
    }

    allocator->free(layer);
}

KwsDemoNNState *kws_demo_nn_create(custom_allocator *allocator)
{
    KwsDemoNNState *st = (KwsDemoNNState *)allocator->malloc(sizeof(KwsDemoNNState));
    st->allocator = allocator;
    st->layer = (besnet::BesnetBaseLayer**)allocator->malloc(LAYER_NUM * sizeof(besnet::BesnetBaseLayer*));

    st->weight_data = (uint8_t *)allocator->calloc(kws_demo_model_weights_data_len, sizeof(uint8_t));
    memcpy(st->weight_data, kws_demo_model_weights_data, kws_demo_model_weights_data_len);
    st->quant_data = (uint8_t *)allocator->calloc(kws_demo_model_quant_data_len, sizeof(uint8_t));
    memcpy(st->quant_data, kws_demo_model_quant_data, kws_demo_model_quant_data_len);

    st->share_buffer_len = 2*MAX_DATA_LEN*sizeof(io_data_type);
    st->share_buffer = (uint8_t*)allocator->calloc(st->share_buffer_len, sizeof(uint8_t));
    st->history_buffer_len = NLAYER*NHID2*(KERNEL_SIZE-1)*sizeof(io_data_type);
    st->history_buffer = (uint8_t*)allocator->calloc(st->history_buffer_len, sizeof(uint8_t));
    st->transpose_buffer = (uint8_t*)allocator->calloc(MAX_DATA_LEN, sizeof(uint8_t));
    st->ctx_buffer = allocator->calloc(2048, sizeof(uint8_t));

    st->input_scale = INPUT_SCALE;
    st->input_zp = INPUT_ZP;
    st->output_scale = OUTPUT_SCALE;
    st->output_zp = OUTPUT_ZP;

    kws_nn_model_init(st->layer, st->weight_data, st->quant_data, (io_data_type*)st->share_buffer,
                      (io_data_type*)st->history_buffer, st->ctx_buffer, allocator);
    kws_demo_nn_reset(st);

    return st;
}

void quant_data_s8(float *input, float scale, int zp, int len, int8_t *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (int8_t)__SSAT(((int16_t)roundf(input[i] / scale + zp)), 8);
    }
}

void dequant_data_s8(int8_t *input, float scale, int zp, int len, float *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = ((float)input[i] - zp) * scale;
    }
}

void quant_data_s16(float *input, float scale, int len, int16_t *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (int16_t)__SSAT(((int16_t)roundf(input[i] / scale)), 16);
    }
}

void dequant_data_s16(int16_t *input, float scale, int len, float *output)
{
    for (int i = 0; i < len; i++) {
        output[i] = (float)input[i] * scale;
    }
}


void kws_demo_nn_run(KwsDemoNNState *st, float *input, float* ouput)
{
    io_data_type *io_data_buffer = (io_data_type *)st->share_buffer;

    besnet::NetworkState netState = {
        /* .beco_init = */ nullptr,
        /* .beco_exit = */ nullptr,
        /* .buffer*/ st->transpose_buffer,
    };

#if defined(DATA_TYPE_S16)
    quant_data_s16(input, st->input_scale, NINP, (int16_t*)io_data_buffer);
#else
    quant_data_s8(input, st->input_scale, st->input_zp, NINP, (int8_t*)io_data_buffer);
#endif

    for(int i = 0; i < LAYER_NUM; i++) {
        st->layer[i]->forward(&netState);
    }

    io_data_type *model_output = io_data_buffer + MAX_DATA_LEN;
    // softmax
#if defined(DATA_TYPE_S16)
    cmsis_nn_softmax_lut_s16 softmax_params;
    softmax_params.exp_lut = softmax_s16_exp_lut;
    softmax_params.one_by_one_lut = softmax_s16_one_by_one_lut;
    arm_softmax_s16((int16_t*)model_output, 1, NVOCAB, SOFTMAX_MULT, SOFTMAX_SHIFT, &softmax_params, (int16_t*)model_output);

    dequant_data_s16((int16_t*)model_output, st->output_scale, NVOCAB, ouput);
#else
    arm_softmax_s8(model_output, 1, NVOCAB, SOFTMAX_MULT, SOFTMAX_SHIFT, SOFTMAX_DIFF_MIN, model_output);
    dequant_data_s8(model_output, st->output_scale, st->output_zp, NVOCAB, ouput);
#endif
}

void kws_demo_nn_destroy(KwsDemoNNState *st)
{
    kws_nn_model_deinit(st->layer, LAYER_NUM, st->allocator);
    st->allocator->free(st->weight_data);
    st->allocator->free(st->quant_data);
    st->allocator->free(st->share_buffer);
    st->allocator->free(st->history_buffer);
    st->allocator->free(st->transpose_buffer);
    st->allocator->free(st->ctx_buffer);
    st->allocator->free(st);
}

void kws_demo_nn_reset(KwsDemoNNState *st)
{
    memset(st->history_buffer, 0, st->history_buffer_len * sizeof(uint8_t));
}

