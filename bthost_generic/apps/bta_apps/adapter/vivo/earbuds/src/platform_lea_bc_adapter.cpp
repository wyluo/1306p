/***************************************************************************
 *
 * Copyright 2023-2026 BES.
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
#if (BLE_AUDIO_ENABLED)
#include "platform_lea_adapter.h"
#include "platform_le_adapter.h"
#include "platform_bt_types.h"
#include "platform_utils.h"
#include "bta_ble_api.h"
#include "hal_trace.h"
#include "cmsis_os.h"
#include "string.h"

#define ADA_BC_STRING_MAX_LEN                           (32)
#define ADA_BC_CODEC_ID_LENGTH                          (5)
#define ADA_BC_AD_SRVC_DATA                             (0x16)
#define ADA_BC_UUID_BAA_SRVC                            (0x1851) // Basic Audio Announcement Service
#define ADA_BC_ADAPT_MIN(a, b)                          ((a) < (b) ? (a) : (b))
#define ADA_LEA_BC_DELEG_PA_SGRP_MAX                    (4)   /**< Max subgroups we cache from PA BASE */

#define ADA_CC_SPEC_TYPE_SAMPLE_FREQUENCY               (0x01)
#define ADA_CC_SPEC_TYPE_FRAME_DURATION                 (0x02)
#define ADA_CC_SPEC_TYPE_AUDIO_CHANNEL_ALLOCATION       (0x03)
#define ADA_CC_SPEC_TYPE_OCTETS_PER_CODEC_FRAME         (0x04)
#define ADA_CC_SPEC_TYPE_CODEC_FRAME_BLOCKS_PER_SDU     (0x05)

#define ADA_METADATA_TYPE_PROGRAM_INFO                  (0x03)
#define ADA_METADATA_TYPE_STREAM_LANGUAGE               (0x04)

/// Broadcast sink state
enum ada_lea_bc_sink_state
{
    /// Synchronization has been established
    ADA_LEA_BC_SINK_ESTABLISHED = 0x00,
    /// Synchronization has failed
    ADA_LEA_BC_SINK_FAILED = 0x01,
    /// Synchronization establishment has been cancelled
    ADA_LEA_BC_SINK_CANCELLED = 0x02,
    /// Synchronization has been lost
    ADA_LEA_BC_SINK_LOST = 0x03,
    /// Synchronization stopped due to peer termination
    ADA_LEA_BC_SINK_PEER_TERMINATE = 0x04,
    /// Synchronization stopped due to upper layer termination
    ADA_LEA_BC_SINK_UPPER_TERMINATE = 0x05,
    /// Synchronization stopped due to an encryption error
    ADA_LEA_BC_SINK_MIC_FAILURE = 0x06,
    /// Synchronization stopped due to assistant termination
    ADA_LEA_BC_SINK_ASSIST_TERMINATE = 0x07,
};

/// PA sync state
enum ada_lea_bc_scan_state
{
    ///  group in idle state
    ADA_LEA_BC_SCAN_STATE_IDLE = 0,
    ///  group in scanning state
    ADA_LEA_BC_SCAN_STATE_SCANNING,
    ///  group in periodic synchronizing state
    ADA_LEA_BC_SCAN_STATE_SYNCHRONIZING,
    ///  group in periodic synchronized state
    ADA_LEA_BC_SCAN_STATE_SYNCHRONIZED,
};

typedef struct
{
    union
    {
        uint8_t mask;
        struct
        {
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
} ada_lea_bc_codec_spec_cfgs_t;

typedef struct
{
    uint8_t program_info[ADA_BC_STRING_MAX_LEN];
    uint8_t stream_language[ADA_BC_STRING_MAX_LEN];
} ada_lea_bc_metadata_info_t;

static bool ada_lea_bc_get_ad_ltv(const uint8_t *p_data_ltv, uint8_t total_len, uint8_t ad_type, const uint8_t **pp_ltv_get)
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

static void ada_lea_bc_parse_codec_spec_cfgs(uint8_t *p_data, uint16_t data_len, ada_lea_bc_codec_spec_cfgs_t *p_result)
{
    uint8_t type = 0;
    uint8_t len = 0;

    BUF_INIT(p_data);

    while (BUF_GET_OFFSET() < data_len)
    {
        BUF_LDR_VAL8(len);
        BUF_LDR_VAL8(type);
        switch (type)
        {
            case ADA_CC_SPEC_TYPE_SAMPLE_FREQUENCY:
            {
                p_result->types.sample_frequency = true;
                BUF_LDR_VAL8(p_result->sample_frequency);
            }
            break;
            case ADA_CC_SPEC_TYPE_FRAME_DURATION:
            {
                p_result->types.frame_duration = true;
                BUF_LDR_VAL8(p_result->frame_duration);
            }
            break;
            case ADA_CC_SPEC_TYPE_AUDIO_CHANNEL_ALLOCATION:
            {
                p_result->types.audio_channel_allocation = true;
                BUF_LDR_VAL32(p_result->audio_channel_allocation);
            }
            break;
            case ADA_CC_SPEC_TYPE_OCTETS_PER_CODEC_FRAME:
            {
                p_result->types.octets_per_codec_frame = true;
                BUF_LDR_VAL16(p_result->octets_per_codec_frame);
            }
            break;
            case ADA_CC_SPEC_TYPE_CODEC_FRAME_BLOCKS_PER_SDU:
            {
                p_result->types.codec_frame_blocks_per_sdu = true;
                BUF_LDR_VAL8(p_result->codec_frame_blocks_per_sdu);
            }
            break;
            default:
            {
                TRACE(0, "%s invalid type %d", __func__, type);
                BUF_ADD_OFFSET(len - 1);
            }
            break;
        }
    }

    TRACE(0, "%s {types:0x%02x,sample_freq:%d,frame_duration:%d,audio_chan_alloc:%d,octets_per_frame:%d,blocks_per_sdu:%d}", __func__,
          p_result->types.mask, p_result->sample_frequency, p_result->frame_duration, p_result->audio_channel_allocation,
          p_result->octets_per_codec_frame, p_result->codec_frame_blocks_per_sdu);
}

static void ada_lea_bc_parse_metadata_info(uint8_t *p_data, uint16_t data_len, ada_lea_bc_metadata_info_t *p_result)
{
    uint8_t type = 0;
    uint8_t length = 0;

    BUF_INIT(p_data);

    memset(p_result, 0, sizeof(ada_lea_bc_metadata_info_t));

    while (BUF_GET_OFFSET() < data_len)
    {
        BUF_LDR_VAL8(length);
        length -= 1;
        BUF_LDR_VAL8(type);
        switch (type)
        {
            case ADA_METADATA_TYPE_PROGRAM_INFO:
            {
                BUF_LDR_VAR(p_result->program_info, ADA_BC_ADAPT_MIN(length, sizeof(p_result->program_info)));
                BUF_ADD_OFFSET(length - ADA_BC_ADAPT_MIN(length, sizeof(p_result->program_info)));
            }
            break;
            case ADA_METADATA_TYPE_STREAM_LANGUAGE:
            {
                BUF_LDR_VAR(p_result->stream_language, ADA_BC_ADAPT_MIN(length, sizeof(p_result->stream_language)));
                BUF_ADD_OFFSET(length - ADA_BC_ADAPT_MIN(length, sizeof(p_result->stream_language)));
            }
            break;
            default:
            {
                BUF_ADD_OFFSET(length);
            }
            break;
        }
    }

    TRACE(0, "%s {program_info %s, stream_language %s}", __func__,
          (char *)p_result->program_info, (char *)p_result->stream_language);
}

static void ada_lea_bc_deleg_add_src_req_cb(uint8_t src_lid, uint8_t con_lid, bool pa_sync_req, const ble_bdaddr_t *p_ea_addr, uint8_t ea_sid)
{
    TRACE(0, "d(%d) Delegator add src %d, sync %d", con_lid, src_lid, pa_sync_req);
}

static void ada_lea_bc_deleg_modify_src_req_cb(uint8_t src_lid, uint8_t con_lid, bool pa_sync_req)
{
    TRACE(0, "d(%d) Delegator modify src %d, sync %d", con_lid, src_lid, pa_sync_req);
}

static void ada_lea_bc_deleg_remove_src_req_cb(uint8_t src_lid, uint8_t con_lid)
{
    TRACE(0, "d(%d) Delegator remove src %d", con_lid, src_lid);
}

static void ada_lea_bc_deleg_stream_start_cb(uint8_t grp_lid, uint8_t src_lid)
{
    TRACE(0, "Delegator stream started src %d", src_lid);
}

static void ada_lea_bc_deleg_stream_stop_cb(uint8_t grp_lid, uint8_t src_lid)
{
    TRACE(0, "Delegator stream stopped src %d", src_lid);
}

static void ada_lea_bc_scan_state_ind_cb(const ble_bdaddr_t *p_ea_addr, uint8_t ea_sid,
                                         uint8_t scan_state, uint16_t err_code)
{
    // scan_state @see enum ada_lea_bc_scan_state
    TRACE(0, "Delegator Scan state = %d, err_code = %d", scan_state, err_code);
}

static void ada_lea_bc_deleg_base_info_cb(const ble_bdaddr_t *p_src_addr, uint8_t adv_sid,
                                          const uint8_t *p_base_data, uint16_t data_len)
{
    uint8_t num_bis = 0;
    uint8_t codec_id[ADA_BC_CODEC_ID_LENGTH] = { 0 };
    uint8_t subgrp_codec_spec_cfg_len = 0;
    uint8_t *p_subgrp_codec_spec_cfg = NULL;
    uint8_t metadata_len = 0;
    uint8_t *p_subgrp_metadata_info = NULL;
    uint8_t bis_codec_spec_cfg_len = 0;
    uint8_t subgroup_count = 0;

    TRACE(0, "%s len:%d", __func__, data_len);

    BUF_INIT((uint8_t *)p_base_data);

    BUF_ADD_OFFSET(1); // * skip length field
    BUF_ADD_OFFSET(1); // * skip type field
    BUF_ADD_OFFSET(2); // * skip UUID
    BUF_ADD_OFFSET(3); // * skip Presentation_Delay

    BUF_LDR_VAL8(subgroup_count);
    if (subgroup_count > ADA_LEA_BC_DELEG_PA_SGRP_MAX)
    {
        subgroup_count = ADA_LEA_BC_DELEG_PA_SGRP_MAX;
    }

    for (int i = 0; i < subgroup_count; i++)
    {
        BUF_LDR_VAL8(num_bis);
        BUF_LDR_VAR(codec_id, ADA_BC_CODEC_ID_LENGTH);
        BUF_LDR_VAL8(subgrp_codec_spec_cfg_len);
        if (subgrp_codec_spec_cfg_len)
        {
            p_subgrp_codec_spec_cfg = BUF_GET_CURR();
            ada_lea_bc_codec_spec_cfgs_t parsed = {0};
            ada_lea_bc_parse_codec_spec_cfgs(p_subgrp_codec_spec_cfg, subgrp_codec_spec_cfg_len, &parsed);
            BUF_ADD_OFFSET(subgrp_codec_spec_cfg_len); // * skip codec_spec_cfg
        }
        BUF_LDR_VAL8(metadata_len);
        if (metadata_len)
        {
            p_subgrp_metadata_info = BUF_GET_CURR();
            ada_lea_bc_metadata_info_t parsed = {0};
            ada_lea_bc_parse_metadata_info(p_subgrp_metadata_info, metadata_len, &parsed);
            BUF_ADD_OFFSET(metadata_len); // * skip metadata_info
        }
        for (int k = 0; k < num_bis; k++)
        {
            BUF_ADD_OFFSET(1); // * skip bis_index
            BUF_LDR_VAL8(bis_codec_spec_cfg_len);
            if (bis_codec_spec_cfg_len)
            {
                BUF_ADD_OFFSET(bis_codec_spec_cfg_len);
            }
        }
    }
}

static void ada_lea_bc_pa_info_report_cb(const ble_bdaddr_t *p_ea_addr, uint8_t ea_sid,
                                         const uint8_t *p_pa_data, uint8_t pa_data_len,
                                         const bt_ble_big_info_t *p_big_info)
{
    bool found = false;
    const uint8_t *p_baa_ltv = NULL;

    while (ada_lea_bc_get_ad_ltv(p_pa_data, pa_data_len, ADA_BC_AD_SRVC_DATA, &p_baa_ltv))
    {
        if (ADA_BC_UUID_BAA_SRVC != (p_baa_ltv[2] | (p_baa_ltv[3] << 8)))
        {
            pa_data_len -= p_baa_ltv + p_baa_ltv[0] + 1 - p_pa_data;
            p_pa_data = p_baa_ltv + p_baa_ltv[0] + 1;
            continue;
        }

        found = true;
        break;
    }

    TRACE(0, "Delegator PA report left len = %d, found %d", pa_data_len, found);

    if (found)
    {
        ada_lea_bc_deleg_base_info_cb(p_ea_addr, ea_sid, p_baa_ltv, p_baa_ltv[0] + 1);
    }

    if (p_big_info)
    {
        TRACE(0, "Delegator BIG info report enc = %d", p_big_info->encrypted);
    }
}

static void ada_lea_bc_bis_sink_state_report_cb(uint8_t src_lid, uint8_t state)
{
    /// @see enum ada_lea_bc_sink_state
    TRACE(0, "Delegator sink state src %d state = %d", src_lid, state);
}

void ada_lea_bc_delegator_event_ind(const bt_lea_evt_packet_t *evt)
{
    switch (evt->lea_mob_connection_state.header.type)
    {
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_ADD_IND:
        {
            ada_lea_bc_deleg_add_src_req_cb(evt->lea_bis_deleg_source_add_ind.src_lid,
                                            evt->lea_bis_deleg_source_add_ind.con_lid,
                                            evt->lea_bis_deleg_source_add_ind.pa_syn_req,
                                            &(evt->lea_bis_deleg_source_add_ind.ea_addr),
                                            evt->lea_bis_deleg_source_add_ind.ea_sid);
        }
        break;
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_UPD_IND:
        {
            ada_lea_bc_deleg_modify_src_req_cb(evt->lea_bis_deleg_source_upd_ind.src_lid,
                                               evt->lea_bis_deleg_source_upd_ind.con_lid,
                                               evt->lea_bis_deleg_source_upd_ind.pa_syn_req);
        }
        break;
        case BT_LEA_EVT_BIS_DELEGE_SOURCE_RM_IND:
        {
            ada_lea_bc_deleg_remove_src_req_cb(evt->lea_bis_deleg_source_removed_ind.src_lid,
                                               evt->lea_bis_deleg_source_removed_ind.con_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STREAM_START_IND:
        {
            ada_lea_bc_deleg_stream_start_cb(evt->lea_bis_sink_stream_start_ind.grp_lid,
                                             evt->lea_bis_sink_stream_start_ind.deleg_src_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STREAM_STOP_IND:
        {
            ada_lea_bc_deleg_stream_stop_cb(evt->lea_bis_sink_stream_stop_ind.grp_lid,
                                            evt->lea_bis_sink_stream_stop_ind.deleg_src_lid);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_SCAN_STATE_IND:
        {
            ada_lea_bc_scan_state_ind_cb(&evt->lea_bis_sink_scan_state_ind.ea_addr,
                                         evt->lea_bis_sink_scan_state_ind.ea_sid,
                                         evt->lea_bis_sink_scan_state_ind.scan_state,
                                         evt->lea_bis_sink_scan_state_ind.err_code);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_PA_INFO_IND:
        {
            ada_lea_bc_pa_info_report_cb(&evt->lea_bis_sink_pa_info_report.ea_addr,
                                         evt->lea_bis_sink_pa_info_report.ea_sid,
                                         evt->lea_bis_sink_pa_info_report.p_pa_data,
                                         evt->lea_bis_sink_pa_info_report.pa_data_len,
                                         evt->lea_bis_sink_pa_info_report.p_big_info);
        }
        break;
        case BT_LEA_EVT_BIS_SINK_STATUS_IND:
        {
            ada_lea_bc_bis_sink_state_report_cb(evt->lea_bis_sink_state_ind.deleg_src_lid,
                                                evt->lea_bis_sink_state_ind.state);
        }
        break;
        default:
            break;
    }
}

void ada_lea_bc_delegator_stop_curr_play(void)
{
    bta_lea_bis_disable_bis_sync(NULL, 0, false);
}

#endif
