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

#ifndef IPL_CONTROL_H
#define IPL_CONTROL_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Build an ACK PDU in response to a received Data PDU
 *        ACK PDU (OP=0b001): FCTL(AR=0) | NID | FID | SEQ | SRC | DST | MIC
 * @param rx_pdu  Received PDU to acknowledge
 * @param md      More Data flag for the ACK
 * @param ack     Output ACK PDU
 * @return IPL_OK on success
 */
int ipl_control_build_ack(const ipl_pdu_t *rx_pdu, bool md, ipl_pdu_t *ack);

/**
 * @brief Build a BACK PDU in response to a received PDU with BPREF negotiation
 *        BACK PDU (OP=0b010): FCTL(AR=0, BPREF=responder_bpref) | NID | FID | SEQ | SRC | DST | MIC
 * @param rx_pdu  Received PDU that requested bearer negotiation
 * @param bpref   Responder's bearer preference
 * @param back    Output BACK PDU
 * @return IPL_OK on success
 */
int ipl_control_build_back(const ipl_pdu_t *rx_pdu, ipl_bpref_t bpref, ipl_pdu_t *back);

/**
 * @brief Check if a PDU is a valid ACK for a given transmitted PDU
 * @param ack     Received ACK PDU
 * @param tx_pdu  Original transmitted PDU
 * @return true if the ACK matches
 */
bool ipl_control_ack_matches(const ipl_pdu_t *ack, const ipl_pdu_t *tx_pdu);

#ifdef __cplusplus
}
#endif

#endif /* IPL_CONTROL_H */
