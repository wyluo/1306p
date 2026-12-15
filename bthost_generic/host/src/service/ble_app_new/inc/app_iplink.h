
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
#ifndef __APP_IPLINK_H__
#define __APP_IPLINK_H__

#include "stdint.h"
#include "stdbool.h"

#ifdef __cplusplus
extern "C" {
#endif

void app_iplink_init(void);

/* BELOW are demo api for test */
int app_iplink_ffn_send_data(bool with_kid8, const uint8_t *data, uint16_t len);
int app_iplink_bfn_send_data(bool with_kid8, const uint8_t *data, uint16_t len);
int app_iplink_bfn_send_need_ack(const uint8_t *data, uint16_t len);
int app_iplink_bfn_send_need_back(const uint8_t *data, uint16_t len);
int app_iplink_ffn_network_start(void);
int app_iplink_bfn_network_join(void);
int app_iplink_network_exit(void);
void app_iplink_dump_status(void);
void app_iplink_crypto_test(bool k2);

#ifdef __cplusplus
}
#endif

#endif /* __APP_IPLINK_H__ */
