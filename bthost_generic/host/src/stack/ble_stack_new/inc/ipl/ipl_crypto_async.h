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
 * Description: IP Link Protocol - Async crypto operations
 *   All crypto operations are fully asynchronous (callback-based).
 *   No blocking calls, no busy-wait. Designed for BT thread usage.
 *
 *   Platform dependencies (provided by Bestechnic BLE stack):
 *     - gap_start_aes_128_encrypt(key, data, cmd_cb, priv, cont, cmpl)
 *         -> AES-128 ECB (BTLE byte order); cmd_cb is hci_cmd_evt_func_t,
 *            AES output (16 bytes) is in param->cmpl_event on completion.
 *     - smp_ah(k, prand, cb, priv)            -> Address hash (ah)
 *     - ipl_async_cb_t = void(*)(void*, int, const uint8_t*)  [see ipl_types.h]
 *
 *   ipl_e() is a thin in-house wrapper around gap_start_aes_128_encrypt
 *   that adapts the HCI-style hci_cmd_evt_func_t callback to the
 *   project-native ipl_async_cb_t signature, passing the AES output as
 *   the callback's `key` parameter. The wrapper is reentrant: it carries
 *   the ipl_async_cb_t function pointer via param->cmpl and the caller's
 *   priv via param->priv (both provided to gap_start_aes_128_encrypt),
 *   with NO static state.
 *
 *   Note: AES-CMAC is implemented in-house as ipl_cmac_be_async()
 *   (big-endian / RFC 4493) on top of ipl_e(); the platform
 *   smp_aes_cmac() is no longer used.
 */

#ifndef IPL_CRYPTO_ASYNC_H
#define IPL_CRYPTO_ASYNC_H

#include "ipl_types.h"
#include "ipl_config.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Big-Endian AES-CMAC (RFC 4493) Async State Machine
 *
 *  Platform smp_e() semantics (verified by device traces):
 *      smp_e(K, M) = rev(AES(rev(K), rev(M)))      (BTLE convention)
 *  Therefore standard AES(K, M) = rev(smp_e(rev(K), rev(M))).
 *
 *  This state machine implements RFC 4493 AES-CMAC (standard big-endian
 *  byte order) on top of smp_e(), replacing the platform smp_aes_cmac()
 *  whose byte-order convention differs.
 *
 *  Caller must embed an ipl_cmac_be_ctx_t inside its own context and keep
 *  it alive until the completion callback fires. The input message byte
 *  order is the caller's own (no reversal required); the produced tag is
 *  in standard big-endian/byte order.
 *
 *  Internally:
 *    - ctx->k = rev(K)               (stored once at entry)
 *    - input to smp_e = rev(blk)     (reversed just before the call)
 *    - AES result = rev(smp_e_out)   (reversed back to standard order)
 *
 *  States: L (subkey generation) -> CHAIN (blocks 0..n-2) -> FINAL (last)
 * ======================================================================== */

/** CMAC state machine steps */
typedef enum
{
    CMAC_BE_STATE_L     = 0,  /* Generate L = AES(K, 0) and subkeys K1/K2 */
    CMAC_BE_STATE_CHAIN = 1,  /* Process complete blocks 0..n-2 */
    CMAC_BE_STATE_FINAL = 2,  /* Process last block (padded) with K1/K2 */
} cmac_be_step_t;

/**
 * Async operation completion callback.
 *
 * Used by the crypto subsystem (AES-CMAC, CCM, k2, IRT, ARK, privacy) and
 * the key/security managers to signal completion of an asynchronous
 * operation that may span multiple ipl_e AES rounds.
 *
 * @param priv        Caller-provided context (set at operation start)
 * @param error_code  0 on success, negative IPL_ERR_* on failure
 * @param key         On success: operation-specific output (16 or 32 bytes,
 *                    callee-owned, valid only for the duration of the callback).
 *                    On failure: NULL.
 */
typedef void (*ipl_async_cb_t)(void *priv, int error_code, const uint8_t *key);

/** Big-endian AES-CMAC async context */
typedef struct
{
    /* Inputs (set at entry) */
    uint8_t         k[16];          /* Key, byte-reversed for smp_e */
    const uint8_t  *m;             /* Message pointer (caller-owned) */
    uint16_t        m_len;         /* Message length in bytes */
    ipl_async_cb_t cmpl;       /* Completion callback */
    void           *priv;           /* Caller private data */

    /* State machine */
    cmac_be_step_t step;           /* Current step */
    uint16_t        offset;        /* Byte offset of current block in m */
    uint16_t        n_blocks;      /* Total number of 16-byte blocks */
    uint8_t         l[16];         /* L = AES(K, 0^128) */
    uint8_t         k1[16];       /* Subkey K1 */
    uint8_t         k2[16];       /* Subkey K2 */
    uint8_t         c_prev[16];   /* Running CBC-MAC chain value */
    uint8_t         last_block[16]; /* Last block (padded + XOR'd with K1/K2) */
    uint8_t         in_rev[16];   /* Reversed input passed to smp_e */
} ipl_cmac_be_ctx_t;

/**
 * @brief Start async big-endian AES-CMAC (RFC 4493)
 *        On completion, ctx->cmpl() is invoked with the 16-byte MAC.
 * @param ctx    CMAC context (must persist until callback fires)
 * @param k      16-byte AES key
 * @param m      Message (may be NULL only if m_len == 0)
 * @param m_len  Message length in bytes
 * @param cb     Completion callback (receives 16-byte MAC)
 * @param priv   Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_cmac_be_async(ipl_cmac_be_ctx_t *ctx, const uint8_t k[16],
                      const uint8_t *m, uint16_t m_len,
                      ipl_async_cb_t cb, void *priv);

/* ======================================================================== *
 *  Platform AES-128 ECB Async Wrapper
 *
 *  ipl_e() wraps gap_start_aes_128_encrypt() and adapts its HCI-style
 *  callback (hci_cmd_evt_func_t) to the project-native ipl_async_cb_t.
 *
 *  Semantics (BTLE convention, verified by device traces):
 *      ipl_e(K, M) = rev(AES(rev(K), rev(M)))
 *
 *  The wrapper is reentrant: it carries the ipl_async_cb_t function
 *  pointer via param->cmpl and the caller's priv via param->priv,
 *  with NO static state. Multiple AES operations may be in flight
 *  concurrently (different K/M/cb/priv tuples), as long as each has
 *  its own priv/cb pair.
 *
 *  @param key   16-byte AES key (BTLE byte order, used as-is by platform)
 *  @param data  16-byte plaintext block (BTLE byte order, used as-is)
 *  @param func  Completion callback (ipl_async_cb_t); receives:
 *                  priv   = the priv passed to ipl_e()
 *                  status = 0 on success, negative IPL_ERR_* on failure
 *                  key    = 16-byte AES output (BTLE byte order) on success
 *                           (callee-owned, valid only for the callback
 *                           duration); NULL on failure
 *  @param priv  Caller-provided context (passed to func)
 *  @return true if AES op was started, false on immediate failure
 * ======================================================================== */
bool ipl_e(const uint8_t *key, const uint8_t *data,
           ipl_async_cb_t func, void *priv);

/* ======================================================================== *
 *  Big-Endian AES-CMAC Verification API
 *
 *  Convenience wrapper around ipl_cmac_be_async() that:
 *    - Saves the 16-byte tag in ctx->tag for the caller's callback
 *    - Logs the tag via IPL_LOG_INFO in upper-case hex so the result
 *      can be diffed against known test vectors (RFC 4493 Appendix B,
 *      Bluetooth sample data, etc.)
 *
 *  Caller must keep ctx alive until the completion callback fires.
 * ======================================================================== */

/** CMAC verification context (caller-allocated, must persist until callback) */
typedef struct
{
    ipl_cmac_be_ctx_t cmac_ctx;   /* Nested CMAC state machine */
    uint8_t           tag[16];    /* Result tag (filled by internal callback) */
    ipl_async_cb_t cmpl;      /* Caller's completion callback */
    void             *priv;       /* Caller's private data */
} ipl_cmac_be_verify_ctx_t;

/**
 * @brief Verify big-endian AES-CMAC for a (key, message) pair
 *
 *  Computes CMAC(k, m) and:
 *    1. Logs the 16-byte result as: "CMAC-BE verify: <32 hex upper>"
 *    2. Invokes the caller's completion callback with the tag
 *
 *  Typical usage (compare against RFC 4493 Appendix B):
 *    static ipl_cmac_be_verify_ctx_t s_vctx;
 *    ipl_cmac_be_verify_async(&s_vctx, key, msg, msg_len, my_cb, NULL);
 *
 * @param ctx    Verification context (must persist until callback)
 * @param k      16-byte AES key (standard byte order)
 * @param m      Message (standard byte order; may be NULL if m_len == 0)
 * @param m_len  Message length in bytes
 * @param cmpl   Completion callback (receives 16-byte tag, or NULL on error)
 * @param priv   Private data for callback
 * @return IPL_OK if started, negative on error
 */
int ipl_cmac_be_verify_async(ipl_cmac_be_verify_ctx_t *ctx,
                             const uint8_t k[16],
                             const uint8_t *m, uint16_t m_len,
                             ipl_async_cb_t cmpl, void *priv);

/* ======================================================================== *
 *  CCM Async State Machine
 *
 *  AES-128-CCM with N=13, M=8, L=2 (per IP Link spec).
 *  The CCM operation is split into multiple asynchronous AES steps:
 *
 *    Auth phase:  B0 -> AAD blocks -> Data blocks
 *    Encrypt phase: S0 (counter 0) -> CTR 1..N blocks
 *
 *  Each step calls ipl_e() and the callback advances to the next step.
 *  The caller must allocate and zero-initialize ipl_ccm_async_ctx_t,
 *  which persists until the completion callback is invoked.
 * ======================================================================== */

/** CCM state machine states */
#define CCM_ASYNC_STATE_IDLE       0
#define CCM_ASYNC_STATE_B0         1   /* Auth: encrypt B0 block */
#define CCM_ASYNC_STATE_AAD        2   /* Auth: process AAD blocks */
#define CCM_ASYNC_STATE_DATA       3   /* Auth: process data blocks */
#define CCM_ASYNC_STATE_S0         4   /* Enc: encrypt counter 0 */
#define CCM_ASYNC_STATE_CTR        5   /* Enc: encrypt counters 1..N */
#define CCM_ASYNC_STATE_DONE       6   /* Done: error or completion */

/** CCM async context (caller must zero-initialize before use) */
typedef struct
{
    /* ---- Input parameters (set by caller) ---- */
    const uint8_t  *k;              /* Encryption key (16 bytes) */
    uint8_t         nonce[13];      /* Nonce */
    const uint8_t  *aad;            /* Additional authenticated data */
    uint16_t        aad_len;        /* AAD length */
    const uint8_t  *data;           /* Plaintext (encrypt) or ciphertext (decrypt) */
    uint16_t        data_len;       /* Data length */
    bool            encrypt;        /* true=encrypt, false=decrypt */
    uint8_t        *output;         /* Output buffer (same length as data) */
    uint8_t         mic[8];         /* For encrypt: output MIC; for decrypt: input MIC */

    /* ---- Internal state machine ---- */
    uint8_t         state;          /* Current state (CCM_ASYNC_STATE_*) */
    uint16_t        block_idx;      /* Current block index */
    uint16_t        aad_total;      /* Total AAD bytes with length prefix */
    uint8_t         x[16];          /* Running CBC-MAC value */
    uint8_t         s0[16];         /* S0 = E(K, Counter_0) */
    uint8_t         ctb[16];        /* Current counter block */
    uint8_t         aad_buf[258];   /* AAD buffer (2 len + up to 256 AAD) */
    uint8_t         mic_computed[8]; /* Computed MIC for decrypt verification */
    uint8_t         k_rev[16];      /* Reversed K for ipl_e (BTLE convention) */
    uint8_t         in_rev[16];     /* Reversed input block for ipl_e */

    /* ---- Completion ---- */
    int             error_code;     /* Error code, set before callback */
    ipl_async_cb_t cmpl;        /* Completion callback */
    void           *priv;           /* Private data for completion callback */
} ipl_ccm_async_ctx_t;

/**
 * @brief Start async CCM encryption
 *        Enters the state machine, which will call ctx->cmpl() on completion.
 * @param ctx  CCM context (must be zero-initialized, must persist until callback)
 * @return IPL_OK if started, negative on error
 */
int ipl_ccm_encrypt_async(ipl_ccm_async_ctx_t *ctx);

/**
 * @brief Start async CCM decryption
 *        Enters the state machine, which will call ctx->cmpl() on completion.
 *        On success, callback receives error_code=0 and key=NULL.
 *        On auth failure, callback receives error_code=IPL_SEC_ERR_AUTH_FAILED.
 * @param ctx  CCM context (must be zero-initialized, must persist until callback)
 * @return IPL_OK if started, negative on error
 */
int ipl_ccm_decrypt_async(ipl_ccm_async_ctx_t *ctx);

/* ======================================================================== *
 *  CCM Format Helpers (synchronous, no blocking)
 * ======================================================================== */

/**
 * @brief Build the CCM B0 authentication block
 */
void ipl_ccm_format_b0(const uint8_t nonce[13],
                       uint16_t aad_len, uint16_t msg_len,
                       uint8_t b0[16]);

/**
 * @brief Build the CCM AAD block with length prefix
 * @return Total bytes written to aad_buf (including length prefix)
 */
uint16_t ipl_ccm_format_aad(const uint8_t *aad, uint16_t aad_len,
                            uint8_t *aad_buf);

/**
 * @brief Format a CCM counter block
 * @param ctr    Counter value (0, 1, 2, ...)
 * @param nonce  Nonce (13 bytes)
 * @param ctb    Output counter block (16 bytes)
 */
void ipl_ccm_format_ctr(uint16_t ctr, const uint8_t nonce[13],
                        uint8_t ctb[16]);

/* ======================================================================== *
 *  k2 Key Derivation (async)
 *
 *  IP Link Protocol / Validation Specification:
 *    SALT = s1("ipl2") = AES-CMAC(0^128, "ipl2")          [CONSTANT]
 *    T    = AES-CMAC_SALT(N)                               (N = RootKey)
 *    T0   = empty
 *    T1   = AES-CMAC_T(T0 || P || 0x01) = AES-CMAC_T(P || 0x01)
 *    T2   = AES-CMAC_T(T1 || P || 0x02)
 *    T3   = AES-CMAC_T(T2 || P || 0x03)
 *    k2(N, P) = (T1 || T2 || T3) mod 2^256 = T2 || T3   (last 32 bytes)
 *
 *  Output (callback): 32 bytes = encryption_key(T2) || privacy_key(T3)
 *
 *  Optimization: since SALT only depends on the fixed key 0^128 and the
 *  fixed string "ipl2", it is a compile-time constant. The original
 *  runtime s1("ipl2") computation has been removed and replaced by the
 *  precomputed constant below.
 * ======================================================================== */

/* Precomputed SALT = s1("ipl2") = AES-CMAC(0^128, "ipl2")
 * Verified by:
 *   - RFC 4493 reference vectors (CMAC(0,"test") = B73CEFBD..)
 *   - Python `cryptography` library
 *   - BTLE ipl_e trace verification on target hardware
 */
extern const uint8_t IPL_K2_SALT[16];

/**
 * @brief k2 key derivation context
 */
typedef struct
{
    /* Input */
    const uint8_t  *n;              /* RootKey N (16 bytes) */
    const uint8_t  *p;              /* Salt material P (>=1 byte) */
    uint16_t        p_len;          /* P length in bytes (max 16) */
    uint8_t         p_buf[16];      /* Internal buffer for p (convenience) */
    uint8_t         n_buf[16];      /* Internal buffer for n (stability for async) */
    uint8_t         encryption_key[16];   /* = T2 */
    uint8_t         privacy_key[16];      /* = T3 */

    /* Internal state */
    int             step;           /* 1..4 (1=T, 2=T1, 3=T2=enc, 4=T3=priv) */
    uint8_t         t[16];          /* T = AES-CMAC(SALT, N) */
    uint8_t         t1[16];         /* T1 (chained into T2 input) */
    uint8_t         t2[16];         /* T2 (chained into T3 input) */
    /* Largest CMAC input is T1||P||0x02 or T2||P||0x03 = 16+16+1 = 33 bytes */
    uint8_t         cmac_input[33];
    ipl_cmac_be_ctx_t cmac_ctx;     /* Nested big-endian CMAC state */

    /* Subkey cache for key T: steps 2, 3, 4 all use T as the CMAC key.
     * Step 2 populates L(T)/K1(T)/K2(T); steps 3 & 4 reuse them, skipping
     * 2 redundant ipl_e AES calls. */
    bool            subkeys_cached;
    uint8_t         cached_l[16];
    uint8_t         cached_k1[16];
    uint8_t         cached_k2[16];

    /* Completion */
    int             error_code;
    ipl_async_cb_t cmpl;
    void           *priv;
} ipl_k2_async_ctx_t;

/**
 * @brief Start async k2 key derivation
 *        On completion, callback receives key pointing to 32 bytes:
 *        key[0:16] = encryption_key, key[16:32] = privacy_key
 * @param ctx  k2 context (must be zero-initialized, must persist until callback)
 * @return IPL_OK if started, negative on error
 */
int ipl_k2_async(ipl_k2_async_ctx_t *ctx);

#ifdef __cplusplus
}
#endif

#endif /* IPL_CRYPTO_ASYNC_H */
