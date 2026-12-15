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
 * Description: IP Link Protocol - Privacy obfuscation (async, AES-CTR)
 *   Based on spec Section 3.3.1.11
 *
 *   Obfuscates the private header fields ([FID] || SEQ || SRC) using a
 *   single AES-CCM CTR-mode keystream block derived from the PrivacyKey
 *   and the 13-byte PrivacySeed (used as the CCM nonce):
 *
 *     PrivacySeed = 0x00 || KEYID32 || MIC      (13 octets = CCM nonce)
 *     CTR block   = 0x01 || PrivacySeed || ctr(2 BE)   (CCM format)
 *     Keystream   = AES(PrivacyKey, CTR_block)   (start at ctr=1; ctr=0
 *                                                 is discarded per spec)
 *     ObfData     = ([FID] || SEQ || SRC) XOR Keystream[0..obf_len-1]
 *
 *   The operation is symmetric (XOR), so deobfuscation uses the same call.
 *
 *   Inputs that must remain valid until the callback fires:
 *     - privacy_key (16 bytes)
 *     - data buffer (in-place obfuscation, up to 16 bytes)
 *     - mic (8 bytes, only used to build the PrivacySeed; may be freed
 *            after ipl_privacy_ctr_async() returns)
 */

#ifndef IPL_PRIVACY_H
#define IPL_PRIVACY_H

#include "ipl_types.h"
#include "ipl_config.h"
#include "ipl_crypto_async.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum bytes obfuscated by a single AES-CTR block:
 *   [FID](0/1) || SEQ(4) || SRC(2/8) = 6..13 octets, fits in one 16-byte block.
 */
#define IPL_PRIVACY_MAX_OBF_LEN   13

/* ======================================================================== *
 *  Privacy Obfuscation Context (async)
 *  Caller must keep this alive until the completion callback fires.
 * ======================================================================== */

typedef struct ipl_privacy_ctx
{
    /* Caller-set inputs */
    uint8_t        *data;              /* Buffer to obfuscate in-place */
    uint8_t         data_len;          /* 1..IPL_PRIVACY_MAX_OBF_LEN */

    /* Internal */
    uint8_t         ctr_block[16];     /* CCM-CTR block: 0x01||PS||ctr(2) */
    uint8_t         key_rev[16];       /* Reversed PrivacyKey for ipl_e */
    uint8_t         ctr_rev[16];       /* Reversed ctr_block for ipl_e */

    /* Completion */
    ipl_async_cb_t  cmpl;
    void           *priv;
} ipl_privacy_ctx_t;

/**
 * @brief Async AES-CCM CTR obfuscation/deobfuscation of the private header
 *        fields ([FID] || SEQ || SRC).
 *
 *        Generates one AES-CCM CTR keystream block from PrivacyKey and the
 *        PrivacySeed (= 0x00 || KEYID32 || MIC), used as the CCM nonce.
 *        Counter starts at 1 (the S0/authentication counter block is
 *        discarded per spec Section 3.2.6). XORs the keystream with the
 *        first @data_len bytes of @data in-place. Symmetric: the same
 *        call deobfuscates previously-obfuscated data.
 *
 * @param privacy_key  PrivacyKey (16 bytes, must remain valid until callback)
 * @param data         Buffer to obfuscate/deobfuscate in-place; must remain
 *                     valid until callback. Length 1..13 bytes.
 * @param data_len     Number of bytes in @data
 * @param keyid32      KEYID32 of the encryption key (used to build PrivacySeed)
 * @param mic          MIC of the PDU (8 bytes, used to build PrivacySeed;
 *                     copied into the context, caller may free after return)
 * @param ctx          Context (must be zero-initialized, persist until callback)
 * @param cmpl         Completion callback (error_code=0 on success, key=NULL)
 * @param priv         Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_privacy_ctr_async(const uint8_t privacy_key[16],
                          uint8_t *data, uint8_t data_len,
                          uint32_t keyid32, const uint8_t mic[8],
                          ipl_privacy_ctx_t *ctx,
                          ipl_async_cb_t cmpl, void *priv);

/* Backward-compat alias (operation is symmetric, so obfuscate==deobfuscate) */
static inline int ipl_privacy_obfuscate_async(const uint8_t privacy_key[16],
                                              uint8_t *data, uint8_t data_len,
                                              uint32_t keyid32,
                                              const uint8_t mic[8],
                                              ipl_privacy_ctx_t *ctx,
                                              ipl_async_cb_t cmpl, void *priv)
{
    return ipl_privacy_ctr_async(privacy_key, data, data_len,
                                 keyid32, mic, ctx, cmpl, priv);
}

static inline int ipl_privacy_deobfuscate_async(const uint8_t privacy_key[16],
                                                uint8_t *data, uint8_t data_len,
                                                uint32_t keyid32,
                                                const uint8_t mic[8],
                                                ipl_privacy_ctx_t *ctx,
                                                ipl_async_cb_t cmpl, void *priv)
{
    return ipl_privacy_ctr_async(privacy_key, data, data_len,
                                 keyid32, mic, ctx, cmpl, priv);
}

#ifdef __cplusplus
}
#endif

#endif /* IPL_PRIVACY_H */
