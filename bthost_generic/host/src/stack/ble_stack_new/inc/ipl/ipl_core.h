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

#ifndef IPL_CORE_H
#define IPL_CORE_H

#include "ipl_types.h"
#include "ipl_config.h"
#include "ipl_workqueue.h"
#include "ipl_key_manager.h"
#include "ipl_crypto_async.h"
#include "ipl_privacy.h"
#include "ipl_irt.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  TX Result (reported to upper layer on completion)
 * ======================================================================== */

typedef struct
{
    uint16_t        nid;            /* Network ID */
    uint32_t        seq;            /* Sequence number */
    uint8_t         fid;            /* Frame ID (if AR=1) */
    ipl_bearer_type_t bearer;       /* Bearer used */
    bool            ack_received;   /* true if ACK was received (AR=1) */
    /* Opaque 32-bit upper-layer token, copied from ipl_tx_request_t at
     * send time and reported back here so the upper layer can correlate
     * the completion with the original request. */
    uint32_t        user_token;
} ipl_tx_result_t;

/* ======================================================================== *
 *  TX State Machine
 * ======================================================================== */

typedef enum
{
    IPL_TX_STATE_IDLE = 0,
    IPL_TX_STATE_KEY_DERIVE,     /* Derive EncryptionKey/PrivacyKey */
    IPL_TX_STATE_CCM_ENCRYPT,    /* CCM encrypt payload */
    IPL_TX_STATE_PRIVACY_OBF,    /* Privacy obfuscation */
    IPL_TX_STATE_IRT_GEN,        /* IRT generation for AE */
    IPL_TX_STATE_ENCODE_SEND,    /* Encode PDU + send via bearer */
    IPL_TX_STATE_RTX_START,      /* Start retransmission tracking */
    IPL_TX_STATE_DONE,           /* TX complete, call user callback */
} ipl_tx_state_t;

/**
 * @brief TX context (persists across async steps)
 *        Caller must keep this alive until the completion callback fires.
 */
typedef struct ipl_tx_ctx
{
    ipl_tx_state_t   state;
    ipl_pdu_t        pdu;
    ipl_key_record_t *key;       /* Pointer to key record (from key manager) */
    ipl_bearer_type_t bearer;
    uint8_t          pdu_buf[IPL_CFG_MAX_PDU];
    uint16_t         pdu_len;
    uint8_t          nonce[13];
    uint8_t          aad[8];
    uint8_t          aad_len;
    uint8_t          fctl_raw[2];

    /* Encrypted payload buffer: holds m = DST || IPLinkPayload as CCM input,
     * then ciphertext (same length) as CCM output. Encoded into the wire
     * PDU as the EncData field. */
    uint8_t          enc_buf[IPL_CFG_MAX_PDU];
    uint16_t         enc_len;

    /* Obfuscated private-header buffer: holds [FID] || SEQ || SRC (raw,
     * big-endian). After AES-CTR obfuscation it is encoded into the wire
     * PDU as the ObfData field. Max = 1 + 4 + 8 = 13 bytes. */
    uint8_t          obf_buf[IPL_PRIVACY_MAX_OBF_LEN];
    uint8_t          obf_len;

    /* Sub-contexts for async operations */
    ipl_key_derive_ctx_t  key_derive_ctx;
    ipl_ccm_async_ctx_t   ccm_ctx;
    ipl_privacy_ctx_t     privacy_ctx;
    ipl_irt_gen_ctx_t     irt_ctx;

    /* IRT / AddressKey derivation (for AE bearer) */
    bool                  has_irt;
    uint8_t               dst_irt[6];       /* Output IRT = hash(3) || prand(3) */
    uint8_t               ark[16];          /* ARK derived from AddressKey */
    ipl_addr_key_async_ctx_t addr_key_ctx;
    ipl_ark_async_ctx_t   ark_ctx;         /* Caller-owned ARK derive state */

    /* Upper layer callback */
    void (*cmpl)(void *priv, int error_code, const ipl_tx_result_t *result);
    void               *priv;

    /* Opaque 32-bit upper-layer token, copied from ipl_tx_request_t at
     * send time. Reported back in ipl_tx_result_t and in TX events so
     * the caller can correlate completions with the original request. */
    uint32_t            user_token;
} ipl_tx_ctx_t;

/* ======================================================================== *
 *  RX State Machine
 * ======================================================================== */

typedef enum
{
    IPL_RX_STATE_IDLE = 0,
    IPL_RX_STATE_KEY_DERIVE,     /* Derive keys for decryption */
    IPL_RX_STATE_PRIVACY_DEOBF,  /* Privacy deobfuscation */
    IPL_RX_STATE_REPLAY_CHECK,   /* Replay protection */
    IPL_RX_STATE_CCM_DECRYPT,    /* CCM decrypt + verify MIC */
    IPL_RX_STATE_ACK_SEND,       /* Send ACK if AR=1 */
    IPL_RX_STATE_DELIVER,        /* Deliver to upper layer */
    IPL_RX_STATE_DONE,           /* RX complete */
} ipl_rx_state_t;

/**
 * @brief RX context (persists across async steps)
 */
typedef struct ipl_rx_ctx
{
    ipl_rx_state_t    state;
    ipl_pdu_t         pdu;         /* Decoded PDU (work copy) */
    ipl_key_record_t *key;         /* Found key record */
    ipl_bearer_type_t bearer;
    uint8_t           nonce[13];
    uint8_t           aad[8];
    uint8_t           aad_len;
    uint8_t           fctl_raw[2];

    /* Encrypted payload buffer: holds the EncData field from the wire
     * PDU (ciphertext = AES-CCM(DST || IPLinkPayload)); after CCM
     * decryption it holds DST || IPLinkPayload in plaintext. */
    uint8_t           enc_buf[IPL_CFG_MAX_PDU];
    uint16_t          enc_len;

    /* Obfuscated private-header buffer: holds the ObfData field from
     * the wire PDU; after AES-CTR deobfuscation it holds
     * [FID] || SEQ || SRC (raw, big-endian). */
    uint8_t           obf_buf[IPL_PRIVACY_MAX_OBF_LEN];
    uint8_t           obf_len;

    /* Sub-contexts */
    ipl_key_derive_ctx_t  key_derive_ctx;
    ipl_privacy_ctx_t     privacy_ctx;
    ipl_ccm_async_ctx_t   ccm_ctx;

    /* Deferred control PDU (ACK/BACK) support: upper layer must explicitly
     * authorize via ipl_ctrl_cfm(). ctx stays allocated until control TX
     * completes (or stale cleanup reclaims it). */
    ipl_pdu_t         ctrl_pdu;       /* Pre-built ACK/BACK PDU (ready to TX) */
    bool              pending_ctrl;  /* true = waiting for ipl_ctrl_cfm() */
    uint32_t          recv_tick;      /* Tick at RX delivery (for stale GC) */
    ipl_tx_ctx_t     *ctrl_tx_ctx;   /* Dynamically allocated ctrl TX ctx */
} ipl_rx_ctx_t;

/* ======================================================================== *
 *  Core API (called by API layer and workqueue handlers)
 * ======================================================================== */

/**
 * @brief Initialize core module
 */
void ipl_core_init(const ipl_config_t *config);

/**
 * @brief Deinitialize core module
 */
void ipl_core_deinit(void);

/**
 * @brief Get global config
 */
const ipl_config_t *ipl_core_get_config(void);

/**
 * @brief Increment and get the local SEQ counter
 */
uint32_t ipl_core_next_seq(uint16_t nid);

/**
 * @brief Start a TX operation (async)
 *        Posts IPL_WQ_EVT_TX_REQUEST to workqueue.
 * @param ctx   TX context (must persist until callback)
 * @param req   TX request (copied into ctx)
 * @param cmpl  Completion callback
 * @param priv  Private data
 * @return IPL_OK if posted, negative on error
 */
int ipl_core_tx_start(ipl_tx_ctx_t *ctx, const ipl_tx_request_t *req,
                      void (*cmpl)(void *priv, int error_code, const ipl_tx_result_t *result),
                      void *priv);

/**
 * @brief Start ACK/BACK TX from a pre-built PDU (internal use).
 *
 * Used by ipl_ctrl_cfm() to send an ACK PDU. The ACK's op/fid/src/dst/nid
 * must already be set in @p ack_pdu (via ipl_control_build_ack). This
 * function skips req->ar / req->op parsing and key lookup is always
 * KIP=0 (TempPeerKey via DST).
 */
int ipl_core_tx_start_ack(ipl_tx_ctx_t *ctx, const ipl_pdu_t *ack_pdu,
                          void (*cmpl)(void *priv, int error_code, const ipl_tx_result_t *result),
                          void *priv);

/* ======================================================================== *
 *  Workqueue Event Handlers (called by ipl_workqueue_process)
 * ======================================================================== */

/**
 * @brief Register all workqueue event handlers
 */
void ipl_core_register_handlers(void);

/**
 * @brief Flush all local ARKs (from every active network context) to the
 *        controller's DBAF decision table.
 *
 * Local ARKs let the controller validate IRTs of incoming AE packets
 * addressed to us (peers generate IRTs using our ARK). This collects the
 * short/long/broadcast ARK of every active network whose ARKs are valid and
 * pushes them to the HAL in a single update.
 *
 * @return IPL_OK on success, error code on failure
 */
int ipl_core_flush_local_dbaf(void);

/* ======================================================================== *
 *  Upward Notifications (ADPT → IP Link core)
 *  These are called by the app layer's BLE stack callbacks to notify the
 *  IP Link core of events. Implemented in ipl_core.c (part of the stack).
 * ======================================================================== */

/** @brief Called when a PDU is received via any bearer */
void ipl_post_pdu_received(const uint8_t *data, uint16_t len,
                           ipl_bearer_type_t bearer);

#ifdef __cplusplus
}
#endif

#endif /* IPL_CORE_H */
