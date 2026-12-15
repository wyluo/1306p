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

#pragma once

#define PRELU_LAYER_INPUT_SCALE    0.019390083849430084f
#define PRELU_LAYER_INPUT_ZP       (-38)
#define PRELU_LAYER_OUTPUT_SCALE   0.014242490753531456f
#define PRELU_LAYER_OUTPUT_ZP      (-97)
#define PRELU_LAYER_DATA_TYPE      1

const unsigned char *prelu_layer_weight_data = NULL;
const unsigned int prelu_layer_weight_data_len = 0;

const unsigned char prelu_layer_quant_data[] = {
  0x94, 0x96, 0x21, 0x57, 0x80, 0x96, 0x21, 0x57, 0x01, 0x00, 0x00, 0x00,
  0xff, 0xff, 0xff, 0xff, 0xda, 0xff, 0xff, 0xff, 0x9f, 0xff, 0xff, 0xff
};
const unsigned int prelu_layer_quant_data_len = 24;
