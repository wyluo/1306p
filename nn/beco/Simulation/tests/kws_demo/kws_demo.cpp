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

#include "kws_demo.h"
#include "kws_demo_nn.h"
#include "mfcc.h"
#include "arm_math.h"
#include "hal_trace.h"
#include "beco_test.h"
#include "model_weights.h"

struct KwsDemoState_ {
    uint32_t    sample_rate;
    uint32_t    frame_len;
    uint32_t    frame_cnt;

    // int16_t*    pcm_buf;
    // uint32_t    pcm_buf_len;

    // preprocess
    MfccState   *mfcc_st;
    // kws model
    KwsDemoNNState *nn_kws_st;
    float*      feature;
    float*      kws_ret;
    float       kws_thres;

    custom_allocator *allocator;
};

KwsDemoState *kws_demo_create(uint32_t sample_rate,
                              uint32_t frame_len,
                              float thres,
                              custom_allocator *allocator)
{
    TRACE(1, "[%s] sample_rate: %d, frame_len: %d", __func__, sample_rate, frame_len);

    KwsDemoState *st = (KwsDemoState *)allocator->calloc(1, sizeof(KwsDemoState));
    if (st == NULL) {
        TRACE(3, "[%s] Error: Failed to allocate for KwsDemoState", __func__);
        return NULL;
    }

    st->allocator = allocator;
    st->sample_rate = sample_rate;
    st->frame_len  = frame_len;
    st->frame_cnt = 0;

    st->feature = (float *)st->allocator->calloc(NINP, sizeof(float));
    st->kws_ret = (float *)st->allocator->calloc(NVOCAB, sizeof(float));

    // preprocess
    st->mfcc_st = mfcc_create(st->allocator, sample_rate, NINP, st->frame_len);
    if (st->mfcc_st == NULL) {
        TRACE(1, "[%s] Error: Failed to create MFCC state", __func__);
        return NULL;
    }

    // kws model
    st->nn_kws_st = kws_demo_nn_create(st->allocator);

    st->kws_thres = thres;

    return st;
}


void kws_demo_destory(KwsDemoState* st)
{
    TRACE(1, "[%s] ...", __func__);

    // st->allocator->free(st->pcm_buf);
    st->allocator->free(st->feature);
    st->allocator->free(st->kws_ret);

    mfcc_destroy(st->mfcc_st,  st->allocator);
    kws_demo_nn_destroy(st->nn_kws_st);
    st->nn_kws_st = nullptr;
    st->allocator->free(st);
    TRACE(1, "[%s] finished!", __func__);
}

int32_t kws_demo_process(KwsDemoState* st, int16_t *pcm_in, uint32_t pcm_len)
{
    mfcc_process(st->mfcc_st, pcm_in);
    memcpy(st->feature, st->mfcc_st->mel_energies, NINP*sizeof(float));
    for (int i = 0; i < NINP; i++) {
        st->feature[i] = 0.5f;
    }

    int32_t res = 0;
    BECO_GET_TIME_ENTER(1);
    kws_demo_nn_run(st->nn_kws_st, st->feature, st->kws_ret);
    BECO_GET_TIME_EXIT(1, "kws_demo_nn_run");

    // print outputs
    if (st->frame_cnt == 0) {
        for (int i = 0; i < NVOCAB; i++) {
            TRACE(1, "out[%d] = %d.%.6d", i, (int)st->kws_ret[i], (int)((st->kws_ret[i]-(int)st->kws_ret[i])*1000000));
        }
    }

    for (int i = 1; i < NVOCAB; i++) {
        if (st->kws_ret[i] > st->kws_thres) {
            res = i;
            TRACE(1, "#### [KWS] idx: %d, score: %d", res, (int)(100*st->kws_ret[i]));
            break;
        }
    }

    if (res != 0) {
        kws_demo_nn_reset(st->nn_kws_st);
    }

    st->frame_cnt++;
    return res;
}
