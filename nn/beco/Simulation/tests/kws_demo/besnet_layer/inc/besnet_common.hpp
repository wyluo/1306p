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

#ifndef __BESNET_COMMON_HPP__
#define __BESNET_COMMON_HPP__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "arm_nn_types.h"

#if defined(DATA_TYPE_S16)
typedef int16_t io_data_type;
#else
typedef int8_t io_data_type;
#endif

namespace besnet
{

typedef struct
{
    uint16_t n;
    uint16_t h;
    uint16_t w;
    uint16_t c;
} bes_nn_dims;

typedef struct {
    bes_nn_dims input_dims;
    bes_nn_dims output_dims;
    io_data_type*  input_buffer;
    io_data_type*  output_buffer;
    io_data_type** history_buffer;
} BesnetDataParams;

class  NetworkState
{
public:
    int (*beco_init)(void);
    int (*beco_exit)(void);
    uint8_t* buffer;
};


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
                             io_data_type** history_buffer);


}

#endif
