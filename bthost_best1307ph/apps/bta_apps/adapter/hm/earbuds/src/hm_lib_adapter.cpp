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

#include "hm_adapt_thread_send.h"
#include "hm_lib_msg.h"
#include "hm_adapt_svc_base.h"
#include "hm_lib_adapter.h"

#include "hal_trace.h"
#include "plat_types.h"

extern int hm_adapt_bt_setup(void);
extern int hm_adapt_le_setup(void);
extern int hm_adapt_bc_setup(void);
extern int hm_adapt_ui_setup(void);

#define HM_ADAPT_GEN_MSG_MAP_ITEM(type)     { .id = HM_LIB_MSG_##type, .str = #type }

struct hm_adapt_msg_map
{
    uint16_t id;
    const char* str;
} g_hm_adapt_msg_map[] =
{
    HM_ADAPT_GEN_MSG_MAP_ITEM(SYS_PROBE_DONE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(SYS_STARTUP_DONE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(SYS_HEARTBEAT_1S),

    HM_ADAPT_GEN_MSG_MAP_ITEM(BATTERY_CHARGER_IN_OUT),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BATTERY_CHARGER_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BATTERY_PERCENT_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BATTERY_REPORT_ALARM),

    HM_ADAPT_GEN_MSG_MAP_ITEM(WEAR_STATE_UPDATE),

    HM_ADAPT_GEN_MSG_MAP_ITEM(KEY_EVENT),
    HM_ADAPT_GEN_MSG_MAP_ITEM(KEY_FUNC),

    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_ENABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_DISABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_ENTRY_PAIRING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_EXIT_PAIRING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_ENTRY_RECONNECTING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_EXIT_RECONNECTING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_MEDIA_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_MEDIA_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_MEDIA_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CALL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CALL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CALL_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CONTROL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CONTROL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(BT_CONTROL_VOLUME_UPDATE),

    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_ENABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_DISABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_ENTRY_PAIRING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_EXIT_PAIRING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_ENTRY_RECONNECTING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_EXIT_RECONNECTING),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_MEDIA_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_MEDIA_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_MEDIA_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CALL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CALL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CALL_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CONTROL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CONTROL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(LEA_CONTROL_VOLUME_UPDATE),

    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_ENABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_DISABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_ENTRY_SCAN),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_EXIT_SCAN),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_ENTRY_SYNC),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_EXIT_SYNC),
    HM_ADAPT_GEN_MSG_MAP_ITEM(AURACAST_STREAM_STATE_UPDATE),

    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_ENABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_DISABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_PLUGGED_IN),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_PLUGGED_OUT),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_MEDIA_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_MEDIA_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_MEDIA_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CALL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CALL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CALL_STATE_UPDATE),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CONTROL_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CONTROL_DISCONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(USB_CONTROL_VOLUME_UPDATE),

    HM_ADAPT_GEN_MSG_MAP_ITEM(GEMINI_ENABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(GEMINI_DISABLED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(GEMINI_CONNECTED),
    HM_ADAPT_GEN_MSG_MAP_ITEM(GEMINI_DISCONNECTED),

    HM_ADAPT_GEN_MSG_MAP_ITEM(BUTT),
};

static const char* hm_adapt_get_msg_str(uint32_t msg_id)
{
    msg_id &= 0x0000FFFF;

    for (uint32_t i = 0; i < sizeof(g_hm_adapt_msg_map); i++)
    {
        if (g_hm_adapt_msg_map[i].id == msg_id)
        {
            return g_hm_adapt_msg_map[i].str;
        }
    }

    return "UNKNOWN";
}

WEAK int32_t hm_adapt_send_message(uint32_t id,
                                   uint32_t param0,
                                   uint32_t param1,
                                   uint32_t param2,
                                   uint32_t param3)
{
    TRACE(0, "(HM MSG 0x%04x)[%s] (0x%x,0x%x,0x%x,0x%x)", *(((uint16_t *)&id)), hm_adapt_get_msg_str(id), param0, param1, param2, param3);

    return 0;
}

int hm_adapt_customer_init(void)
{
    return 0;
}

int hm_adapt_customer_setup(void)
{
    return 0;
}

int hm_adapt_customer_deinit(void)
{
    return 0;
}

int hm_adapt_internal_init(void)
{
    hm_adapt_bt_setup();
    hm_adapt_le_setup();
    hm_adapt_bc_setup();
    hm_adapt_ui_setup();

    return 0;
}

#endif // CUSTOMER_ADAPTER_HM_SUPPORT
