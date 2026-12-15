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

/*
 * Description: IP Link Protocol - Security utilities
 *   Pure utility functions ONLY (non-blocking, no crypto operations).
 *   All async crypto operations are in ipl_crypto_async.h.
 *
 *   This file provides:
 *     - Nonce construction (ipl_build_nonce)
 *     - AAD construction (ipl_build_aad)
 *     - FCTL pack/unpack helpers
 *     - CCM format helpers (delegated to ipl_crypto_async.h)
 */

#ifndef IPL_SECURITY_H
#define IPL_SECURITY_H

#include <stdint.h>
#include <stdbool.h>
#include "ipl_types.h"
#include "ipl_config.h"
#include "ipl_crypto_async.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Nonce Construction for IP Link (spec Section 3.3.1.8)
 *  nonce[13] = SEQ(4B) || SRC(8B) || 0x00
 * ======================================================================== */

/**
 * @brief Build the CCM nonce from SEQ and SRC
 * @param seq     Sequence number (4 bytes, big-endian)
 * @param src     Source address (8 bytes, 0-padded for short)
 * @param nonce   Output nonce (13 bytes)
 */
void ipl_build_nonce(uint32_t seq, uint64_t src, uint8_t nonce[13]);

/* ======================================================================== *
 *  AAD Construction for IP Link (spec Section 3.3.1.9)
 *  AAD = FCTL || NID || [KEYID8] || [FID]
 * ======================================================================== */

/**
 * @brief Build the CCM AAD from an IP Link PDU header
 * @param fctl    FCTL bytes (2 bytes)
 * @param nid     NID (2 bytes)
 * @param keyid8  KEYID8 (may be NULL if KIP=0)
 * @param fid     FID (may be NULL if AR=0)
 * @param aad     Output AAD buffer (must be at least 6 bytes)
 * @param aad_len Output AAD length
 */
void ipl_build_aad(const uint8_t fctl[2], uint16_t nid,
                   const uint8_t *keyid8, const uint8_t *fid,
                   uint8_t *aad, uint8_t *aad_len);

/* ======================================================================== *
 *  Convenience: Start async k2 from NetKey
 *  On completion, callback receives 32 bytes: enc_key || priv_key
 * ======================================================================== */

/**
 * @brief Start async key derivation from a NetKey
 *        p = NID || 0x00
 * @param net_key         NetKey (16 bytes)
 * @param nid             Network Identifier (2 bytes)
 * @param ctx             k2 context (must be zero-initialized, persist until callback)
 * @param cmpl            Completion callback
 * @param priv            Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_key_derive_from_netkey_async(const uint8_t net_key[16],
                                     uint16_t nid,
                                     ipl_k2_async_ctx_t *ctx,
                                     ipl_async_cb_t cmpl, void *priv);

/* ======================================================================== *
 *  Convenience: Start async k2 from TempPeerKey
 *  On completion, callback receives 32 bytes: enc_key || priv_key
 * ======================================================================== */

/**
 * @brief Start async key derivation from a TempPeerKey
 *        p = SRC || DST (16 bytes)
 * @param tp_key          TempPeerKey (16 bytes)
 * @param src             Source address (8 bytes)
 * @param dst             Destination address (8 bytes)
 * @param ctx             k2 context (must be zero-initialized, persist until callback)
 * @param cmpl            Completion callback
 * @param priv            Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_key_derive_from_tpk_async(const uint8_t tp_key[16],
                                  const uint64_t src,
                                  const uint64_t dst,
                                  ipl_k2_async_ctx_t *ctx,
                                  ipl_async_cb_t cmpl, void *priv);

/* ======================================================================== *
 *  Address Key Derivation (async)
 *  AddressKey = AES-CMAC(RootKey, 0x02 || 0x00 || NID || 0x00)^15
 *  15 iterations of AES-CMAC -> callback receives 16-byte AddressKey
 * ======================================================================== */

/**
 * @brief Async AddressKey derivation context
 */
typedef struct
{
    /* Input */
    const uint8_t  *root_key;
    uint16_t        nid;

    /* Internal */
    int             iteration;
    uint8_t         temp[16];
    uint8_t         cmac_input[5];
    ipl_cmac_be_ctx_t cmac_ctx;    /* Nested big-endian CMAC state */

    /* Completion */
    int             error_code;
    ipl_async_cb_t cmpl;
    void           *priv;
} ipl_addr_key_async_ctx_t;

/**
 * @brief Start async AddressKey derivation
 *        AddressKey = AES-CMAC(RootKey, 0x02 || 0x00 || NID || 0x00)^15
 * @param ctx  Context (must be zero-initialized, persist until callback)
 * @return IPL_OK if started, negative on error
 */
int ipl_derive_address_key_async(ipl_addr_key_async_ctx_t *ctx);

/* ======================================================================== *
 *  ARK Derivation (async)
 *  ARK = AES-CMAC(AddressKey, addr_type || NID || address)
 *  Single AES-CMAC call -> callback receives 16-byte ARK
 *
 *  Reentrancy: ipl_derive_ark_async uses caller-owned storage
 *  (ipl_ark_async_ctx_t) for both the CMAC state machine and the
 *  input buffer, so concurrent derivations on different contexts are
 *  safe. Each context must not be reused for a new derivation until
 *  the previous one's callback has fired.
 * ======================================================================== */

/**
 * @brief Caller-owned ARK derivation context
 *
 * Embeds:
 *   - ipl_cmac_be_ctx_t cmac_ctx: AES-CMAC state (RFC 4493)
 *   - input[11]: CMAC input buffer (5 bytes for short/broadcast,
 *     11 for long). The buffer is filled by ipl_derive_ark_async()
 *     and read asynchronously by the CMAC state machine, so it
 *     must persist until the callback fires.
 *
 * The caller should allocate this inside a long-lived struct
 * (e.g., ipl_tx_ctx_t, ipl_ark_derive_ctx_t). It may be reused
 * for successive derivations provided each completes before the
 * next starts.
 */
typedef struct
{
    ipl_cmac_be_ctx_t cmac_ctx;   /* AES-CMAC state (RFC 4493) */
    uint8_t           input[11];   /* CMAC input: 0x00/0x01 || NID || addr */
} ipl_ark_async_ctx_t;

/**
 * @brief Async ARK derivation (reentrant: caller-owned ctx + input)
 *        ARK = AES-CMAC(AddressKey, addr_type || NID || address)
 *
 *        Wrapper around ipl_cmac_be_async() using the caller-provided
 *        context. The caller must keep ctx, address_key, and (via ctx)
 *        the input buffer alive until the completion callback fires.
 *
 * @param ctx          Caller-owned ARK async context (must persist
 *                     until callback)
 * @param address_key  AddressKey (16 bytes, must persist until callback)
 * @param nid          Network Identifier
 * @param addr         Short (16-bit) or Long (64-bit) address
 * @param is_long      true for long address, false for short
 * @param func         Completion callback (receives 16-byte ARK)
 * @param priv         Private data for callback
 * @return IPL_OK if started, negative IPL_ERR_* on error
 */
int ipl_derive_ark_async(ipl_ark_async_ctx_t *ctx,
                         const uint8_t address_key[16],
                         uint16_t nid,
                         uint64_t addr, bool is_long,
                         ipl_async_cb_t func, void *priv);

#ifdef __cplusplus
}
#endif

#endif /* IPL_SECURITY_H */
