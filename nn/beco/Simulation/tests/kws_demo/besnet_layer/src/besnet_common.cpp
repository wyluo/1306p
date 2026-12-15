/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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

namespace besnet
{
void besnet_data_params_init(BesnetDataParams *data_params,
                             uint16_t input_n,
                             uint16_t input_h,
                             uint16_t input_w,
                             uint16_t input_c,
                             uint16_t output_n,
                             uint16_t output_h,
                             uint16_t output_w,
                             uint16_t output_c,
                             io_data_type *input_buffer,
                             io_data_type *output_buffer,
                             io_data_type** history_buffer)
{
    data_params->input_dims.n = input_n;
    data_params->input_dims.h = input_h;
    data_params->input_dims.w = input_w;
    data_params->input_dims.c = input_c;
    data_params->output_dims.n = output_n;
    data_params->output_dims.h = output_h;
    data_params->output_dims.w = output_w;
    data_params->output_dims.c = output_c;

    data_params->input_buffer = input_buffer;
    data_params->output_buffer = output_buffer;
    data_params->history_buffer = history_buffer;
}

}
