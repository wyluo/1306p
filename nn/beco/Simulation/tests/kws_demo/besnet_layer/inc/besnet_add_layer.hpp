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

#ifndef __BESNET_ADD_LAYER_HPP__
#define __BESNET_ADD_LAYER_HPP__

#include "besnet_base_layer.hpp"

namespace besnet
{
class BesnetAddLayer : public BesnetBaseLayer
{
public:
    BesnetAddLayer(const uint16_t &data_len,
                   const bool &is_relu,
                   const uint8_t **network_weights,
                   const uint8_t **quant_data,
                   void *ctx_buffer);
    BesnetAddLayer();
    ~BesnetAddLayer();

    void create(BesnetDataParams *data_params);

    void forward(NetworkState *netState);

private:

    uint16_t        m_data_len;
    bool            m_is_relu;

    io_data_type*   m_input_1;
    io_data_type*   m_input_2;
    io_data_type*   m_history_data;
    io_data_type*   m_output;

    int16_t*        add_scale_fract_1;
    int16_t*        add_scale_fract_2;

    int32_t         input1_zp;
    int32_t         input2_zp;
    int32_t         output_zp;
    int32_t*        multiplier;
    int32_t*        shift;
};

}

#endif
