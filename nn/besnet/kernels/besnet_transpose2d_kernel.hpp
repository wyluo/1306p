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

#ifndef __BESNET_TRANSPOSE2D_KERNEL_HPP__
#define __BESNET_TRANSPOSE2D_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"

namespace besnet {
namespace kernel {

typedef struct {
    int32_t rows;
    int32_t cols;
} besnet_transpose2d_params;

template <besnet_data_type data_type>
besnet_status besnet_transpose2d(
                const uint8_t *input,
                uint8_t *output,
                const besnet_transpose2d_params *params);

}  // namespace kernel
}  // namespace besnet

// Transpose2d layer has no BECO implementation, use CMSIS instead
#if defined(BESNET_USE_BECO) || defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_transpose2d_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_transpose2d_kernel.ipp"
#else
#include "besnet_transpose2d_kernel.ipp"
#endif

#endif  // __BESNET_TRANSPOSE2D_KERNEL_HPP__
