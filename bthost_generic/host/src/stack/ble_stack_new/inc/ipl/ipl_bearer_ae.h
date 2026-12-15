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

#ifndef IPL_BEARER_AE_H
#define IPL_BEARER_AE_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  AE Bearer Configuration
 * ======================================================================== */

typedef struct
{
    uint32_t adv_interval_ms;    /* Advertising interval (default: 20ms) */
    uint32_t scan_interval_ms;   /* Scan interval (default: 45ms) */
    uint32_t scan_window_ms;     /* Scan window (default: 30ms) */
    uint8_t  adv_channel_map;    /* Advertising channel map */
    bool     adv_include_tx_power;
} ipl_ae_config_t;

/* ======================================================================== *
 *  AE Bearer API
 * ======================================================================== */

/**
 * @brief Initialize the AE bearer
 * @param config  AE bearer configuration (NULL for defaults)
 */
void ipl_ae_init(const ipl_ae_config_t *config);

/**
 * @brief Start advertising IP Link PDUs via AE bearer
 * @param nid     Network ID for filtering
 * @return IPL_OK on success
 */
int ipl_ae_start_adv(uint16_t nid);

/**
 * @brief Stop advertising
 */
void ipl_ae_stop_adv(void);

/**
 * @brief Start scanning for IP Link PDUs via AE bearer
 *        Uses DBAF if supported by controller
 * @param nid  Network ID to scan for
 * @return IPL_OK on success
 */
int ipl_ae_start_scan(uint16_t nid);

/**
 * @brief Stop scanning
 */
void ipl_ae_stop_scan(void);

/**
 * @brief Send an IP Link PDU via AE bearer
 * @param pdu_buf    Encoded PDU buffer
 * @param pdu_len    PDU length
 * @param dst_irt    Destination IRT (for DBAF decision data), NULL if broadcast
 * @return IPL_OK on success
 */
int ipl_ae_send(const uint8_t *pdu_buf, uint16_t pdu_len,
                const uint8_t dst_irt[6]);

/**
 * @brief Update DBAF decision instructions with current IRT entries
 * @return IPL_OK on success
 */
int ipl_ae_update_decision_instructions(void);

#ifdef __cplusplus
}
#endif

#endif /* IPL_BEARER_AE_H */
