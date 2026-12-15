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

#include "bt_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__GATT_OVER_BR_EDR__)
void app_speaker_btgatt_client_init(void);
void app_speaker_btgatt_client_create_bearer(const bt_bdaddr_t *addr, bool schedule_retry, const char *trigger);
void app_speaker_btgatt_client_clear_retry_ctx_by_addr(const bt_bdaddr_t *addr);
void app_speaker_btgatt_client_clear_all_retry_ctx(void);
#endif

#ifdef __cplusplus
}
#endif
