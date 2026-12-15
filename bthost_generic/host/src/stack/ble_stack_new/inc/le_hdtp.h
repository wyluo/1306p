/***************************************************************************
 *
 * Copyright 2015-2026 BES.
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
#ifndef __LE_HDTP_H__
#define __LE_HDTP_H__

#include "bt_stack_status.h"

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * @brief Read remote HDTPlus feature
 *
 * @param[in] connhdl        Connection handle of an ACL
 *
 * @return  BT_STS_SUCCESS on success, otherwise an error code.
 */
bt_status_t le_hdtp_read_remote_feature(uint16_t connhdl);

/**
 * @brief Send the HDTplus PHY configuration to the controller
 *
 * @param[in] conhdl         Connection handle of an ACL or CIS.
 * @param[in] br_c2p         Max block repetitions Central->Peripheral.
 * @param[in] br_p2c         Max block repetitions Peripheral->Central.
 * @param[in] bw4m_rates_c2p 4Mbps contiguous rates bitmap Central->Peripheral.
 * @param[in] bw4m_rates_p2c 4Mbps contiguous rates bitmap Peripheral->Central.
 *
 * @return BT_STS_SUCCESS on success, otherwise an error code.
 */
bt_status_t le_hdtp_exp_bw_request(uint16_t connhdl, uint8_t br_c2p, uint8_t br_p2c,
                                   uint16_t bw4m_rates_c2p, uint16_t bw4m_rates_p2c);

/**
 * @brief Test all formats on specifed cis handle.
 *
 * @param[in] start True to start, false to stop.
 * @param[in] cis_handle The CIS handle.
 * @param[in] interval The test proc interval.
 *
 * @return BT_STS_SUCCESS on success, otherwise an error code.
 */
bt_status_t le_hdtp_test_all_fmt(bool start, uint16_t cis_handle, uint16_t interval);

#if defined(__cplusplus)
}
#endif

#endif /* __LE_HDTP_H__ */
