/*
 * SPDX-License-Identifier: LicenseRef-BluetoothSIG
 * File: ipl_api.h
 * Description: IP Link Protocol - Upper Layer API
 *   Entry point for applications and upper-layer protocols (IPv6/6LoWPAN)
 */

#ifndef IPL_API_H
#define IPL_API_H

#include "ipl_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  ADPT API Callback Table
 *  All function pointers below must be set by the app layer before
 *  calling ipl_init(). The stack dispatches through these callbacks.
 * ======================================================================== */

/** @brief Initialize the BLE controller for IP Link */
typedef int (*ipl_adpt_adv_set_param_cb)(void);
typedef int (*ipl_adpt_adv_set_data_cb)(const uint8_t *data, uint16_t len);
typedef int (*ipl_adpt_adv_enable_cb)(bool enable);

/* ---------- DBAF ---------- */
typedef int (*ipl_adpt_set_decision_data_cb)(const uint8_t *data, uint8_t len);
typedef int (*ipl_adpt_set_decision_instruct_cb)(const ipl_decision_inst_t *insts, uint8_t count);

/* ---------- Scanning ---------- */
typedef int (*ipl_adpt_scan_set_param_cb)(void);
typedef int (*ipl_adpt_scan_enable_cb)(bool enable);

/* ---------- BLE Connection ---------- */
typedef int (*ipl_adpt_ble_connect_cb)(const uint8_t peer_addr[6], uint16_t short_addr, uint16_t nid);

/** ADPT API callback table — app layer fills this and calls ipl_adpt_register_callbacks() */
typedef struct
{
    ipl_adpt_adv_set_param_cb                   adv_set_param;
    ipl_adpt_adv_set_data_cb                    adv_set_data;
    ipl_adpt_adv_enable_cb                      adv_enable;
    ipl_adpt_set_decision_data_cb               set_decision_data;
    ipl_adpt_set_decision_instruct_cb           set_decision_instruct;
    ipl_adpt_scan_set_param_cb                  scan_set_param;
    ipl_adpt_scan_enable_cb                     scan_enable;
    ipl_adpt_ble_connect_cb                     ble_connect;
} ipl_adpt_cbs_t;

/**
 * @brief Register the ADPT API callback table.
 *        Must be called by the app layer BEFORE ipl_init().
 * @param api  Pointer to callback table (contents are copied internally)
 */
void ipl_adpt_register_callbacks(const ipl_adpt_cbs_t *api);

/* ======================================================================== *
 *  IP Link Initialization and Lifecycle
 * ======================================================================== */

/**
 * @brief Initialize the IP Link protocol stack
 *        Only capability initialization and callback registration.
 *        Network parameters (NID, addresses) are configured separately
 *        via ipl_ffn_create_network() (FFN) or key/address provisioning (BFN).
 * @param config     IP Link configuration (sizing, protocol params, no network params)
 * @param recv_cb    Upper layer receive callback (data PDU received)
 * @param event_cb   Upper layer event callback (connection, disconnect, etc.)
 * @return IPL_OK on success
 */
int ipl_init(const ipl_config_t *config,
             ipl_recv_cb recv_cb,
             ipl_event_cb event_cb);

/**
 * @brief Deinitialize the IP Link protocol stack
 *        Stops all bearers and frees resources.
 */
void ipl_deinit(void);

/**
 * @brief Process IP Link events. Must be called periodically from the main loop.
 *        Handles retransmission timeouts, idle timeouts, and queued events.
 */
void ipl_process(void);

/* ======================================================================== *
 *  Network Management — Common (BFN + FFN)
 * ======================================================================== */
/**
 * @brief Add a root key (NetKey or TempPeerKey) and immediately derive
 *        encryption + privacy keys.
 *        The derived keys are stored persistently for direct use in subsequent
 *        TX/RX operations, eliminating repeated derivation from the root key.
 * @param nid       Network identifier
 * @param root_key  Root key (16 bytes): NetKey or TempPeerKey
 * @param keyid32   Key identifier (32-bit)
 * @param type      Key type: IPL_KEY_NET_KEY or IPL_KEY_TEMP_PEER_KEY
 * @param dst       Peer DST address (0 for NetKey; required for TempPeerKey)
 * @return IPL_OK on success
 */
int ipl_add_root_key(uint16_t nid, const uint8_t root_key[16],
                     uint32_t keyid32, ipl_key_type_t type, uint64_t dst);

/**
 * @brief Remove a root key from the key table
 *        The key must match both keyid32 and nid to be removed,
 *        preventing accidental cross-network key deletion.
 * @param nid      Network identifier the key belongs to
 * @param keyid32  Key identifier
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if no matching key
 */
int ipl_remove_root_key(uint16_t nid, uint32_t keyid32);

/**
 * @brief Add an address key and immediately generate ARK short/long/broadcast.
 *        The ARKs are stored in the network context and the HAL decision
 *        instructions are updated accordingly.
 * @param nid        Network identifier
 * @param addr_key   Address key (16 bytes)
 * @param short_addr Local short address on this network
 * @param long_addr  Local long address on this network
 * @param bdaddr     Local BLE device address (6 bytes)
 * @return IPL_OK on success
 */
int ipl_add_address_key(uint16_t nid, const uint8_t addr_key[16],
                        uint16_t short_addr, uint64_t long_addr, const uint8_t bdaddr[6]);

/**
 * @brief Add a neighbor node entry to the neighbor table
 *        Pre-populates the neighbor table so that direct L2CAP connections
 *        can look up the short address without needing AE interaction.
 *        The NID associates the neighbor with a specific network, enabling
 *        correct identification when multiple networks are active.
 * @param nid         Network identifier this neighbor belongs to
 * @param long_addr   Peer's 64-bit IPL long address (from PDU)
 * @param bdaddr      Peer's BLE device address (6 bytes)
 * @param short_addr  Peer's 16-bit short address
 * @return IPL_OK on success
 */
int ipl_add_neighbor(uint16_t nid, uint64_t long_addr,
                     const uint8_t bdaddr[6], uint16_t short_addr);

/* ======================================================================== *
 *  Network Management
 * ======================================================================== */

/**
 * @brief Create a new network context for an FFN node.
 *        Each network has its own NID, addresses, ARK set, and local SEQ.
 *        FFN nodes can manage multiple networks with distinct NIDs.
 * @param nid        Network identifier
 * @param short_addr Short address on this network
 * @param long_addr  Long address on this network
 * @param bdaddr     BLE device address (6 bytes)
 * @return IPL_OK on success
 */
int ipl_ffn_create_network(uint16_t nid, uint16_t short_addr,
                           uint64_t long_addr, const uint8_t bdaddr[6]);

/**
 * @brief Join an existing network for a BFN node.
 *        BFN nodes receive their network parameters (NID, addresses) from
 *        the FFN during the joining/provisioning process. This function
 *        creates a local network context so the BFN can:
 *          - Add address keys and derive ARKs for AE filtering
 *          - Generate/reply to PDUs with correct source addresses
 *          - Manage its local SEQ counter
 *        Without joining a network, the BFN has no address context and
 *        cannot filter AE packets or generate valid PDUs.
 * @param nid        Network identifier to join
 * @param short_addr Short address assigned to this BFN on this network
 * @param long_addr  Long address assigned to this BFN on this network
 * @param bdaddr     BLE device address (6 bytes)
 * @return IPL_OK on success, IPL_ERR_STATE if not initialized,
 *         IPL_ERR_INVAL if not BFN or NID reserved,
 *         IPL_ERR_EXISTS if NID already joined
 */
int ipl_bfn_join_network(uint16_t nid, uint16_t short_addr,
                         uint64_t long_addr, const uint8_t bdaddr[6]);

/**
 * @brief Set the initial local SEQ for a network.
 *        Used after First Trust Set or OOB Set to seed the local TX SEQ
 *        counter with a value agreed during trust establishment (e.g. the
 *        last SEQ the peer recorded for us, or a value carried via OOB).
 *        Must be called after the network context exists (FFN create /
 *        BFN join). Subsequent TX will continue from (local_seq + 1).
 * @param nid  Network identifier
 * @param seq  Initial local SEQ value to set
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if network context not found
 */
int ipl_set_local_seq(uint16_t nid, uint32_t seq);

/**
 * @brief Set the last authenticated SEQ recorded for a neighbor (OOB only).
 *        Used to seed the replay-protection window for an already-known
 *        neighbor when the initial SEQ has been conveyed via an out-of-band
 *        (OOB) channel (e.g. provisioning). The next PDU received from this
 *        neighbor must carry a SEQ strictly greater than this value.
 *        The neighbor must already be in the table (added via ipl_add_neighbor
 *        / ipl_add_peer).
 *
 *        Note: "Trust First Set" (taking the peer's initial SEQ from the
 *        first authenticated PDU) is handled internally by the stack in the
 *        RX path — the upper layer does NOT need to call this function for
 *        that case.
 *
 * @param short_addr  Neighbor's short address
 * @param nid         Network identifier
 * @param seq         Last authenticated SEQ (OOB value)
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if neighbor not in table
 */
int ipl_set_peer_last_seq(uint16_t nid, uint16_t short_addr, uint32_t seq);

/* ======================================================================== *
 *  Data Transmission
 * ======================================================================== */

/**
 * @brief Send an IP Link PDU
 *        The API handles: PDU encoding, security (encryption + MIC),
 *        address obfuscation, bearer selection, and retransmission.
 * @param req  TX request (see ipl_tx_request_t)
 * @return IPL_OK on success, or error code
 */
int ipl_send(const ipl_tx_request_t *req);

/**
 * @brief Authorize sending the pre-built control PDU (ACK or BACK).
 *
 *        By default, the stack does NOT auto-send ACK/BACK on receipt of
 *        a PDU that triggers one (AR=1 → ACK; AR=0 + MD=1 + AE bearer →
 *        BACK). Instead, the RX callback delivers the PDU with
 *        pdu->rx_handle set (opaque). The upper layer inspects the PDU
 *        and, if it wants to respond, calls this function with the handle.
 *        If it does not call this function, the control PDU is silently
 *        suppressed (peer will retransmit on timeout for ACK; for BACK,
 *        bearer selection stays on AE).
 *
 *        The op (ACK vs BACK) is inferred internally from the received
 *        PDU's flags (AR / MD) — upper layer does not need to specify.
 *
 * @param handle  rx_handle from the received PDU (pdu->rx_handle).
 *                Must be non-NULL (check before calling).
  * @param bpref   Responder bearer preference.
 *                - For BACK: IPL_BPREF_PERIPHERAL / CENTRAL / ANY /
 *                  CONTINUE_AE. This value is written into the BACK PDU
 *                  AND participates in AE→L2CAP role negotiation (spec
 *                  Table 3.9) together with the originator's BPREF from
 *                  the received Data PDU. The result drives
 *                  ipl_l2cap_connect (FFN as Central) or
 *                  ipl_l2cap_advertise (FFN as Peripheral).
 *                - For ACK: ignored (ACK always uses CONTINUE_AE and
 *                  never triggers a bearer transition).
 * @return IPL_OK on success,
 *         IPL_ERR_INVAL if handle NULL,
 *         IPL_ERR_STATE if ctx is not pending (already cleaned),
 *         IPL_ERR_NOMEM if TX ctx allocation fails.
 */
int ipl_ctrl_cfm(void *handle, ipl_bpref_t bpref);

/* ======================================================================== *
 *  Bearer Control
 * ======================================================================== */

/**
 * @brief Start the IP Link network (advertising + scanning) for a specific NID
 * @param nid  Network identifier to start
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if network context not found
 */
int ipl_start_network(uint16_t nid);

/**
 * @brief Stop the IP Link network for a specific NID
 * @param nid  Network identifier to stop
 * @return IPL_OK on success, IPL_ERR_NOT_FOUND if network context not found
 */
int ipl_stop_network(uint16_t nid);

/**
 * @brief Start connecting to a specific peer via L2CAP
 * @param nid              Network identifier
 * @param peer_short_addr  Peer's short address
 * @return IPL_OK on success
 */
int ipl_connect_peer(uint16_t nid, uint16_t peer_short_addr);

/* ======================================================================== *
 *  Utility
 * ======================================================================== */

/**
 * @brief Print the current state of all modules (debug)
 */
void ipl_dump_state(void);

/**
 * @brief Called when a PDU is received via AE bearer
 *        (Invoked by the HAL layer)
 * @param data     PDU data
 * @param len      PDU length
 * @param rssi     Received signal strength
 */
void ipl_ae_on_data_received(const uint8_t *data, uint16_t len, int8_t rssi);

/**
 * @brief Request the IP Link stack to initiate L2CAP CoC connection.
 *
 * Called by the app layer after a BLE connection has been established and
 * reported via ipl_notify_connection_status() (so the slot is in LE_CONNECTED
 * state). The IP Link stack internally drives the L2CAP CoC connection
 * (bt_l2cap_le_coc_connect); the app layer does NOT need to handle L2CAP
 * setup itself.
 *
 * @param ble_conn_handle  BLE connection handle from the BLE stack
 * @param peer_addr        Peer BLE device address (6 bytes)
 * @param short_addr       Peer IP-Link short address (0 if unknown)
 * @param nid              Peer IP-Link network identifier (0 if unknown)
 * @return IPL_OK if L2CAP CoC request accepted (async). On async success,
 *         the stack emits IPL_EVT_CONN_ESTABLISHED via ipl_post_l2cap_connected().
 *         Returns error if no matching slot in LE_CONNECTED or CONNECTING
 *         state, or if bt_l2cap_le_coc_connect failed synchronously.
 *
 * @note Slot matching priority:
 *         1) If short_addr != 0 and nid != 0: match by (nid, short_addr).
 *            Preferred because the BLE controller may report an RPA instead
 *            of the real bdaddr; the IP-Link identity is stable.
 *         2) Otherwise: match by bdaddr (peer_addr).
 *
 * @note This function is REPEATABLE. The app layer may call it multiple times
 *       for retry: if L2CAP CoC setup fails (sync error from this function,
 *       or async failure reported later), the slot stays in CONNECTING state
 *       and a subsequent ipl_request_l2cap_connect() will trigger another
 *       bt_l2cap_le_coc_connect attempt. To give up and release the slot,
 *       call ipl_notify_connection_status() with status != IPL_OK.
 */
int ipl_request_l2cap_connect(uint16_t ble_conn_handle,
                              const uint8_t peer_addr[6],
                              uint16_t short_addr, uint16_t nid);

/**
 * @brief Notify the IP Link stack of the BLE connection status.
 *
 * Called by the app layer to report the result of a BLE connection attempt
 * (either outgoing via the ipl_hal_ble_connect_fn_t callback, or incoming
 * from a peer). This is a two-step handshake: on success the slot moves to
 * LE_CONNECTED, after which the app layer calls ipl_request_l2cap_connect()
 * to drive L2CAP setup.
 *
 * On success (status == IPL_OK):
 *   - If a slot exists in BLE_CONNECTING state matching by (nid, short_addr)
 *     or bdaddr (outgoing flow initiated by ipl_l2cap_connect), transition
 *     it to LE_CONNECTED and store ble_conn_handle.
 *   - If no matching BLE_CONNECTING slot (incoming BLE connection from peer),
 *     allocate an empty slot, fill info, and set state to LE_CONNECTED.
 *   - Idempotent: if a matching slot is already past BLE_CONNECTING (in
 *     LE_CONNECTED / CONNECTING / CONNECTED), just update conn_handle.
 *
 * On failure (status != IPL_OK):
 *   - Match ANY active slot for this peer (BLE_CONNECTING, LE_CONNECTED,
 *     CONNECTING, CONNECTED, or DISCONNECTING) and release it. This covers
 *     all BLE-loss scenarios: BLE connect attempt failed, BLE dropped
 *     before L2CAP was initiated, BLE dropped during L2CAP setup, BLE
 *     dropped after L2CAP was established. If no slot matches, log a
 *     warning and return (nothing to clean up).
 *
 * @param ble_conn_handle  BLE connection handle (0 if failed)
 * @param peer_addr        Peer BLE device address (6 bytes)
 * @param short_addr       Peer IP-Link short address (0 if unknown)
 * @param nid              Peer IP-Link network identifier (0 if unknown)
 * @param status           IPL_OK for success, error code for failure
 */
void ipl_notify_connection_status(uint16_t ble_conn_handle,
                                  const uint8_t peer_addr[6],
                                  uint16_t short_addr, uint16_t nid,
                                  int status);

/**
 * @brief Debug helper: run spec-compliant k2 with P = 0x00 (1 byte,
 *        user-specified salt material) and print each step's
 *        intermediate AES-CMAC result via IPL_LOG_INFO.
 *
 *        Step 1: T  = AES-CMAC(SALT, N)                  (SALT precomputed)
 *        Step 2: T1 = AES-CMAC(T,  P || 0x01)
 *        Step 3: T2 = AES-CMAC(T,  T1 || P || 0x02)      -> encryption_key
 *        Step 4: T3 = AES-CMAC(T,  T2 || P || 0x03)      -> privacy_key
 *        Final:  k2 = (T1 || T2 || T3) mod 2^256 = T2 || T3 (32 bytes)
 *
 *        Note: P here is the k2 input parameter, NOT the "ipl2" string.
 *        "ipl2" is the s1 input used to derive the (precomputed) SALT
 *        constant - it is no longer passed at runtime.
 *
 *        Use this to verify k2 against the spec test vectors. The K2
 *        context is stored in a static variable inside the function, so
 *        the caller does not need to manage its lifetime. The completion
 *        callback is internal (no upper-layer callback needed).
 *
 * @param root_key  16-byte RootKey (N) to derive from
 * @return IPL_OK if started, negative on error
 */
int ipl_k2_debug_verify(const uint8_t root_key[16]);

/**
 * @brief Debug helper: derive AddressKey + short/long/broadcast ARKs
 *        from a RootKey and NID, printing each step's 16-byte output
 *        via IPL_LOG_INFO so it can be diffed against spec vectors.
 *
 *        Step 0: 15-iteration AddressKey = AES-CMAC^15(RootKey, 0x02||0x00||NID||0x00)
 *        Step 1: ShortARK     = AES-CMAC(AddressKey, 0x00 || NID || short_addr)
 *        Step 2: LongARK      = AES-CMAC(AddressKey, 0x01 || NID || long_addr)
 *        Step 3: BroadcastARK = AES-CMAC(AddressKey, 0x00 || NID || 0xFFFF)
 *
 *        Uses internal static contexts (no caller-managed lifetime).
 *
 * @param root_key    16-byte RootKey. The function copies this into internal
 *                    static storage before starting the async chain, so the
 *                    caller's buffer may be stack-allocated / short-lived.
 * @param nid         Network Identifier used in derivation
 * @param short_addr  Short address for ShortARK
 * @param long_addr   Long address for LongARK
 * @return IPL_OK if started, negative on error
 */
int ipl_ark_debug_verify(const uint8_t root_key[16], uint16_t nid,
                         uint16_t short_addr, uint64_t long_addr);

#ifdef __cplusplus
}
#endif

#endif /* IPL_API_H */
