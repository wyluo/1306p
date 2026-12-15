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

#ifndef IPL_IRT_H
#define IPL_IRT_H

#include "ipl_types.h"
#include "ipl_config.h"
#include "ipl_crypto_async.h"
#include "ipl_security.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  IRT Structure
 *  IRT = ah(ARK, prand) || prand  (6 bytes)
 *  See spec Table 3.7
 * ======================================================================== */

typedef struct
{
    uint8_t hash[3];   /* ah(ARK, prand) - 3 bytes */
    uint8_t prand[3];  /* Random value - 3 bytes */
} ipl_irt_t;

/* ======================================================================== *
 *  IRT Registration Entry
 * ======================================================================== */

typedef struct
{
    ipl_irt_t    irt;           /* The IRT value */
    uint8_t      ark[16];       /* The ARK used to generate this IRT */
    ipl_ark_type_t type;        /* ARK variant: short / long / broadcast */
    uint16_t     nid;           /* Associated NID */
    uint32_t     keyid32;       /* Associated KEYID32 */
    ipl_addr_t   addr;          /* The address this IRT resolves to */
    bool         valid;         /* Entry is valid */
} ipl_irt_entry_t;

/* ======================================================================== *
 *  IRT Generation Context (async)
 *  Caller must keep this alive until the completion callback fires.
 *  If do_register is true, the IRT will be auto-registered in the table.
 * ======================================================================== */

typedef struct ipl_irt_gen_ctx
{
    const uint8_t  *ark;         /* ARK (16 bytes) */
    ipl_irt_t      *irt;         /* Pointer to irt (points to irt_buf if not external) */
    ipl_irt_t       irt_buf;     /* Internal buffer (used when no external irt provided) */

    /* Register fields (only used if do_register=true) */
    uint16_t        reg_nid;
    uint32_t        reg_keyid32;
    ipl_addr_t      reg_addr;    /* Copy of address */
    ipl_ark_type_t  reg_type;    /* ARK type: short / long / broadcast */
    bool            do_register;

    /* Completion */
    int             error_code;
    ipl_async_cb_t cmpl;
    void           *priv;
} ipl_irt_gen_ctx_t;

/* ======================================================================== *
 *  IRT Manager API
 * ======================================================================== */

/**
 * @brief Initialize the IRT manager with dynamic table
 * @param max_irt  Maximum number of IRT entries (0 = use IPL_CFG_MAX_IRT)
 */
void ipl_irt_init(uint8_t max_irt);

/**
 * @brief Deinitialize the IRT manager, free all resources
 */
void ipl_irt_deinit(void);

/**
 * @brief Generate an IRT from an ARK (async)
 *        IRT = ah(ARK, prand) || prand
 *        On completion, callback receives 3-byte hash in key[0..2].
 *        The caller must fill irt->prand before calling.
 * @param ark  ARK (16 bytes, must remain valid until callback)
 * @param irt  Output IRT (caller must fill prand before call)
 * @param ctx  Context (must be zero-initialized, persist until callback)
 * @param cmpl Completion callback (receives 3-byte hash in key[0..2])
 * @param priv Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_irt_generate_async(const uint8_t ark[16], ipl_irt_t *irt,
                           ipl_irt_gen_ctx_t *ctx,
                           ipl_async_cb_t cmpl, void *priv);

/**
 * @brief Resolve an IRT: check if it matches any registered ARK (sync)
 * @param irt      IRT to resolve (6 bytes)
 * @param nid      Network ID
 * @param out_addr Output resolved address (if found)
 * @return IPL_OK if resolved, IPL_ERR_NOT_FOUND if not resolved
 */
int ipl_irt_resolve(const ipl_irt_t *irt, uint16_t nid, ipl_addr_t *out_addr);

/**
 * @brief Register an IRT entry for a given address and ARK (async)
 *        Generates IRT from ARK internally, then registers in table.
 * @param nid      Network ID
 * @param keyid32  Key identifier
 * @param ark      ARK (16 bytes, must remain valid until callback)
 * @param addr     Address to associate
 * @param type     ARK type (short / long / broadcast) — must match the
 *                 ARK variant passed in @p ark. Kept explicitly because
 *                 addr->type only encodes SHORT/LONG, not BROADCAST.
 * @param ctx      Gen context (must persist until callback)
 * @param cmpl     Completion callback (error_code=0 on success)
 * @param priv     Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_irt_register_async(uint16_t nid, uint32_t keyid32,
                           const uint8_t ark[16], const ipl_addr_t *addr,
                           ipl_ark_type_t type, ipl_irt_gen_ctx_t *ctx,
                           ipl_async_cb_t cmpl, void *priv);

/**
 * @brief Register an IRT entry directly (sync, IRT already computed)
 *        Use this when the IRT has already been generated (e.g., from TX path).
 *        After registration, the DBAF should be updated via ipl_ae_update_decision_instructions().
 * @param irt      IRT value (6 bytes, copied internally)
 * @param ark      ARK (16 bytes, copied internally)
 * @param nid      Network ID
 * @param keyid32  Key identifier
 * @param addr     Address to associate
 * @return IPL_OK on success, IPL_ERR_NOMEM if table full
 */
int ipl_irt_register_sync(const ipl_irt_t *irt, const uint8_t ark[16],
                          uint16_t nid, uint32_t keyid32,
                          const ipl_addr_t *addr, ipl_ark_type_t type);

/**
 * @brief Unregister all IRT entries for a given (KEYID32, NID) (sync)
 * @param keyid32  Key identifier
 * @param nid      Network identifier
 */
void ipl_irt_unregister_by_key(uint32_t keyid32, uint16_t nid);

/**
 * @brief Get the number of registered IRT entries (sync)
 */
uint8_t ipl_irt_count(void);

/* ======================================================================== *
 *  ARK Derivation Context (async)
 *  4 async steps: AddressKey -> short ARK -> long ARK -> broadcast ARK
 * ======================================================================== */

typedef struct ipl_ark_derive_ctx
{
    const uint8_t  *root_key;
    uint16_t        nid;
    uint16_t        short_addr;
    uint64_t        long_addr;
    ipl_ark_set_t  *arks;

    ipl_addr_key_async_ctx_t addr_key_ctx;
    ipl_ark_async_ctx_t      ark_ctx;       /* Reused across steps 1-3 */
    uint8_t                  address_key[16];
    int                      step;

    int             error_code;
    ipl_async_cb_t cmpl;
    void           *priv;
} ipl_ark_derive_ctx_t;

/**
 * @brief Derive full ARK set for a node on a given network (async)
 * @param root_key      RootKey (16 bytes, must remain valid until callback)
 * @param nid           Network ID
 * @param short_addr    Short address
 * @param long_addr     Long address
 * @param arks          Output ARK set (must remain valid until callback)
 * @param ctx           Context (must be zero-initialized, persist until callback)
 * @param cmpl          Completion callback (error_code=0 on success)
 * @param priv          Private data
 * @return IPL_OK if started, negative on error
 */
int ipl_ark_derive_set_async(const uint8_t root_key[16], uint16_t nid,
                             uint16_t short_addr, uint64_t long_addr,
                             ipl_ark_set_t *arks,
                             ipl_ark_derive_ctx_t *ctx,
                             ipl_async_cb_t cmpl, void *priv);

#ifdef __cplusplus
}
#endif

#endif /* IPL_IRT_H */
