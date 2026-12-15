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

#include "oppo_le_adapter.h"
#include "nvrecord_ble.h"

#define BONDED_WITH_LEA_SWITCH 8

bool oppo_adapt_nv_record_get_lea_switch_state(uint8_t *pBdAddr, uint8_t *switch_state)
{
    NV_RECORD_PAIRED_BLE_DEV_INFO_T *find_ptr = nv_record_blerec_get_ptr();

    if ((!find_ptr) || (0 == find_ptr->saved_list_num))
    {
        TRACE(0, "%s find data failed, ptr:%p", __func__, find_ptr);
        return false;
    }

    for (uint8_t find_index = 0; find_index < find_ptr->saved_list_num; find_index++)
    {
        if (!memcmp(find_ptr->ble_nv[find_index].pairingInfo.peer_addr.addr, pBdAddr, BLE_ADDR_SIZE))
        {
            *switch_state = get_bit(find_ptr->ble_nv[find_index].pairingInfo.bond_info_bf, BONDED_WITH_LEA_SWITCH);
            TRACE(0, "%s READ PEER DEVICE LEA SWITCH :%x", __func__, *switch_state);
            return true;
        }
    }

    return false;
}

bool oppo_adapt_nv_record_set_lea_switch_state(uint8_t *pBdAddr, uint8_t switch_state)
{
    NV_RECORD_PAIRED_BLE_DEV_INFO_T *find_ptr = nv_record_blerec_get_ptr();

    if ((NULL == find_ptr) || (0 == find_ptr->saved_list_num))
    {
        TRACE(0, "%s find data failed, ptr:%p", __func__, find_ptr);
        return false;
    }

    for (uint8_t find_index = 0; find_index < find_ptr->saved_list_num; find_index++)
    {
        if (!memcmp(find_ptr->ble_nv[find_index].pairingInfo.peer_addr.addr, pBdAddr, BLE_ADDR_SIZE))
        {
            uint32_t lock = nv_record_pre_write_operation();
            if (switch_state)
            {
                set_bit(find_ptr->ble_nv[find_index].pairingInfo.bond_info_bf, BONDED_WITH_LEA_SWITCH);
            }
            else
            {
                clr_bit(find_ptr->ble_nv[find_index].pairingInfo.bond_info_bf, BONDED_WITH_LEA_SWITCH);
            }
            nv_record_post_write_operation(lock);
            nv_record_update_runtime_userdata();
            TRACE(0, "%s WRITE PEER DEVICE LEA SWITCH :%x", __func__, switch_state);
            return true;
        }
    }
    return false;
}
