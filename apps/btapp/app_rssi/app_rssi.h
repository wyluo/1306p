/***************************************************************************
 *
 * Copyright 2015-2024 BES.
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
#ifndef __APP_RSSI_H__
#define __APP_RSSI_H__
#include <stdint.h>
#include "bt_common_define.h"

#define APP_RSSI_WINDOW_SIZE            (15)
#define APP_RSSI_MAX_RECORD_NUM         (2)

#define APP_RSSI_BASE_SAMPLE_INTERVAL   (50)
#define APP_RSSI_TWS_SAMPLE_INTERVAL    (200)

#define APP_RSSI_GET_PEER_RSSI_INTERVAL (3000)
#define APP_RSSI_SAMPLE_TIMEOUT         (15000)


#define APP_RSSI_ALWAYS_TRIGGER         (0)
#define APP_RSSI_EVENT_TRIGGER          (1)

#define APP_RSSI_TRIGGER_MODE           APP_RSSI_EVENT_TRIGGER

typedef struct
{
    int8_t rssi;
    int8_t rssi_min;
    int8_t rssi_max;
    uint8_t rxgain;
    uint8_t ser;
} rssi_t;

#define APP_RSSI_HCI_HANDLE_MIN        (0x80)
#define APP_RSSI_HCI_HANDLE_MAX        (0x8F)
#define APP_RSSI_HCI_LINK_ID_INVALID   (0xFF)

/**
 * @brief Length in bytes of an AFH channel map
 *
 * 10 bytes cover 40 channel pairs, i.e. 80 channels, which is enough for the
 * 79 channels defined by the spec.
 */
#define APP_AFH_CHNMAP_LEN             (10)

/**
 * @brief The map is encoded as 1 bit per channel
 *
 * bit(n) == 1 means channel n is available. This is the layout of the
 * controller afh_map register, read by bt_drv_reg_op_acl_chnmap().
 */
#define APP_AFH_MAP_FMT_BITMAP         (0)
/**
 * @brief The map is encoded as 2 bits per channel pair
 *
 * 0x1(01) means the pair is good, 0x3(11) means the pair is bad. All pairs
 * good gives 0x55, all pairs bad gives 0xFF. This is the layout reported by
 * the controller AFH vendor event (0x0B).
 */
#define APP_AFH_MAP_FMT_PAIR           (1)

#define APP_AFH_CHNMAP_AVAIL_INVALID   (0xFF)

/**
 * @brief AFH channel map of one link
 *
 * The spec requires at least 20 channels available for AFH, so the map is
 * always accompanied by a channel count to make that check trivial for the
 * consumer, without having to know which of the two encodings is in use.
 */
typedef struct
{
    /** Raw map as reported by the controller, 10 bytes */
    uint8_t map[APP_AFH_CHNMAP_LEN];
    /** Count of available channels, APP_AFH_CHNMAP_AVAIL_INVALID if unknown */
    uint8_t avail;
    /** Encoding of map, one of APP_AFH_MAP_FMT_xxx */
    uint8_t fmt;
} afh_chnmap_t;

typedef struct
{
    /* remote addr */
    bt_bdaddr_t addr;

    /* local rssi */
    rssi_t local_rssi;

    /* !record peer rssi if snoop connect */
    rssi_t peer_rssi;
} remote_rssi_t;

/**
 * @brief RF information snapshot reported to the upper layer
 *
 * The layout of this structure is part of the ABI shared with every consumer
 * (tota, the customer framework, ...). It must never grow silently: a consumer
 * built against the old layout would get its stack smashed as soon as
 * app_rssi_update_date_pkt() clears the whole structure.
 *
 * The AFH maps and the peer PER therefore live in rssi_rf_info_t, which has its
 * own entry point app_rssi_update_rf_info_pkt(). Do not add fields here.
 */
typedef struct
{
    /** TWS side, non zero means left */
    uint8_t side;

    /** RSSI and PER of the local TWS link receive path */
    rssi_t tws_rssi;

    /** Number of valid entries in remote_rssi[], use it as the loop bound */
    uint8_t remote_num;
    /** Per link information of the connected mobile devices */
    remote_rssi_t remote_rssi[APP_RSSI_MAX_RECORD_NUM];
} rssi_pkt_t;

/**
 * @brief AFH maps of one mobile link
 */
typedef struct
{
    bt_bdaddr_t addr;

    /**
     * @brief AFH map read from the controller register
     *
     * Encoded as APP_AFH_MAP_FMT_BITMAP and refreshed by the sample timer.
     * On chips without a register implementation avail stays
     * APP_AFH_CHNMAP_AVAIL_INVALID.
     */
    afh_chnmap_t local_chnmap;

    /**
     * @brief AFH map reported by the controller event
     *
     * Encoded as APP_AFH_MAP_FMT_PAIR and only updated when the channel
     * classification changes. It is kept in a separate field because the
     * sample timer would overwrite local_chnmap within one period, while the
     * event may arrive only every few seconds.
     */
    afh_chnmap_t evt_chnmap;
} remote_afh_t;

/**
 * @brief Extra RF information, kept out of rssi_pkt_t on purpose
 *
 * Carries the peer PER (the nack information) plus the AFH maps of the TWS and
 * mobile links. Fetch it with app_rssi_update_rf_info_pkt(); it is a separate
 * structure so that extending it never breaks the rssi_pkt_t ABI.
 */
typedef struct
{
    /**
     * @brief RSSI and PER of the peer side TWS link receive path
     *
     * A high per here while the local per is low means the peer cannot
     * receive packets although the local side can, which is the peer NACK
     * case and is mostly not an interference problem.
     */
    rssi_t peer_tws_rssi;

    /** AFH map of the local TWS link, read from the controller register */
    afh_chnmap_t tws_chnmap;

    /** AFH map of the local TWS link, reported by the controller event */
    afh_chnmap_t tws_evt_chnmap;

    /** Number of valid entries in remote_afh[], use it as the loop bound */
    uint8_t remote_num;
    remote_afh_t remote_afh[APP_RSSI_MAX_RECORD_NUM];
} rssi_rf_info_t;

void app_rssi_init();
void app_rssi_sample_task_start();
void app_rssi_sample_task_stop();

/**
 * @brief Fill a snapshot of the RF items into p_pkt
 *
 * The function is a pure read of the cached values: it does not block waiting
 * for new samples, so the caller can ask for the data at any time. Before
 * copying it clears the whole structure, so fields without a valid link are
 * zero instead of the caller stack garbage.
 *
 * @note This function clears exactly sizeof(rssi_pkt_t) bytes, so every caller
 *       must pass a buffer of that size. rssi_pkt_t has a fixed 39-byte layout
 *       shared by all consumers; see the note on the structure above.
 *
 * @param[out] p_pkt   Destination snapshot, must not be NULL
 */
void app_rssi_update_date_pkt(rssi_pkt_t *p_pkt);

/**
 * @brief Fill the extra RF information (peer PER and AFH maps)
 *
 * @param[out] p_pkt   Destination snapshot, must not be NULL
 */
void app_rssi_update_rf_info_pkt(rssi_rf_info_t *p_pkt);

/**
 * @brief Query the AFH map of one link
 *
 * The event result is preferred when available, because it is the real channel
 * classification reported by the controller; the register read is only a
 * fallback and is not implemented on every chip.
 *
 * @param[in]  handle   ACL handle of the link
 * @param[out] chnmap   Destination map
 *
 * @return 0 on success, -1 if the link is unknown
 */
int app_rssi_get_afh_chnmap(uint16_t handle, afh_chnmap_t *chnmap);

/**
 * @brief Vender callback for the LL monitor event, which carries the PER
 *
 * Registered by bts_bt_if_register_vender_ll_monitor_handle() from
 * app_rssi_init(), called from the HCI event context.
 *
 * @param[in]  handle   ACL handle the report belongs to
 * @param[in]  ser      Packet error rate of the local receive path, in percent
 */
void app_rssi_vender_ll_monitor_callback(uint16_t handle, uint8_t ser);

/**
 * @brief Vender callback for the AFH channel map report
 *
 * Registered by bts_bt_if_register_vender_afh_chnmap_handle() from
 * app_rssi_init(). The controller reports the map only when the channel
 * classification changes, so the stored result stays unchanged for a while.
 * The map belongs to a link identified by link_id, the result is dispatched
 * to the TWS link or to the matching mobile link accordingly.
 *
 * @param[in]  link_id   Controller link index, i.e. acl handle - 0x80
 * @param[in]  chnmap    Channel map payload, 2 bits per channel pair
 * @param[in]  len       Length of chnmap, clamped to APP_AFH_CHNMAP_LEN
 */
void app_rssi_vender_afh_chnmap_callback(uint8_t link_id, uint8_t *chnmap, uint8_t len);

#endif /*__APP_RSSI_H__ */
