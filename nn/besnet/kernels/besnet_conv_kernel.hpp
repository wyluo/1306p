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

#ifndef __BESNET_CONV_KERNEL_HPP__
#define __BESNET_CONV_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t batch;
    int32_t input_ch;
    int32_t input_h;
    int32_t input_w;
    int32_t output_ch;
    int32_t output_h;
    int32_t output_w;
    int32_t kernel_h;
    int32_t kernel_w;
    int32_t groups;
    int32_t stride_h;
    int32_t stride_w;
    int32_t pad_h;
    int32_t pad_w;
    int32_t dilation_h;
    int32_t dilation_w;
    int32_t input_offset;
    int32_t output_offset;
    const int32_t *multiplier;
    const int32_t *shift;
    int32_t activation_min;
    int32_t activation_max;
    uint8_t *buffer;
} besnet_conv_params;

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_conv2d(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_conv_params *params);

}  // namespace kernel
}  // namespace besnet

#if defined(BESNET_USE_BECO)
#include "beco/besnet_conv_kernel.ipp"
#elif defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_conv_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_conv_kernel.ipp"
#else
#include "besnet_conv_kernel.ipp"
#endif

#endif  // __BESNET_CONV_KERNEL_HPP__
