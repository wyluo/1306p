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
#ifdef CUSTOMER_ADAPTER_HM_SUPPORT

#include "bes_hm_lib_adapter.h"

#include "bes_hm_adapt_logger.h"
#include "bes_hm_adapt_utils.h"
#include "bes_hm_adapt_if.h"

#include "bta_ble_api.h"

#include "app_bis_selfscan.h"

#include "string.h"

#define HM_LOG_LEVEL HM_LOG_LEVEL_DEBUG
#define HM_LOG_TAG "HM_BC"

#define CODEC_ID_LENGTH     (5)
#define CODEC_FORMAT_mSBC   (0x05)
#define CODEC_FORMAT_LC3    (0x06)

#define BC_AD_SRVC_DATA     (0x16)
#define BC_UUID_BAA_SRVC    (0x1851) // Basic Audio Announcement Service

#define BC_ADAPT_MIN(a, b)  ((a) < (b) ? (a) : (b))


#define CODEC_SPEC_CONFIG_TYPE_SAMPLE_FREQUENCY             (0x01)
#define CODEC_SPEC_CONFIG_TYPE_FRAME_DURATION               (0x02)
#define CODEC_SPEC_CONFIG_TYPE_AUDIO_CHANNEL_ALLOCATION     (0x03)
#define CODEC_SPEC_CONFIG_TYPE_OCTETS_PER_CODEC_FRAME       (0x04)
#define CODEC_SPEC_CONFIG_TYPE_CODEC_FRAME_BLOCKS_PER_SDU   (0x05)

#define METADATA_TYPE_PROGRAM_INFO                          (0x03)
#define METADATA_TYPE_STREAM_LANGUAGE                       (0x04)

typedef struct {
    union {
        uint8_t mask;
        struct {
            uint8_t sample_frequency : 1;
            uint8_t frame_duration : 1;
            uint8_t audio_channel_allocation : 1;
            uint8_t octets_per_codec_frame : 1;
            uint8_t codec_frame_blocks_per_sdu : 1;
        };
    } types;
    uint8_t sample_frequency;
    uint8_t frame_duration;
    uint32_t audio_channel_allocation;
    uint16_t octets_per_codec_frame;
    uint8_t codec_frame_blocks_per_sdu;
} hm_adapt_codec_spec_cfgs_t;

typedef struct {
    uint8_t program_info[32];
    uint8_t stream_language[32];
} hm_adapt_metadata_info_t;

static struct
{
    uint8_t deleg_add_src_lid;
    bool pa_sync_req;
} hm_bc_adpt_env = {0xFF, false};

static bool hm_adapt_bc_get_ad_ltv(const uint8_t *p_data_ltv, uint8_t total_len, uint8_t ad_type, const uint8_t **pp_ltv_get)
{
    const uint8_t *p_end = p_data_ltv + total_len;

    while (p_end > p_data_ltv)
    {
        if (p_data_ltv[1] == ad_type && p_data_ltv[0] >= 1 && p_data_ltv + p_data_ltv[0] + 1 <= p_end)
        {
            if (pp_ltv_get != NULL)
            {
                *pp_ltv_get = p_data_ltv;
                return true;
            }
        }

        p_data_ltv += p_data_ltv[0] + 1;
    }

    return false;
}

static hm_adapt_codec_spec_cfgs_t parse_codec_spec_cfgs(uint8_t *p_data, uint16_t data_len)
{
    hm_adapt_codec_spec_cfgs_t result = { 0 };
    uint8_t type = 0;

    BUF_INIT(p_data);

    while (BUF_GET_OFFSET() < data_len) {
        BUF_ADD_OFFSET(1); // * skip length field
        BUF_LDR_VAL8(type);
        switch (type) {
        case CODEC_SPEC_CONFIG_TYPE_SAMPLE_FREQUENCY:
        {
            result.types.sample_frequency = true;
            BUF_LDR_VAL8(result.sample_frequency);
        }   break;
        case CODEC_SPEC_CONFIG_TYPE_FRAME_DURATION:
        {
            result.types.frame_duration = true;
            BUF_LDR_VAL8(result.frame_duration);
        }   break;
        case CODEC_SPEC_CONFIG_TYPE_AUDIO_CHANNEL_ALLOCATION:
        {
            result.types.audio_channel_allocation = true;
            BUF_LDR_VAL32(result.audio_channel_allocation);
        }   break;
        case CODEC_SPEC_CONFIG_TYPE_OCTETS_PER_CODEC_FRAME:
        {
            result.types.octets_per_codec_frame = true;
            BUF_LDR_VAL16(result.octets_per_codec_frame);
        }   break;
        case CODEC_SPEC_CONFIG_TYPE_CODEC_FRAME_BLOCKS_PER_SDU:
        {
            result.types.codec_frame_blocks_per_sdu = true;
            BUF_LDR_VAL8(result.codec_frame_blocks_per_sdu);
        }   break;
        default:
        {
            HM_LOG_E("%s invalid type %d", __func__, type);
        }   break;
        }
    }

    HM_LOG_I(
        "%s {types:0x%02x,sample_freq:%d,frame_duration:%d,audio_chan_alloc:%d,octets_per_frame:%d,blocks_per_sdu:%d}", __func__,
        result.types.mask, result.sample_frequency, result.frame_duration, result.audio_channel_allocation,
        result.octets_per_codec_frame, result.codec_frame_blocks_per_sdu
    );

    return result;
}

static void parse_metadata_info(uint8_t *p_data, uint16_t data_len, hm_adapt_metadata_info_t *p_result)
{
    uint8_t type = 0;
    uint8_t length = 0;

    BUF_INIT(p_data);

    memset(p_result, 0, sizeof(hm_adapt_metadata_info_t));

    while (BUF_GET_OFFSET() < data_len) {
        BUF_LDR_VAL8(length);
        length -= 1;
        BUF_LDR_VAL8(type);
        switch (type) {
        case METADATA_TYPE_PROGRAM_INFO:
        {
            BUF_LDR_VAR(p_result->program_info, BC_ADAPT_MIN(length, sizeof(p_result->program_info)));
            BUF_ADD_OFFSET(length - BC_ADAPT_MIN(length, sizeof(p_result->program_info)));
        }   break;
        case METADATA_TYPE_STREAM_LANGUAGE:
        {
            BUF_LDR_VAR(p_result->stream_language, BC_ADAPT_MIN(length, sizeof(p_result->stream_language)));
            BUF_ADD_OFFSET(length - BC_ADAPT_MIN(length, sizeof(p_result->stream_language)));
        }   break;
        default:
        {
            HM_LOG_D("%s skip type %d, len %d", __func__, type, length);
            BUF_ADD_OFFSET(length);
        }   break;
        }
    }

    HM_LOG_I(
        "%s {program_info %s, stream_language %s}", __func__,
        (char *)p_result->program_info, (char *)p_result->stream_language
    );
}

static uint8_t convert_selfscan_codec_to_lib_codec(uint8_t codec[5]) {
    switch (codec[0]) {
        case CODEC_FORMAT_mSBC: return HM_CODEC_TYPE_mSBC;
        case CODEC_FORMAT_LC3:  return HM_CODEC_TYPE_LC3;
        default:                return HM_CODEC_TYPE_UNKNOWN;
    }
}

static uint8_t p_base_org[500] = {0};
static uint16_t org_base_len = 0;
static void hm_adapt_bc_base_info_cb(const ble_bdaddr_t *p_src_addr, uint8_t adv_sid, uint16_t sync_hdl, const uint8_t *p_base_data, uint16_t data_len)
{
    hm_auracast_pa_base_update_t *p_pa_base = NULL;

    uint8_t num_bis = 0;
    uint8_t codec_id[CODEC_ID_LENGTH] = { 0 };
    uint8_t subgrp_codec_spec_cfg_len = 0;
    uint8_t *p_subgrp_codec_spec_cfg = NULL;
    uint8_t metadata_len = 0;
    uint8_t *p_subgrp_metadata_info = NULL;
    uint8_t bis_codec_spec_cfg_len = 0;
    if(data_len > sizeof(p_base_org)) {
        HM_LOG_E("base info too long {sync_hdl:%d,len:%d}", sync_hdl, data_len);
        return;
    }
    if (org_base_len == data_len && !memcmp(p_base_org, p_base_data, data_len)) {
        return;
    }

    HM_LOG_I("%s {sync_hdl:%d,len:%d}", __func__, sync_hdl, data_len);
    memset(p_base_org, 0, sizeof(p_base_org));
    memcpy(p_base_org, p_base_data, data_len);
    org_base_len = data_len;

    p_pa_base = (hm_auracast_pa_base_update_t *)hm_adapt_zalloc(sizeof(hm_auracast_pa_base_update_t));
    if (p_pa_base == NULL) {
        HM_LOG_E("malloc set pa base info malloc fail {sync_hdl:%d}", sync_hdl);
        return;
    }

    memcpy(p_pa_base->address, p_src_addr->addr, sizeof(p_src_addr->addr));
    p_pa_base->address_type = p_src_addr->addr_type;

    DUMP8("%02x ", p_base_org, data_len);

    BUF_INIT(p_base_org);

    BUF_ADD_OFFSET(1); // * skip length field
    BUF_ADD_OFFSET(1); // * skip type field
    BUF_ADD_OFFSET(2); // * skip UUID
    BUF_ADD_OFFSET(3); // * skip Presentation_Delay

    BUF_LDR_VAL8(p_pa_base->subgroup_count);
    if(p_pa_base->subgroup_count > HM_AURACAST_PA_SUBGROUP_MAX) {
        p_pa_base->subgroup_count = HM_AURACAST_PA_SUBGROUP_MAX;
    }

    for (int i = 0; i < p_pa_base->subgroup_count; i++) {
        p_pa_base->subgroups[i].subgroup_idx = i;
        BUF_LDR_VAL8(num_bis);
        BUF_LDR_VAR(codec_id, CODEC_ID_LENGTH);
        p_pa_base->subgroups[i].codec = convert_selfscan_codec_to_lib_codec(codec_id);
        BUF_LDR_VAL8(subgrp_codec_spec_cfg_len);
        if (subgrp_codec_spec_cfg_len) {
            p_subgrp_codec_spec_cfg = BUF_GET_CURR();
            hm_adapt_codec_spec_cfgs_t parsed = parse_codec_spec_cfgs(p_subgrp_codec_spec_cfg, subgrp_codec_spec_cfg_len);
            p_pa_base->subgroups[i].sample_rate = (hm_sample_frequency_type_t)parsed.sample_frequency;
            BUF_ADD_OFFSET(subgrp_codec_spec_cfg_len); // * skip codec_spec_cfg
        }
        BUF_LDR_VAL8(metadata_len);
        if (metadata_len) {
            p_subgrp_metadata_info = BUF_GET_CURR();
            hm_adapt_metadata_info_t parsed;
            parse_metadata_info(p_subgrp_metadata_info, metadata_len, &parsed);
            memcpy(p_pa_base->subgroups[i].pro_info, parsed.program_info,
                   BC_ADAPT_MIN(sizeof(parsed.program_info), sizeof(p_pa_base->subgroups[i].pro_info)));
            memcpy(p_pa_base->subgroups[i].language, parsed.stream_language,
                   BC_ADAPT_MIN(sizeof(parsed.stream_language), sizeof(p_pa_base->subgroups[i].language)));
            BUF_ADD_OFFSET(metadata_len); // * skip metadata_info
        }
        for (int k = 0; k < num_bis; k++) {
            BUF_ADD_OFFSET(1); // * skip bis_index
            BUF_LDR_VAL8(bis_codec_spec_cfg_len);
            if (bis_codec_spec_cfg_len) {
                BUF_ADD_OFFSET(bis_codec_spec_cfg_len);
            }
        }
    }

    int32_t ret = HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_PA_BASE_UPDATE, (uint32_t)p_pa_base);
    if (ret != 0)
    {
        HM_LOG_E("malloc set send message failed, ret=%d", ret);
        hm_adapt_free(p_pa_base);
    }
}

#ifdef BIS_SELFSCAN_ENABLED

static bool convert_selfscan_result_to_group_info(const struct app_bis_src_scan_result *p_result, hm_auracast_group_info_t *p_group_info)
{
    if (p_result == NULL || p_group_info == NULL) return false;

    memcpy(p_group_info->address, p_result->src_addr.addr, sizeof(p_result->src_addr.addr));
    p_group_info->address_type = p_result->src_addr.addr_type;
    p_group_info->encrypted = p_result->encrypted;
    p_group_info->standard_quality = p_result->pba_feature & HM_BIT_MASK(1);
    p_group_info->high_quality = p_result->pba_feature & HM_BIT_MASK(2);

    uint8_t len = p_result->broadcast_name_len;
    if(len > HM_AURACAST_BCAST_NAME_MAX) {
        len = HM_AURACAST_BCAST_NAME_MAX;
    }
    p_group_info->name_len = len;
    memcpy(p_group_info->name, p_result->broadcast_name, len);

    return true;
}

static void hm_adapt_bc_scan_state_cb(bool started)
{
    if (started)
    {
        HM_ADAPT_SEND_MESSAGE_0(HM_LIB_MSG_AURACAST_ENTRY_SCAN);
    }
    else
    {
        // * no actual error code will be reported from the lower layer
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_EXIT_SCAN, 0);
    }
}

static void hm_adapt_scan_result_cb(uint8_t src_lid, const struct app_bis_src_scan_result *p_result)
{
    hm_auracast_group_info_t *p_group_info = (hm_auracast_group_info_t *)hm_adapt_malloc(sizeof(hm_auracast_group_info_t));

    if (p_group_info == NULL) {
        HM_LOG_E("malloc set group info malloc fail {src_lid:%d}", src_lid);
        return;
    }

    convert_selfscan_result_to_group_info(p_result, p_group_info);

    int32_t ret = HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_GROUP_INFO_UPDATE, (uint32_t)p_group_info);
    if (ret != 0)
    {
        HM_LOG_E("malloc set send message failed, ret=%d", ret);
        hm_adapt_free(p_group_info);
    }
}

static void hm_adapt_bc_sync_state_cb(const ble_bdaddr_t *p_src_addr, uint8_t adv_sid, uint16_t sync_hdl,
                                       enum selfscan_sync_state sync_state, uint16_t error)
{
    uint8_t src_lid = app_bis_selfscan_get_src_lid_by_addr_info(p_src_addr, adv_sid);

    if (src_lid == APP_BIS_SELFSCAN_INVALID_SRC_LID)
    {
        HM_LOG_I("%s scan result cache removed", __func__);
        return;
    }

    switch (sync_state)
    {
    case APP_BIS_SELFSCAN_SYNC_RUNNING:
    {
        hm_bc_adpt_env.deleg_add_src_lid = 0xFF;
        HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_ENTRY_SYNC, src_lid);
    }
    break;
    case APP_BIS_SELFSCAN_SYNC_SUCCESS:
    case APP_BIS_SELFSCAN_SYNC_FAILED:
    {
        hm_auracast_group_info_t *p_group_info = NULL;
        struct app_bis_src_scan_result *p_result = app_bis_selfscan_get_scan_result_by_addr_info(p_src_addr, adv_sid);
        if (p_result) {
            p_group_info = (hm_auracast_group_info_t *)hm_adapt_malloc(sizeof(hm_auracast_group_info_t));
            if (p_group_info == NULL) {
                HM_LOG_E("malloc set group info malloc fail {src_lid:%d}", src_lid);
                break;
            }
            convert_selfscan_result_to_group_info(p_result, p_group_info);
        }
        int32_t ret = HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_AURACAST_EXIT_SYNC, error, (uint32_t)p_group_info, src_lid);
        if (ret != 0)
        {
            HM_LOG_E("malloc set send message failed, ret=%d", ret);
            hm_adapt_free(p_group_info);
        }
    }
    break;
    }
}

static void hm_adapt_bc_bcast_code_req_cb(uint8_t src_lid)
{

}

static void hm_adapt_bc_stream_state_cb(const ble_bdaddr_t *p_src_addr, uint8_t adv_sid, uint16_t sync_hdl, bool started)
{
    hm_auracast_group_info_t *p_group_info = NULL;
    struct app_bis_src_scan_result *p_result = app_bis_selfscan_get_scan_result_by_addr_info(p_src_addr, adv_sid);
    if (p_result) {
        p_group_info = (hm_auracast_group_info_t *)hm_adapt_malloc(sizeof(hm_auracast_group_info_t));
        if (p_group_info == NULL) {
                HM_LOG_E("malloc set group info malloc fail");
                return;
            }
        convert_selfscan_result_to_group_info(p_result, p_group_info);
    }
    int32_t ret = HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE, (uint32_t)p_group_info, started ? HM_LIB_AURACAST_STREAM_STATE_START : HM_LIB_AURACAST_STREAM_STATE_STOP);
    if (ret != 0)
    {
        HM_LOG_E("malloc set send message failed, ret=%d", ret);
        hm_adapt_free(p_group_info);
    }
}

#endif // BIS_SELFSCAN_ENABLED

static void hm_adapt_auracast_deleg_add_src_req_cb(uint8_t src_lid, bool pa_sync_req, const ble_bdaddr_t *p_ea_addr, uint8_t ea_sid)
{
    hm_bc_adpt_env.deleg_add_src_lid = src_lid;
    hm_bc_adpt_env.pa_sync_req = pa_sync_req;
    memset(p_base_org, 0, sizeof(p_base_org));
    org_base_len = 0;
    HM_LOG_I("deleg add src %d, sync %d", src_lid, pa_sync_req);

    HM_ADAPT_SEND_MESSAGE_4(HM_LIB_MSG_AURACAST_PAST_REQUEST,
                            *((uint32_t *)&(p_ea_addr->addr[2])),
                            *((uint16_t *)&(p_ea_addr->addr[0])),
                            p_ea_addr->addr_type, ea_sid);
}

static void hm_adapt_auracast_deleg_modify_src_req_cb(uint8_t src_lid, bool pa_sync_req)
{
    HM_LOG_I("deleg modify src %d, sync %d", src_lid, pa_sync_req);

    if (pa_sync_req == hm_bc_adpt_env.pa_sync_req)
    {
        return;
    }

    hm_bc_adpt_env.pa_sync_req = pa_sync_req;

    if (pa_sync_req == false)
    {
        HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_AURACAST_EXIT_SYNC, 0x16, (uint32_t)NULL, src_lid);
    }
}

static void hm_adapt_auracast_deleg_remove_src_req_cb(uint8_t src_lid)
{
    HM_LOG_I("deleg remove src %d, sync_req %d", src_lid, hm_bc_adpt_env.pa_sync_req);

    if (hm_bc_adpt_env.pa_sync_req == true)
    {
        HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_AURACAST_EXIT_SYNC, 0x16, (uint32_t)NULL, src_lid);
    }

    hm_bc_adpt_env.pa_sync_req = false;
}

static void hm_adapt_auracast_deleg_stream_start_cb(uint8_t grp_lid)
{
    if (hm_bc_adpt_env.deleg_add_src_lid != 0xFF)
    {
        HM_LOG_I("Auracast stream started %d", grp_lid);

        HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE, 0, HM_LIB_AURACAST_STREAM_STATE_START);
    }
}

static void hm_adapt_auracast_deleg_stream_stop_cb(uint8_t grp_lid)
{
    if (hm_bc_adpt_env.deleg_add_src_lid != 0xFF)
    {
        HM_LOG_I("Auracast stream stopped %d", grp_lid);

        HM_ADAPT_SEND_MESSAGE_2(HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE, 0, HM_LIB_AURACAST_STREAM_STATE_STOP);
    }
}

static void hm_adapt_auracast_pa_info_report_cb(const ble_bdaddr_t *p_ea_addr, uint8_t ea_sid,
                                                const uint8_t *p_pa_data, uint8_t pa_data_len)
{
    if (hm_bc_adpt_env.deleg_add_src_lid == 0xFF)
    {
        return;
    }

    bool found = false;
    const uint8_t *p_baa_ltv = NULL;

    while (hm_adapt_bc_get_ad_ltv(p_pa_data, pa_data_len, BC_AD_SRVC_DATA, &p_baa_ltv))
    {
        if (BC_UUID_BAA_SRVC != *(uint16_t *)(p_baa_ltv + 2))
        {
            pa_data_len -= p_baa_ltv + p_baa_ltv[0] + 1 - p_pa_data;
            p_pa_data = p_baa_ltv + p_baa_ltv[0] + 1;
            continue;
        }

        found = true;
        break;
    }

    HM_LOG_I("Auracast PA report left len = %d, found %d", pa_data_len, found);

    if (found)
    {
        hm_adapt_bc_base_info_cb(p_ea_addr, ea_sid, 0xFE, p_baa_ltv, p_baa_ltv[0] + 1);
    }
}

static void hm_adapt_auracast_bis_sink_state_report_cb(uint8_t grp_lid, bool estb_success)
{
    if (hm_bc_adpt_env.deleg_add_src_lid == 0xFF)
    {
        return;
    }

    HM_LOG_I("Auracast BIS sink grp_lid %d lost ?= %d", grp_lid, estb_success == 0);

    if (estb_success == false)
    {
        HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_AURACAST_EXIT_SYNC, 0x16, (uint32_t)NULL, hm_bc_adpt_env.deleg_add_src_lid);
    }
    else
    {
        HM_ADAPT_SEND_MESSAGE_3(HM_LIB_MSG_AURACAST_EXIT_SYNC, 0, (uint32_t)NULL, hm_bc_adpt_env.deleg_add_src_lid);
    }
}

int hm_adapt_bc_setup(void)
{
#ifdef BIS_SELFSCAN_ENABLED
    const app_bis_selfscan_evt_cb_t bis_selfscan_callbacks = {
        .cb_scan_state = hm_adapt_bc_scan_state_cb,
        .cb_scan_result = hm_adapt_scan_result_cb,
        .cb_sync_state = hm_adapt_bc_sync_state_cb,
        .cb_base_info = hm_adapt_bc_base_info_cb,
        .cb_bcast_code_req = hm_adapt_bc_bcast_code_req_cb,
        .cb_stream_state = hm_adapt_bc_stream_state_cb,
    };
    app_bis_selfscan_register_evt_cb(&bis_selfscan_callbacks);
#endif // BIS_SELFSCAN_ENABLED
    return 0;
}

#ifdef BIS_SELFSCAN_ENABLED
extern void app_bis_selfscan_dp_rx_data_handler(const uint8_t *rx_data, uint16_t data_len);

static void hm_adapter_selfscan_handler(uint8_t *p_data, uint16_t len)
{
    app_bis_selfscan_dp_rx_data_handler(p_data, len);
}
#endif

uint8_t hm_adapt_auracast_start_scan(uint8_t scan_window)
{
#ifdef BIS_SELFSCAN_ENABLED
    uint8_t start_scan [ ] = { APP_BIS_SELFSCAN_OP_SCAN_COMMAND, APP_BIS_SELFSCAN_SCAN_START, scan_window };
    hm_adapter_selfscan_handler(start_scan, sizeof(start_scan));
#endif
    return 0;
}

uint8_t hm_adapt_auracast_stop_scan(void)
{
#ifdef BIS_SELFSCAN_ENABLED
    uint8_t stop_scan [ ] = { APP_BIS_SELFSCAN_OP_SCAN_COMMAND, APP_BIS_SELFSCAN_SCAN_STOP };
    hm_adapter_selfscan_handler(stop_scan, sizeof(stop_scan));
#endif
    return 0;
}

uint8_t hm_adapt_auracast_select_group(const uint8_t *addr, uint8_t addr_type, const uint8_t *broadcast_code, uint16_t code_len)
{
#ifdef BIS_SELFSCAN_ENABLED
    memset(p_base_org, 0, sizeof(p_base_org));
    org_base_len = 0;

    if (code_len > HM_BC_CODE_LEN)
    {
        HM_LOG_E("%s unexpected code_len %d, code_len <= %d", __func__, code_len, HM_BC_CODE_LEN);
        return 0xFF;
    }

    uint8_t bcast_code[HM_BC_CODE_LEN] = { 0 };
    uint8_t start_sync[2 + HM_BC_CODE_LEN] = { APP_BIS_SELFSCAN_OP_SRC_SELECT_CMD };
    ble_bdaddr_t bleAddr = { 0 };

    memcpy(bleAddr.addr, addr, 6);
    bleAddr.addr_type = addr_type;

    start_sync[1] = app_bis_selfscan_get_src_lid_by_addr_info(&bleAddr, 0xFF);
    if (code_len > 0)
    {
        memcpy(bcast_code, broadcast_code, code_len);
        memcpy(start_sync + 2, bcast_code, HM_BC_CODE_LEN);
    }

    hm_adapter_selfscan_handler(start_sync, sizeof(start_sync));
#endif
    return 0;
}

uint8_t hm_adapt_auracast_unselect_group(void)
{
    if (hm_bc_adpt_env.deleg_add_src_lid != 0xFF)
    {
        bta_lea_bis_disable_bis_sync(NULL, 0, false);
    }
    else
    {
#ifdef BIS_SELFSCAN_ENABLED
        uint8_t stop_sync [ ] = { APP_BIS_SELFSCAN_OP_STOP_SYNC };
        hm_adapter_selfscan_handler(stop_sync, sizeof(stop_sync));
#endif
    }

    return 0;
}

void hm_adapt_auracast_deleg_event_handler(const bt_lea_evt_packet_t *evt)
{
    switch (evt->lea_mob_connection_state.header.type)
    {
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_ADD_IND:
        {
            hm_adapt_auracast_deleg_add_src_req_cb(evt->lea_bis_deleg_source_add_ind.src_lid,
                                                   evt->lea_bis_deleg_source_add_ind.pa_syn_req,
                                                   &(evt->lea_bis_deleg_source_add_ind.ea_addr),
                                                   evt->lea_bis_deleg_source_add_ind.ea_sid);
        }
        break;
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_UPD_IND:
        {
            hm_adapt_auracast_deleg_modify_src_req_cb(evt->lea_bis_deleg_source_upd_ind.src_lid,
                                                      evt->lea_bis_deleg_source_upd_ind.pa_syn_req);
        }
        break;
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_RM_IND:
        {
            hm_adapt_auracast_deleg_remove_src_req_cb(evt->lea_bis_deleg_source_removed_ind.src_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STREAM_START_IND:
        {
            hm_adapt_auracast_deleg_stream_start_cb(evt->lea_bis_sink_stream_start_ind.grp_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STREAM_STOP_IND:
        {
            hm_adapt_auracast_deleg_stream_stop_cb(evt->lea_bis_sink_stream_stop_ind.grp_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_PA_INFO_IND:
        {
            hm_adapt_auracast_pa_info_report_cb(&evt->lea_bis_sink_pa_info_report.ea_addr,
                                                evt->lea_bis_sink_pa_info_report.ea_sid,
                                                evt->lea_bis_sink_pa_info_report.p_pa_data,
                                                evt->lea_bis_sink_pa_info_report.pa_data_len);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STATUS_IND:
        {
            hm_adapt_auracast_bis_sink_state_report_cb(evt->lea_bis_sink_state_ind.grp_lid,
                                                       (evt->lea_bis_sink_state_ind.state == 0));
        }
        break;
        default:
        break;
    }
}

void hm_adapt_bluetooth_past(bool agree)
{
    if (hm_bc_adpt_env.deleg_add_src_lid != 0xFF)
    {
        bt_lea_user_cfm_t cfg = {{hm_bc_adpt_env.deleg_add_src_lid,agree}};
        bta_lea_send_user_cfm(NULL, BT_LEA_USER_CFM_DELEG_ADD_SRC, &cfg);

        if (agree == false)
        {
            hm_bc_adpt_env.deleg_add_src_lid = 0xFF;
        }
        else if (hm_bc_adpt_env.pa_sync_req == true)
        {
            HM_ADAPT_SEND_MESSAGE_1(HM_LIB_MSG_AURACAST_ENTRY_SYNC, hm_bc_adpt_env.deleg_add_src_lid);
        }
    }
}

uint8_t hm_adapt_auracast_subgroup_play(uint8_t operation, uint8_t subgroup_idx, uint8_t quality)
{
    bt_lea_user_cfm_t cfm =
    {
        .bis_sgrp_select =
        {
            .subgrp_id = subgroup_idx,
        }
    };

    if (operation == 1)
    {
        // TODO: Should check whether req is received before sending cfm or store cfm value
        //bta_lea_send_user_cfm(NULL, BT_LEA_USER_CFM_DELEG_SUBGRP_PREFER, &cfm);
        bta_lea_send_user_cfm(NULL, BT_LEA_USER_CFM_BIS_SINK_SGRP_SELECT, &cfm);
    }
    else
    {
        return -1;
    }

    return 0;
}

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
