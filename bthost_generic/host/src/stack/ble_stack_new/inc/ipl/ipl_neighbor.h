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

#ifndef IPL_NEIGHBOR_H
#define IPL_NEIGHBOR_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Neighbor Table API
 * ======================================================================== */

/**
 * @brief Initialize the neighbor table with dynamic allocation
 * @param table_size  Maximum number of entries (0 = use IPL_CFG_NEIGHBOR_TABLE_SIZE)
 */
void ipl_neighbor_init(uint16_t table_size);

/**
 * @brief Deinitialize the neighbor table, free all resources
 */
void ipl_neighbor_deinit(void);

/**
 * @brief Add or update a neighbor entry
 *        Uniqueness is determined by (short_addr + nid).
 * @param entry  Neighbor entry data
 * @return IPL_OK on success
 */
int ipl_neighbor_add(const ipl_neighbor_entry_t *entry);

/**
 * @brief Remove a neighbor by short address and NID
 * @param short_addr  Short address
 * @param nid         Network identifier
 * @return IPL_OK if found and removed
 */
int ipl_neighbor_remove(uint16_t short_addr, uint16_t nid);

/**
 * @brief Find a neighbor by short address and NID (network-aware)
 * @param short_addr  Short address
 * @param nid         Network identifier
 * @return Pointer to neighbor entry, or NULL if not found
 */
ipl_neighbor_entry_t *ipl_neighbor_find(uint16_t short_addr, uint16_t nid);

/**
 * @brief Find a neighbor by IPL long address (64-bit, from PDU)
 * @param long_addr  IPL long address
 * @return Pointer to neighbor entry, or NULL if not found
 */
ipl_neighbor_entry_t *ipl_neighbor_find_long(uint64_t long_addr);

/**
 * @brief Find a neighbor by BLE device address (6-byte BDADDR)
 *        Used for GAP interactions (incoming BLE connections, etc.)
 * @param bdaddr  BLE device address (6 bytes, LSB first)
 * @return Pointer to neighbor entry, or NULL if not found
 */
ipl_neighbor_entry_t *ipl_neighbor_find_by_bdaddr(const uint8_t bdaddr[6]);

/**
 * @brief Update the last SEQ for a neighbor
 * @param short_addr  Neighbor's short address
 * @param nid         Network identifier
 * @param seq         Last authenticated sequence number
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if neighbor not in table
 */
int ipl_neighbor_update_seq(uint16_t short_addr, uint16_t nid, uint32_t seq);

/**
 * @brief Check if a sequence number is valid (greater than last known)
 * @param short_addr  Neighbor's short address
 * @param nid         Network identifier
 * @param seq         Sequence number to check
 * @return IPL_OK if valid, IPL_SEC_ERR_REPLAY if replay detected
 */
int ipl_neighbor_check_seq(uint16_t short_addr, uint16_t nid, uint32_t seq);

/**
 * @brief Get the number of neighbors in the table
 */
uint16_t ipl_neighbor_count(void);

/**
 * @brief Clear all neighbor entries
 */
void ipl_neighbor_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* IPL_NEIGHBOR_H */
