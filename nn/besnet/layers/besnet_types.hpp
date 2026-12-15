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

#ifndef __BESNET_TYPES_HPP__
#define __BESNET_TYPES_HPP__

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef enum besnet_platform {
    BESNET_PLATFORM_CMSIS = 0,
    BESNET_PLATFORM_BECO  = 1,
    BESNET_PLATFORM_HIFI  = 2,
    BESNET_PLATFORM_CPU   = 3,
} besnet_platform;

typedef enum besnet_quant_type {
    BESNET_QUANT_PER_TENSOR  = 0,
    BESNET_QUANT_PER_CHANNEL = 1,
} besnet_quant_type;

typedef enum besnet_data_type {
    BESNET_DATA_S4      = 0,
    BESNET_DATA_S8      = 1,
    BESNET_DATA_S16     = 2,
    BESNET_DATA_S16S16  = 3,
    BESNET_DATA_F32     = 4,
} besnet_data_type;

typedef enum besnet_data_format {
    BESNET_DATA_FORMAT_NHWC = 0,
    BESNET_DATA_FORMAT_NCHW = 1,
} besnet_data_format;

typedef struct besnet_nn_dims {
    int32_t n;
    int32_t h;
    int32_t w;
    int32_t c;
} besnet_nn_dims;

typedef struct besnet_fc_attrs {
    bool    is_bias;
    bool    is_relu;
} besnet_fc_attrs;

typedef struct besnet_gru_attrs {
    int32_t num_times;
    int32_t num_batches;
    int32_t num_inputs;
    int32_t num_outputs;
    int32_t num_layers;
    bool    is_bias;
    bool    reset_state;
} besnet_gru_attrs;

typedef struct besnet_conv_attrs {
    int32_t kernel_h;
    int32_t kernel_w;
    int32_t stride_h;
    int32_t stride_w;
    int32_t pad_h;
    int32_t pad_w;
    int32_t dilation_h;
    int32_t dilation_w;
    int32_t groups;
    bool    is_bias;
    bool    is_relu;
} besnet_conv_attrs;

typedef enum besnet_status {
    BESNET_STATUS_OK    = 0,
    BESNET_STATUS_ERROR = 1,
} besnet_status;


#endif  // __BESNET_TYPES_HPP__
