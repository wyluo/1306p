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

#ifndef IPL_BEARER_SEL_H
#define IPL_BEARER_SEL_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Bearer Selection Result
 * ======================================================================== */

typedef enum
{
    IPL_SEL_CONTINUE_AE,            /* Stay on AE bearer */
    IPL_SEL_ESTABLISH_AS_CENTRAL,   /* Connect as Central */
    IPL_SEL_ESTABLISH_AS_PERIPHERAL,/* Connect as Peripheral */
    IPL_SEL_INVALID,                /* Invalid BPREF combination */
} ipl_sel_result_t;

/* ======================================================================== *
 *  Bearer Selection API
 * ======================================================================== */

/**
 * @brief Initialize bearer selection
 * @param node_type  Node type (FFN or BFN)
 * @param role_pref  Default role preference
 */
void ipl_sel_init(ipl_node_type_t node_type, ipl_bpref_t role_pref);

/**
 * @brief Negotiate bearer selection based on BPREF values
 *        Per spec Table 3.9:
 *   Originator\Responder | 00(Continue) | 01(Peripheral) | 10(Central) | 11(Any)
 *   00(Continue)         | Continue     | Invalid        | Invalid     | Continue
 *   01(Peripheral)       | Continue     | Invalid        | O=Peripheral| O=Peripheral
 *   10(Central)          | Continue     | O=Central      | Invalid     | O=Central
 *   11(Any)              | Continue     | O=Central      | O=Peripheral| tiebreak
 *
 *   The Orig=Any/Resp=Any cell is "—" in the spec (ambiguous). It is
 *   resolved here by node_type: FFN takes Originator=Central and BFN
 *   takes Originator=Peripheral, so the two sides end up on opposite
 *   roles. This matches the semantics of Any (willing to connect,
 *   role flexible) and keeps ipl_sel_wants_connection(0b11)==true
 *   consistent with the negotiated result.
 *
 * @param originator_bpref  Originator's BPREF
 * @param responder_bpref   Responder's BPREF (from BACK PDU)
 * @param is_originator     true if we are the originator, false if responder
 * @return Bearer selection result
 */
ipl_sel_result_t ipl_sel_negotiate(uint8_t originator_bpref,
                                   uint8_t responder_bpref,
                                   bool is_originator);

/**
 * @brief Check if BPREF indicates a desire to establish a connection
 * @param bpref  BPREF value
 * @return true if connection is desired
 */
bool ipl_sel_wants_connection(uint8_t bpref);

/**
 * @brief Get the default BPREF for this node
 */
uint8_t ipl_sel_get_default_bpref(void);

#ifdef __cplusplus
}
#endif

#endif /* IPL_BEARER_SEL_H */
