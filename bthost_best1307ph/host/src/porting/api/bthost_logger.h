/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#ifndef MODULE
#error MODULE required
#endif

#include "co_log.h"

#define APP_BLE_LEVEL   SERVICE_LEVEL

#define NAPP_LEVEL      SERVICE_LEVEL
#define NBTT_LEVEL      SERVICE_LEVEL
#define NDIP_LEVEL      SERVICE_LEVEL
#define HIOD_LEVEL      SERVICE_LEVEL
#define HIOH_LEVEL      SERVICE_LEVEL
#define NSPP_LEVEL      SERVICE_LEVEL
#define HTST_LEVEL      SERVICE_LEVEL

#ifdef __cplusplus
extern "C" {
#endif

void bthost_set_hci_level(uint8_t level);
void bthost_set_test_level(uint8_t level);
void bthost_set_stack_level(uint8_t level);
void bthost_set_service_level(uint8_t level);
void bthost_set_middleware_level(uint8_t level);

#ifdef __cplusplus
}
#endif
