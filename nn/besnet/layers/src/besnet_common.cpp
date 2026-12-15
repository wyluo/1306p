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

#include "besnet_common.hpp"

void besnet_data_params_init(const int32_t input_n,
                             const int32_t input_h,
                             const int32_t input_w,
                             const int32_t input_c,
                             const int32_t output_n,
                             const int32_t output_h,
                             const int32_t output_w,
                             const int32_t output_c,
                             const uint8_t *input,
                             uint8_t *output,
                             uint8_t **history,
                             uint8_t *buffer,
                             besnet_data_params *params)
{
    params->input_dims.n = input_n;
    params->input_dims.h = input_h;
    params->input_dims.w = input_w;
    params->input_dims.c = input_c;

    params->output_dims.n = output_n;
    params->output_dims.h = output_h;
    params->output_dims.w = output_w;
    params->output_dims.c = output_c;

    params->input  = input;
    params->output = output;
    params->history = history;
    params->buffer = buffer;
}
