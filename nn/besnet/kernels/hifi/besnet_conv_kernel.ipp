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

#include "xa_nnlib_api.h"

namespace besnet {
namespace kernel {

// Input/Output: NHWC
// Weight:       CoutHWCin
template <besnet_data_type data_type, besnet_quant_type quant_type>
besnet_status besnet_conv2d(
                const uint8_t *input,
                const uint8_t *weight,
                const uint8_t *bias,
                uint8_t *output,
                const besnet_conv_params *params)
{
    (void)input;
    (void)weight;
    (void)bias;
    (void)output;
    (void)params;
    return BESNET_STATUS_ERROR;
}

}  // namespace kernel
}  // namespace besnet
