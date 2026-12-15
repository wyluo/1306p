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

#ifndef IPL_TYPES_H
#define IPL_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  Constants
 * ======================================================================== */

#define IPL_VERSION                 0       /* VER field: shall equal 0 */

#define IPL_SHORT_ADDR_SIZE         2       /* 16-bit short address */
#define IPL_LONG_ADDR_SIZE          8       /* 64-bit long address */
#define IPL_MIC_SIZE                8       /* 64-bit MIC */
#define IPL_KEY_SIZE                16      /* 128-bit AES key */
#define IPL_NONCE_SIZE              13      /* 104-bit CCM nonce */
#define IPL_SALT_SIZE               16      /* 128-bit salt */
#define IPL_IRT_SIZE                6       /* 6-byte Resolvable Tag */
#define IPL_ARK_SIZE                16      /* 128-bit ARK */
#define IPL_FCTL_SIZE               2       /* 16-bit FCTL */
#define IPL_NID_SIZE                2       /* 16-bit NID */
#define IPL_SEQ_SIZE                4       /* 32-bit SEQ */
#define IPL_FID_SIZE                1       /* 8-bit FID */
#define IPL_KEYID8_SIZE             1       /* 8-bit KEYID8 */
#define IPL_KEYID32_SIZE            4       /* 32-bit KEYID32 */

/* Broadcast address */
#define IPL_ADDR_BROADCAST          0xFFFF

/* Reserved NID for public/unencrypted communication */
#define IPL_NID_PUBLIC              0xFFFF

/* Default PSM for IP Link L2CAP */
#define IPL_L2CAP_PSM               0x0066  /* LE_SPSM_IP_LINK */

/* ======================================================================== *
 *  Enumerations
 * ======================================================================== */

/** IP Link PDU opcode (FCTL.OP, 3 bits) */
typedef enum
{
    IPL_OP_DATA = 0,                /* 0b000: Data PDU */
    IPL_OP_ACK  = 1,                /* 0b001: Acknowledgment PDU */
    IPL_OP_BACK = 2,                /* 0b010: Bearer Acknowledgment PDU */
    IPL_OP_RFU_3 = 3,               /* 0b011: RFU */
    IPL_OP_RFU_4 = 4,               /* 0b100: RFU */
    IPL_OP_RFU_5 = 5,               /* 0b101: RFU */
    IPL_OP_RFU_6 = 6,               /* 0b110: RFU */
    IPL_OP_RFU_7 = 7,               /* 0b111: RFU */
} ipl_opcode_t;

/** Bearer Selection Preference (FCTL.BPREF, 2 bits) */
typedef enum
{
    IPL_BPREF_CONTINUE_AE   = 0,    /* 0b00: Continue on current bearer */
    IPL_BPREF_PERIPHERAL    = 1,    /* 0b01: Connection as Peripheral */
    IPL_BPREF_CENTRAL       = 2,    /* 0b10: Connection as Central */
    IPL_BPREF_ANY           = 3,    /* 0b11: Either role */
} ipl_bpref_t;

/** Key type */
typedef enum
{
    IPL_KEY_NET_KEY,                /* Network Key (shared group key) */
    IPL_KEY_TEMP_PEER_KEY,          /* Temporary Peer Key (pairwise) */
} ipl_key_type_t;

/** Node type */
typedef enum
{
    IPL_NODE_FFN,                   /* Full Feature Node */
    IPL_NODE_BFN,                   /* Basic Feature Node */
} ipl_node_type_t;

/** Address type (for SRC/DST fields) */
typedef enum
{
    IPL_ADDR_SHORT,                 /* 16-bit short address */
    IPL_ADDR_LONG,                  /* 64-bit long address */
} ipl_addr_type_t;

/** Bearer type */
typedef enum
{
    IPL_BEARER_AE,                  /* Advertising Extensions bearer */
    IPL_BEARER_L2CAP,               /* L2CAP connection-oriented bearer */
} ipl_bearer_type_t;

/** Event types for core event loop */
typedef enum
{
    IPL_EVT_NONE,
    IPL_EVT_CONN_ESTABLISHED,       /* L2CAP connection established */
    IPL_EVT_CONN_DISCONNECTED,      /* L2CAP connection disconnected */
    IPL_EVT_ACK_TIMEOUT,            /* ACK retransmission timeout */
    IPL_EVT_TX_COMPLETE,            /* Transmission complete */
    IPL_EVT_TX_FAILED,              /* Transmission failed (max retries) */
    IPL_EVT_SEQ_NEAR_OVERFLOW,       /* Local SEQ near overflow, TX blocked
                                      * until upper layer provisions a new net key.
                                      * Event payload: ipl_seq_event_t. */
    IPL_EVT_SEQ_RESUMED,             /* New net key provisioned, local SEQ reset,
                                      * TX resumed. Event payload: ipl_seq_event_t. */
} ipl_event_type_t;

/** Security error codes */
typedef enum
{
    IPL_SEC_SUCCESS = 0,
    IPL_SEC_ERR_AUTH_FAILED,        /* MIC verification failed */
    IPL_SEC_ERR_REPLAY,             /* Replay attack detected (SEQ <= last) */
    IPL_SEC_ERR_KEY_NOT_FOUND,      /* No matching key for lookup */
    IPL_SEC_ERR_INVALID_PARAM,      /* Invalid parameter */
} ipl_sec_err_t;

/** General status codes */
typedef enum
{
    IPL_OK            = 0,
    IPL_ERR_GENERIC   = -1,
    IPL_ERR_NOMEM     = -2,
    IPL_ERR_INVAL     = -3,
    IPL_ERR_NOT_FOUND = -4,
    IPL_ERR_BUSY      = -5,
    IPL_ERR_TIMEOUT   = -6,
    IPL_ERR_PROTO     = -7,         /* Protocol error */
    IPL_ERR_SEQ_EXHAUSTED = -8,     /* Local SEQ near overflow, TX blocked until rekey */
} ipl_status_t;

/**
 * SEQ overflow protection threshold.
 *
 * When a network's local_seq reaches this value, the SEQ space of the
 * current net key is considered exhausted: continuing would risk wraparound
 * and (keyid, seq) collision with previously sent packets. TX is halted and
 * the upper layer is notified to provision a new net key (with a new keyid32).
 * After rekey, local_seq is reset to 0 and TX resumes.
 */
#define IPL_SEQ_NEAR_OVERFLOW_THRESHOLD  (0xFFFFFF00u)

/* ======================================================================== *
 *  Structures
 * ======================================================================== */

/**
 * IP Link address union (16-bit short or 64-bit long).
 * Both are stored in network byte order (big-endian).
 */
typedef struct
{
    union
    {
        uint16_t short_addr;
        uint64_t long_addr;
    } addr;
    ipl_addr_type_t type;
} ipl_addr_t;

/**
 * Frame Control (FCTL) field - 16 bits.
 * See spec Table 3.2.
 */
typedef struct
{
    uint8_t  ver     : 2;           /* Version, shall be 0 */
    uint8_t  op      : 3;           /* Opcode (ipl_opcode_t) */
    uint8_t  ar      : 1;           /* Acknowledgment Requested */
    uint8_t  md      : 1;           /* More Data */
    uint8_t  kip     : 1;           /* Key Identifier Present */
    uint8_t  saz     : 1;           /* Source Address Size: 0=16bit, 1=64bit */
    uint8_t  daz     : 1;           /* Destination Address Size: 0=16bit, 1=64bit */
    uint8_t  bpref   : 2;           /* Bearer Selection Preference */
    uint8_t  rfu     : 4;           /* Reserved for Future Use */
} ipl_fctl_t;

/**
 * Key Lookup Data (per spec Table A.1).
 * Used to find a key in the key table.
 */
typedef struct
{
    uint16_t nid;                   /* Network Identifier */
    bool     kip;                   /* KIP=1: KEYID8 present; KIP=0: use DST */
    uint8_t  keyid8;                /* Used when KIP=1 */
    uint64_t dst;                   /* Used when KIP=0 (TempPeerKey) */
} ipl_key_lookup_t;

/**
 * Key Record (per spec Table A.2).
 * Stores a RootKey and its associated metadata.
 */
typedef struct
{
    uint8_t       root_key[IPL_KEY_SIZE];      /* NetKey or TempPeerKey */
    uint32_t      keyid32;                      /* Full key identifier */
    ipl_key_type_t type;                        /* NetKey or TempPeerKey */
    uint16_t      nid;                          /* Associated NID */
    uint64_t      dst;                          /* Peer DST address (TempPeerKey only, 0 for NetKey) */

    /* Derived keys (cached after derivation) */
    uint8_t       encryption_key[IPL_KEY_SIZE];
    uint8_t       privacy_key[IPL_KEY_SIZE];
    bool          derived;                      /* Whether keys have been derived */
} ipl_key_record_t;

/**
 * ARK type: identifies which ARK variant a DBAF decision instruction uses.
 */
typedef enum
{
    IPL_ARK_TYPE_SHORT     = 0,  /* ARK for short unicast address */
    IPL_ARK_TYPE_LONG      = 1,  /* ARK for long address */
    IPL_ARK_TYPE_BROADCAST = 2,  /* ARK for broadcast address */
} ipl_ark_type_t;

/**
 * ARK set for a node on a given network.
 */
typedef struct
{
    uint8_t short_ark[IPL_ARK_SIZE];     /* ARK for short unicast address */
    uint8_t long_ark[IPL_ARK_SIZE];      /* ARK for long address */
    uint8_t broadcast_ark[IPL_ARK_SIZE]; /* ARK for broadcast address */
} ipl_ark_set_t;

/** @brief Single DBAF decision instruction entry */
typedef struct
{
    ipl_ark_type_t  type;     /* ARK variant: short / long / broadcast */
    uint8_t         ark[16];  /* ARK: 16 bytes, used by controller to resolve IRT */
    uint16_t        nid;      /* Network ID to match */
} ipl_decision_inst_t;

/**
 * IP Link PDU (internal representation).
 * See spec Table 3.1.
 */
typedef struct
{
    /* FCTL decomposed fields */
    ipl_fctl_t    fctl;

    /* Fixed header fields */
    uint16_t      nid;                  /* Network Identifier */

    /* Optional fields (present based on FCTL) */
    uint8_t       keyid8;               /* KEYID8 (if KIP=1) */
    uint8_t       fid;                  /* FID (if AR=1 or OP=ACK) */

    /* Sequence number */
    uint32_t      seq;                  /* Sequence number */

    /* Addresses */
    ipl_addr_t    src;                  /* Source address */
    ipl_addr_t    dst;                  /* Destination address */

    /* Payload */
    uint8_t       payload[249];         /* Max payload buffer */
    uint16_t      payload_len;

    /* Mic (authenticated after decryption) */
    uint8_t       mic[IPL_MIC_SIZE];

    /* RX handle for deferred ACK (cfm) path.
     * Set by RX path when AR=1; upper layer passes it back via
     * ipl_ctrl_cfm() to trigger ACK TX. Opaque to upper layer. */
    void         *rx_handle;

    /* Bearer on which this PDU was received.
     * IPL_BEARER_AE for advertising Extensions, IPL_BEARER_L2CAP for L2CAP CoC.
     * Set by RX path before recv_cb invocation; left at default (IPL_BEARER_AE,
     * which is 0) on TX-built PDUs — TX-side bearer selection happens
     * separately based on (dst, nid) lookup. Upper layer may read this in
     * recv_cb to know which transport delivered the PDU. */
    ipl_bearer_type_t bearer;
} ipl_pdu_t;

/**
 * Neighbor table entry (per spec Table A.3).
 */
typedef struct
{
    uint16_t          short_addr;       /* Short address of neighbor */
    uint64_t          long_addr;        /* IPL long address (64-bit, from PDU) */
    uint8_t           bdaddr[6];        /* BLE device address for GAP operations */
    uint16_t          nid;              /* Network identifier this neighbor belongs to */
    uint32_t          last_seq;         /* Last authenticated SEQ */
    ipl_key_lookup_t  key_lookup;       /* Reference to KeyRecord */
    ipl_ark_set_t     arks;             /* ARKs for this neighbor */
    uint16_t          conn_handle;      /* L2CAP conn handle (0 if none) */
    uint8_t           l2cap_channel;    /* L2CAP channel ID (0 if none) */
    bool              valid;
} ipl_neighbor_entry_t;

/**
 * TX request from upper layer.
 */
typedef struct
{
    uint16_t            nid;            /* Network ID */
    uint32_t            keyid32;        /* Key identifier */
    ipl_addr_t          src;            /* Source address */
    ipl_addr_t          dst;            /* Destination address */
    bool                ar;             /* ACK requested */
    bool                md;             /* More data queued */
    ipl_bpref_t         bpref;          /* Bearer preference */
    const uint8_t      *payload;        /* Payload data */
    uint16_t            payload_len;    /* Payload length */
    /* Opaque 32-bit upper-layer token. Carried untouched through the TX
     * pipeline and RTX state machine, then reported back in ipl_tx_result_t
     * and in IPL_EVT_TX_COMPLETE / TX_FAILED / ACK_TIMEOUT events. Lets
     * the upper layer correlate a completion/event back to the original
     * ipl_send() call without maintaining its own seq/fid -> request map.
     * May be 0 if not used. */
    uint32_t            user_token;
} ipl_tx_request_t;

/**
 * Core event for event loop.
 */
typedef struct
{
    ipl_event_type_t  type;
    union
    {
        struct
        {
            uint16_t  conn_handle;
            uint32_t  l2cap_handle;
            uint8_t   result;
        } conn;
        struct
        {
            uint16_t  nid;             /* Network identifier */
            uint8_t   fid;             /* Frame identifier */
            uint32_t  seq;             /* Sequence number */
            uint64_t  dst;             /* Destination address */
            uint8_t   retry_count;     /* Retry count at time of event */
            int       error_code;      /* For TX_FAILED: error code, 0 otherwise */
            uint32_t  user_token;      /* Opaque token from the original
                                         ipl_send() call; lets upper layer
                                         correlate this completion/event back
                                         to its send request. */
        } tx_event;                   /* Payload for TX_COMPLETE/TX_FAILED/ACK_TIMEOUT */
        struct
        {
            uint16_t  nid;             /* Network whose SEQ exhausted/resumed */
            uint32_t  seq;             /* Current local_seq at the time of event */
            uint32_t  keyid32;         /* For SEQ_RESUMED: the new net key id */
        } seq_event;
    } data;
} ipl_event_t;

/**
 * Upper layer receive callback.
 * @param pdu     Received and authenticated PDU
 */
typedef void (*ipl_recv_cb)(const ipl_pdu_t *pdu);

/**
 * Upper layer event callback.
 * @param event   Event type and data
 */
typedef void (*ipl_event_cb)(const ipl_event_t *event);

/**
 * Network context — per-NID state for a node.
 *
 * Each network (identified by NID) has its own addresses, ARK set, and local SEQ.
 * - FFN nodes create networks via ipl_ffn_create_network().
 * - BFN nodes do not create networks; they join existing ones via key provisioning.
 */
typedef struct
{
    uint16_t      nid;                  /* Network identifier */
    uint16_t      short_addr;           /* Short address on this network */
    uint64_t      long_addr;            /* Long address on this network */
    uint8_t       bdaddr[6];            /* BLE device address for this network */
    ipl_ark_set_t arks;                 /* ARK short/long/broadcast for this network */
    bool          arks_valid;           /* Whether ARKs have been derived */
    uint32_t      local_seq;            /* Per-network monotonically increasing SEQ */
    bool          active;               /* Whether this network context is in use */
    bool          running;              /* Whether this network's AE adv/scan is started */
    bool          tx_blocked;           /* TX halted: SEQ near overflow, awaiting rekey */
    uint32_t      current_keyid32;      /* Active net key id (used to detect rekey) */
} ipl_network_ctx_t;

/**
 * IP Link configuration.
 *
 * Only capability initialization and sizing parameters are set here.
 * Network parameters (NID, addresses) and callbacks are passed separately:
 *   - recv_cb, event_cb are passed to ipl_init()
 *   - Network creation is done via ipl_ffn_create_network() (FFN only)
 *   - Key/address management is done via dedicated API calls
 *
 * Table size field explanation:
 *   Setting to 0 means using the corresponding IPL_CFG_* compile-time default value.
 *   Upper layer applications can modify these values before initialization to achieve
 *   runtime dynamic configuration.
 */
typedef struct
{
    /* ---- Node identity (capability only) ---- */
    ipl_node_type_t node_type;          /* FFN or BFN */
    ipl_bpref_t     role_pref;          /* Default role preference */

    /* ---- Dynamic sizing (runtime configuration for upper layer app, 0=use compile-time default) ---- */
    uint16_t        max_keys;           /* Key table size (IPL_CFG_MAX_KEYS) */
    uint16_t        neighbor_table_size;/* Neighbor table size (IPL_CFG_NEIGHBOR_TABLE_SIZE) */
    uint8_t         max_retransmit;     /* Number of concurrent retransmission entries (IPL_CFG_MAX_RETRANSMIT) */
    uint8_t         max_irt;            /* Maximum IRT registration count (IPL_CFG_MAX_IRT) */
    uint8_t         max_l2cap_conn;     /* Maximum L2CAP connection count (IPL_CFG_MAX_L2CAP_CONN) */
    uint8_t         wq_max_events;      /* Work queue event pool size (IPL_CFG_WQ_MAX_EVENTS) */
    uint8_t         rx_pool_size;       /* RX context pool size */
    uint8_t         sync_tx_pool_size;  /* Synchronous TX context pool size */
    uint16_t        max_pdu;            /* Maximum PDU size (IPL_CFG_MAX_PDU) */

    /* ---- Protocol parameters (0/false = use compile-time default value) ---- */
    uint8_t         retry_count;        /* Maximum retransmission count (IPL_RETRY_COUNT) */
    uint32_t        ack_timeout_ms;     /* ACK timeout baseline (ms, IPL_ACK_TIMEOUT) */
    float           backoff_base;       /* Exponential backoff base (IPL_BACKOFF_BASE, 0.0=default) */
    float           backoff_jitter;     /* Backoff jitter coefficient (IPL_BACKOFF_JITTER, 0.0=default) */
    uint8_t         fid_start;          /* Starting FID (0=begin from 0; can be set to non-0 for verification samples) */

    /* ---- L2CAP CoC parameters (0 = use compile-time default value) ---- */
    uint16_t        l2cap_mtu;          /* L2CAP CoC MTU (IPL_L2CAP_MTU) */
    uint16_t        l2cap_mps;          /* L2CAP CoC MPS (IPL_L2CAP_MPS) */
    uint16_t        l2cap_init_credits; /* Initial credits (IPL_L2CAP_INIT_CREDITS) */
    uint16_t        l2cap_credit_step;  /* Credit step value (IPL_L2CAP_CREDIT_STEP) */
    uint32_t        l2cap_idle_timeout_ms; /* L2CAP idle timeout (ms, IPL_L2CAP_IDLE_TIMEOUT) */

} ipl_config_t;

/* ======================================================================== *
 *  Inline helpers
 * ======================================================================== */

/** Check if an address is the broadcast address */
static inline bool ipl_addr_is_broadcast(uint16_t addr)
{
    return addr == IPL_ADDR_BROADCAST;
}

/** Check if SRC is 64-bit long address */
static inline bool ipl_addr_is_long(ipl_addr_type_t type)
{
    return type == IPL_ADDR_LONG;
}

/** Get address size in bytes */
static inline uint8_t ipl_addr_size(ipl_addr_type_t type)
{
    return (type == IPL_ADDR_LONG) ? IPL_LONG_ADDR_SIZE : IPL_SHORT_ADDR_SIZE;
}

#ifdef __cplusplus
}
#endif

#endif /* IPL_TYPES_H */
