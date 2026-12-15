/***************************************************************************
 *
 * Copyright (c) 2015-2026 BES Technic
 *
 * Authored by BES CD team (Blueelf Prj).
 *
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

#ifndef IPL_ADAPTER_H
#define IPL_ADAPTER_H

#include <stdint.h>
#include <stdbool.h>
#include "ipl_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  ADPT API - Stack internal implementations
 *  These functions are implemented directly in the stack (not callbacks).
 * ======================================================================== */

uint32_t ipl_adpt_get_ms(void);

int ipl_adpt_random(uint8_t *buf, uint16_t len);

/* ======================================================================== *
 *  ADPT API - Dispatch wrappers
 *  These functions dispatch through the registered callback table.
 *  They are defined in ipl_adapter.c (part of the stack).
 * ======================================================================== */

int ipl_adpt_adv_set_param(void);
int ipl_adpt_adv_set_data(const uint8_t *data, uint16_t len);
int ipl_adpt_adv_enable(bool enable);
int ipl_adpt_set_decision_data(const uint8_t *data, uint8_t len);
int ipl_adpt_set_decision_instructions(const ipl_decision_inst_t *insts, uint8_t count);
int ipl_adpt_scan_set_param(void);
int ipl_adpt_scan_enable(bool enable);
int ipl_adpt_connect(const uint8_t peer_addr[6], uint16_t short_addr, uint16_t nid);

#ifdef __cplusplus
}
#endif

#endif /* IPL_ADAPTER_H */
