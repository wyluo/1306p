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

#ifndef IPL_KEY_MANAGER_H
#define IPL_KEY_MANAGER_H

#include "ipl_types.h"
#include "ipl_config.h"
#include "ipl_crypto_async.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Key Management API (sync - table operations only, no crypto)
 * ======================================================================== */

/**
 * @brief Initialize the key manager with dynamic table
 * @param max_keys  Maximum number of key records (0 = use IPL_CFG_MAX_KEYS)
 */
void ipl_key_manager_init(uint16_t max_keys);

/**
 * @brief Deinitialize the key manager, free all resources
 */
void ipl_key_manager_deinit(void);

/**
 * @brief Add a key record to the key table
 * @param record  Key record to add (copied internally)
 * @return IPL_OK on success, IPL_ERR_NOMEM if table is full
 */
int ipl_key_add(const ipl_key_record_t *record);

/**
 * @brief Remove a key record by (KEYID32, NID) composite key
 * @param keyid32  Key identifier
 * @param nid      Network identifier the key belongs to
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if not found
 */
int ipl_key_remove(uint32_t keyid32, uint16_t nid);

/**
 * @brief Find a key record using KeyLookupData
 *        Per spec Table A.1: KIP=1 uses KEYID8, KIP=0 uses DST
 * @param lookup  Key lookup data
 * @return Pointer to key record, or NULL if not found
 */
ipl_key_record_t *ipl_key_find(const ipl_key_lookup_t *lookup);

/**
 * @brief Find a key record by (KEYID32, NID) composite key
 * @param keyid32  Full key identifier
 * @param nid      Network identifier
 * @return Pointer to key record, or NULL if not found
 */
ipl_key_record_t *ipl_key_find_by_id(uint32_t keyid32, uint16_t nid);

/**
 * @brief Get the number of stored key records
 * @return Key count
 */
uint16_t ipl_key_count(void);

/**
 * @brief Clear all key records
 */
void ipl_key_clear_all(void);

/**
 * @brief Dump key table (debug only)
 */
#if IPL_CFG_DEBUG
void ipl_key_dump(void);
#else
#define ipl_key_dump() ((void)0)
#endif

/* ======================================================================== *
 *  Async Key Derivation Context
 *  Derives EncryptionKey + PrivacyKey from a stored key record.
 *  On completion, callback receives 32 bytes (enc_key || priv_key).
 *  The record's `derived` flag is set on success.
 * ======================================================================== */

typedef struct ipl_key_derive_ctx
{
    /* Hold (keyid32, nid) instead of a raw pointer to the record.
     * The key table can be reshuffled (ipl_key_remove memmoves entries)
     * or freed (ipl_key_manager_deinit/init) while async k2 is in
     * flight; re-looking-up by (keyid32, nid) on completion lets us
     * detect "table went away" or "record was deleted" safely and
     * report an error instead of writing through a dangling pointer. */
    uint32_t             keyid32;
    uint16_t             nid;
    ipl_k2_async_ctx_t   k2_ctx;
    int                  error_code;
    ipl_async_cb_t   cmpl;
    void                *priv;
} ipl_key_derive_ctx_t;

/**
 * @brief Start async key derivation for a key record (async)
 *        Derives EncryptionKey + PrivacyKey from the record's root_key.
 *        On completion, callback receives 32 bytes: enc_key || priv_key.
 *        The record's `derived` flag is set to true on success.
 * @param record  Key record (must remain valid until callback)
 * @param ctx     Context (must be zero-initialized, persist until callback)
 * @param cmpl    Completion callback (error_code=0 on success)
 * @param priv    Private data
 * @return IPL_OK if started, negative on error
 */
int ipl_key_derive_async(ipl_key_record_t *record,
                         ipl_key_derive_ctx_t *ctx,
                         ipl_async_cb_t cmpl, void *priv);

#ifdef __cplusplus
}
#endif

#endif /* IPL_KEY_MANAGER_H */
