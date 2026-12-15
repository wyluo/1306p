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
#ifndef __BT_DEVICE_INFO_H__
#define __BT_DEVICE_INFO_H__

#include "stdint.h"
#include "bt_common_addr.h"

#define BT_SEC_KEY_SIZE 16
#define BT_COD_SIZE 3
#define BT_SHORT_NAME_MAX_LEN 32   /*include '\0'*/

typedef struct
{
    bt_bdaddr_t bdAddr;
    bool trusted;
    bool for_bt_source;
    uint8_t linkKey[BT_SEC_KEY_SIZE];
    uint8_t keyType;
    uint8_t pinLen;
    uint8_t cod[BT_COD_SIZE];
    char remote_dev_name[BT_SHORT_NAME_MAX_LEN];
} __attribute__((packed)) btif_device_record_t;

typedef struct
{
    uint16_t spec_id;
    uint16_t vend_id;
    uint16_t prod_id;
    uint16_t prod_ver;
    uint8_t  prim_rec;
    uint16_t vend_id_source;
} __attribute__((packed)) dip_pnp_info_t;

typedef struct btdevice_volume
{
    uint8_t a2dp_vol;
    uint8_t hfp_vol;
} __attribute__((packed)) btdevice_volume;

typedef struct btdevice_profile
{
    bool hfp_act;
    uint8_t a2dp_abs_vol;
    bool a2dp_act;
    uint8_t a2dp_codectype;
} __attribute__((packed)) btdevice_profile;

typedef struct
{
    btif_device_record_t record;
    btdevice_volume device_vol;
    btdevice_profile device_plf;
    dip_pnp_info_t pnp_info;
} __attribute__((packed)) nvrec_btdevicerecord;

#endif /* __BT_DEVICE_INFO_H__ */
