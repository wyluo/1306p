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

#ifndef IPL_PDU_H
#define IPL_PDU_H

#include "ipl_types.h"
#include "ipl_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== *
 *  PDU Field Sizes (bytes)
 * ======================================================================== */

#define IPL_FCTL_BYTES      2
#define IPL_NID_BYTES       2
#define IPL_KEYID8_BYTES    1
#define IPL_FID_BYTES       1
#define IPL_SEQ_BYTES       4
#define IPL_SHORT_ADDR_BYTES 2
#define IPL_LONG_ADDR_BYTES 8
#define IPL_MIC_BYTES       8

/* ======================================================================== *
 *  Wire format (spec Table 3.1, privacy-enabled layout)
 *
 *    +------+------+----------+---------+---------+-----+
 *    | FCTL | NID  | [KEYID8] | ObfData | EncData | MIC |
 *    +------+------+----------+---------+---------+-----+
 *
 *  Where:
 *    ObfData = AES-CTR(PrivacyKey, PrivacySeed, [FID]||SEQ||SRC)
 *              - len = (AR||OP==ACK ? 1 : 0) + 4 + (SAZ ? 8 : 2)  (6..13 B)
 *              - [FID] is present iff FCTL.AR=1 or OP=ACK
 *              - SEQ is 4-byte big-endian
 *              - SRC is 2-byte (SAZ=0) or 8-byte (SAZ=1) big-endian
 *    EncData = AES-CCM(EncryptionKey, nonce, m = DST || IPLinkPayload,
 *                       aad = FCTL || NID || [KEYID8])
 *              - len = (DAZ ? 8 : 2) + payload_len
 *    MIC     = 8-byte CCM authentication tag
 *
 *  Note: FID is part of the obfuscated private header; it is NOT in the
 *        cleartext AAD (AAD covers only FCTL || NID || [KEYID8]).
 * ======================================================================== */

/* ======================================================================== *
 *  FCTL Encoding/Decoding
 * ======================================================================== */

/**
 * @brief Pack FCTL fields into a 16-bit big-endian value (per spec Table 3.2)
 * Bit layout:
 *   Bit  15-14 | VER (2)
 *   Bit  13-11 | OP  (3)
 *   Bit  10    | AR  (1)
 *   Bit  9     | MD  (1)
 *   Bit  8     | KIP (1)
 *   Bit  7     | SAZ (1)
 *   Bit  6     | DAZ (1)
 *   Bit  5-4   | BPREF (2)
 *   Bit  3-0   | RFU (4)
 */
uint16_t ipl_fctl_pack(const ipl_fctl_t *fctl);

/**
 * @brief Unpack a 16-bit big-endian value into FCTL fields
 * @param value Raw 16-bit big-endian value from PDU
 * @param fctl  Output FCTL structure
 */
void ipl_fctl_unpack(uint16_t value, ipl_fctl_t *fctl);

/* ======================================================================== *
 *  ObfData / EncData length helpers
 * ======================================================================== */

/**
 * @brief Calculate the ObfData field length for a given FCTL configuration.
 *        ObfData = [FID] || SEQ(4) || SRC(2/8)
 * @param ar    ACK Requested (or OP=ACK)
 * @param saz   Source Address Size (0=16bit, 1=64bit)
 * @param is_ack  OP=ACK
 * @return ObfData length in bytes (6..13)
 */
uint8_t ipl_pdu_obf_data_len(bool ar, bool saz, bool is_ack);

/**
 * @brief Calculate the EncData field length for a given configuration.
 *        EncData = DST(2/8) || payload
 * @param daz         Destination Address Size (0=16bit, 1=64bit)
 * @param payload_len IPLinkPayload length in bytes
 * @return EncData length in bytes
 */
uint16_t ipl_pdu_enc_data_len(bool daz, uint16_t payload_len);

/**
 * @brief Calculate the encoded PDU header size (FCTL+NID+[KEYID8]+ObfData)
 *        for a given PDU. Does NOT include EncData or MIC.
 * @param pdu     PDU structure (only fctl is used)
 * @return Header size in bytes
 */
uint16_t ipl_pdu_header_size(const ipl_pdu_t *pdu);

/**
 * @brief Get the maximum payload size for a given address configuration
 * @param saz  Source address size indicator (0=16bit, 1=64bit)
 * @param daz  Destination address size indicator
 * @param kip  Key Identifier Present flag
 * @param ar   ACK Requested flag (controls FID presence in ObfData)
 * @return Maximum payload size in bytes
 */
uint16_t ipl_pdu_max_payload(uint8_t saz, uint8_t daz, bool kip, bool ar);

/* ======================================================================== *
 *  PDU Encode/Decode (privacy-enabled wire format)
 * ======================================================================== */

/**
 * @brief Encode an IP Link PDU into the wire-format byte buffer.
 *        Layout: FCTL(2) || NID(2) || [KEYID8](0/1)
 *                || ObfData(obf_len) || EncData(enc_len) || MIC(8)
 *
 *  The caller must have already produced:
 *    - @obf_data : obfuscated [FID]||SEQ||SRC (from ipl_privacy_ctr_async)
 *    - @enc_data : AES-CCM ciphertext of (DST || IPLinkPayload)
 *    - pdu->mic  : CCM MIC tag
 *
 *  Only the FCTL/NID/KEYID8 fields of @pdu are read; src/dst/payload are
 *  already encoded into @obf_data and @enc_data by the caller.
 *
 * @param pdu      PDU structure (FCTL/NID/[KEYID8]/MIC used)
 * @param obf_data ObfData bytes (length = ipl_pdu_obf_data_len(...))
 * @param obf_len  Length of @obf_data
 * @param enc_data EncData bytes (CCM ciphertext of DST || payload)
 * @param enc_len  Length of @enc_data
 * @param buf      Output buffer
 * @param buf_len  Input: capacity of @buf in bytes;
 *                 Output: total encoded length on success
 * @return IPL_OK on success,
 *         IPL_ERR_INVAL on bad args / oversize enc_len / total > IPL_MAX_PDU,
 *         IPL_ERR_NOMEM if @buf capacity is too small
 */
int ipl_pdu_encode(const ipl_pdu_t *pdu,
                   const uint8_t *obf_data, uint8_t obf_len,
                   const uint8_t *enc_data, uint16_t enc_len,
                   uint8_t *buf, uint16_t *buf_len);

/**
 * @brief Decode a wire-format byte buffer into header fields plus
 *        ObfData and EncData slices (ciphertext form). The caller must
 *        deobfuscate ObfData and decrypt EncData afterwards.
 *
 *        PDU fields populated: fctl, nid, keyid8 (if KIP), mic.
 *        Output buffers (caller-allocated):
 *          @obf_data : copy of the wire ObfData bytes (obfuscated)
 *          @obf_len  : length of ObfData
 *          @enc_data : copy of the wire EncData bytes (ciphertext)
 *          @enc_len  : length of EncData
 *        src/dst/payload/seq/fid in @pdu are NOT populated here; they are
 *        filled in by the caller after privacy deobfuscation and CCM
 *        decryption.
 *
 * @param buf      Input wire-format buffer
 * @param len      Input buffer length
 * @param pdu      Output PDU (FCTL/NID/[KEYID8]/MIC only)
 * @param obf_data Output buffer for obfuscated ObfData (>= IPL_PRIVACY_MAX_OBF_LEN)
 * @param obf_len  Output: ObfData length
 * @param enc_data Output buffer for ciphertext EncData
 * @param enc_cap  Input: capacity of @enc_data in bytes
 * @param enc_len  Output: EncData length
 * @return IPL_OK on success,
 *         IPL_ERR_INVAL on bad args / oversize enc_len / malformed PDU,
 *         IPL_ERR_NOMEM if @enc_data capacity is too small
 */
int ipl_pdu_decode(const uint8_t *buf, uint16_t len, ipl_pdu_t *pdu,
                   uint8_t *obf_data, uint8_t *obf_len,
                   uint8_t *enc_data, uint16_t enc_cap, uint16_t *enc_len);

/**
 * @brief Parse the deobfuscated ObfData bytes into PDU fields.
 *        ObfData layout: [FID](0/1) || SEQ(4) || SRC(2/8)
 * @param pdu       PDU whose FCTL is already decoded (drives [FID]/SRC size)
 * @param obf_data  Deobfuscated ObfData bytes (already decrypted)
 * @param obf_len   Length of @obf_data
 * @return IPL_OK on success, negative on error
 */
int ipl_pdu_parse_obf(ipl_pdu_t *pdu,
                      const uint8_t *obf_data, uint8_t obf_len);

/**
 * @brief Parse the decrypted EncData bytes into DST and payload.
 *        EncData layout: DST(2/8) || IPLinkPayload
 * @param pdu       PDU whose FCTL is already decoded (drives DST size)
 * @param enc_data  Decrypted EncData bytes
 * @param enc_len   Length of @enc_data
 * @return IPL_OK on success, negative on error
 */
int ipl_pdu_parse_enc(ipl_pdu_t *pdu,
                      const uint8_t *enc_data, uint16_t enc_len);

/* ======================================================================== *
 *  PDU Validation
 * ======================================================================== */

/**
 * @brief Validate the decoded PDU for protocol correctness
 * @param pdu  PDU to validate
 * @return IPL_OK if valid, negative error code if invalid
 */
int ipl_pdu_validate(const ipl_pdu_t *pdu);

/**
 * @brief Check if the PDU is a valid ACK PDU (OP=0b001)
 */
bool ipl_pdu_is_ack(const ipl_pdu_t *pdu);

/**
 * @brief Check if the PDU is a valid BACK PDU (OP=0b010)
 */
bool ipl_pdu_is_back(const ipl_pdu_t *pdu);

#ifdef __cplusplus
}
#endif

#endif /* IPL_PDU_H */
