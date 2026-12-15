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

#ifndef __BESNET_DWCONV_KERNEL_HPP__
#define __BESNET_DWCONV_KERNEL_HPP__

#include <stdint.h>
#include "besnet_types.hpp"
#include "besnet_conv_kernel.hpp"

namespace besnet {
namespace kernel {

template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_dwconv2d(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_conv_params *params);

}  // namespace kernel
}  // namespace besnet

#if defined(BESNET_USE_BECO)
#include "beco/besnet_dwconv_kernel.ipp"
#elif defined(BESNET_USE_CMSIS)
#include "cmsis/besnet_dwconv_kernel.ipp"
#elif defined(BESNET_USE_HIFI)
#include "hifi/besnet_dwconv_kernel.ipp"
#else
#include "besnet_dwconv_kernel.ipp"
#endif

#endif  // __BESNET_DWCONV_KERNEL_HPP__
