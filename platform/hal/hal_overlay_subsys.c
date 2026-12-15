
/***************************************************************************
 *
 * Copyright 2015-2021 BES.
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
#include "plat_types.h"
#include "hal_overlay.h"
#include "hal_sysfreq.h"
#include "hal_cache.h"
#include "hal_trace.h"
#include "cmsis.h"
#ifdef __ARMCC_VERSION
#include "link_sym_armclang.h"
#endif
#include "hal_overlay_subsys.h"
#include "mpu.h"
#include "system_subsys.h"

//TODO:only support m55 currently, hifi4 will be later
#ifndef NO_OVERLAY

#if defined(CHIP_ROLE_CP) || defined(CHIP_SUBSYS_SENS) || \
        (defined(CHIP_SUBSYS_BTH) ^ defined(BTH_AS_MAIN_MCU))

#define CODE_OVERLAY_MAP_LOC                    __attribute__((section(".code_overlay_map")))

extern uint32_t __overlay_text_start__[];
extern uint32_t __overlay_text_end__[];
extern uint32_t __overlay_data_start__[];
extern uint32_t __overlay_data_end__[];
extern uint32_t __overlay_text0_load_offset__[];
extern uint32_t __overlay_data0_load_offset__[];
extern uint32_t __overlay_text1_load_offset__[];
extern uint32_t __overlay_data1_load_offset__[];
extern uint32_t __overlay_text2_load_offset__[];
extern uint32_t __overlay_data2_load_offset__[];
extern uint32_t __overlay_text3_load_offset__[];
extern uint32_t __overlay_data3_load_offset__[];
extern uint32_t __overlay_text4_load_offset__[];
extern uint32_t __overlay_data4_load_offset__[];
extern uint32_t __overlay_text5_load_offset__[];
extern uint32_t __overlay_data5_load_offset__[];
extern uint32_t __overlay_text6_load_offset__[];
extern uint32_t __overlay_data6_load_offset__[];
extern uint32_t __overlay_text7_load_offset__[];
extern uint32_t __overlay_data7_load_offset__[];
extern uint32_t __overlay_text0_size__[];
extern uint32_t __overlay_data0_size__[];
extern uint32_t __overlay_text1_size__[];
extern uint32_t __overlay_data1_size__[];
extern uint32_t __overlay_text2_size__[];
extern uint32_t __overlay_data2_size__[];
extern uint32_t __overlay_text3_size__[];
extern uint32_t __overlay_data3_size__[];
extern uint32_t __overlay_text4_size__[];
extern uint32_t __overlay_data4_size__[];
extern uint32_t __overlay_text5_size__[];
extern uint32_t __overlay_data5_size__[];
extern uint32_t __overlay_text6_size__[];
extern uint32_t __overlay_data6_size__[];
extern uint32_t __overlay_text7_size__[];
extern uint32_t __overlay_data7_size__[];

CODE_OVERLAY_MAP_LOC
const struct OVERLAY_INFO_T overlay_info = {
    .exec_info = {
        (uint32_t)__overlay_text_start__,
        (uint32_t)__overlay_text_end__,
        (uint32_t)__overlay_data_start__,
        (uint32_t)__overlay_data_end__,
    },

    .overlay_seg = {
        [0] = {
            (uint32_t)__overlay_text0_load_offset__,
            (uint32_t)__overlay_text0_size__,
            (uint32_t)__overlay_data0_load_offset__,
            (uint32_t)__overlay_data0_size__,
        },

        [1] = {
            (uint32_t)__overlay_text1_load_offset__,
            (uint32_t)__overlay_text1_size__,
            (uint32_t)__overlay_data1_load_offset__,
            (uint32_t)__overlay_data1_size__,
        },
        [2] = {
            (uint32_t)__overlay_text2_load_offset__,
            (uint32_t)__overlay_text2_size__,
            (uint32_t)__overlay_data2_load_offset__,
            (uint32_t)__overlay_data2_size__,
        },
        [3] = {
            (uint32_t)__overlay_text3_load_offset__,
            (uint32_t)__overlay_text3_size__,
            (uint32_t)__overlay_data3_load_offset__,
            (uint32_t)__overlay_data3_size__,
        },
        [4] = {
            (uint32_t)__overlay_text4_load_offset__,
            (uint32_t)__overlay_text4_size__,
            (uint32_t)__overlay_data4_load_offset__,
            (uint32_t)__overlay_data4_size__,
        },
        [5] = {
            (uint32_t)__overlay_text5_load_offset__,
            (uint32_t)__overlay_text5_size__,
            (uint32_t)__overlay_data5_load_offset__,
            (uint32_t)__overlay_data5_size__,
        },
        [6] = {
            (uint32_t)__overlay_text6_load_offset__,
            (uint32_t)__overlay_text6_size__,
            (uint32_t)__overlay_data6_load_offset__,
            (uint32_t)__overlay_data6_size__,
        },
        [7] = {
            (uint32_t)__overlay_text7_load_offset__,
            (uint32_t)__overlay_text7_size__,
            (uint32_t)__overlay_data7_load_offset__,
            (uint32_t)__overlay_data7_size__,
        },
    },
};

extern uint32_t __code_overlay_map_start[];
extern uint32_t __code_overlay_map_end[];
extern uint32_t __code_overlay_map_offset[];

SUBSYS_SEGMENT_LOC
const struct SUBSYS_SEGMENT overlay_seg = {
    .seg_name = ".overlay_info",
    .vaddr_start = (uint32_t)__code_overlay_map_start,
    .vaddr_end = (uint32_t)__code_overlay_map_end,
    .laddr_offset = (uint32_t)__code_overlay_map_offset,
};

#else //code for loader

static uint32_t *overlay_text_start;

static uint32_t *overlay_data_start;


#define OVERLAY_IS_FREE  0
#define OVERLAY_IS_USED  1

static bool segment_state[HAL_OVERLAY_ID_QTY];

static enum HAL_OVERLAY_ID_T cur_overlay_id = HAL_OVERLAY_ID_QTY;

static uint32_t * subsys_text_load_start[HAL_OVERLAY_ID_QTY];

static uint32_t * subsys_text_load_stop[HAL_OVERLAY_ID_QTY];

static uint32_t * subsys_data_load_start[HAL_OVERLAY_ID_QTY];

static uint32_t * data_load_stop[HAL_OVERLAY_ID_QTY];

enum HAL_OVERLAY_RET_T hal_overlay_subsys_set_text_exec_addr(
                    enum OVERLAY_SUBSYS_T chip_id, uint32_t text_vma,
                    uint32_t text_size, uint32_t data_vma, uint32_t data_size)
{
    enum HAL_OVERLAY_RET_T ret;

    ret = HAL_OVERLAY_RET_OK;

  overlay_text_start = (uint32_t *)text_vma;
  overlay_data_start = (uint32_t *)data_vma;

  return ret;
}

enum HAL_OVERLAY_RET_T hal_overlay_subsys_set_text_addr(enum OVERLAY_SUBSYS_T chip_id,
                        enum HAL_OVERLAY_ID_T id, uint32_t start, uint32_t stop)
{
    enum HAL_OVERLAY_RET_T ret;

    CHECK_OVERLAY_ID(id);
    ret = HAL_OVERLAY_RET_OK;

    subsys_text_load_start[id] = (uint32_t *)start;
    subsys_text_load_stop[id] = (uint32_t *)stop;

    return ret;
}

enum HAL_OVERLAY_RET_T hal_overlay_subsys_set_data_addr(enum OVERLAY_SUBSYS_T chip_id,
                        enum HAL_OVERLAY_ID_T id, uint32_t start, uint32_t stop)
{
    enum HAL_OVERLAY_RET_T ret;

    CHECK_OVERLAY_ID(id);
    ret = HAL_OVERLAY_RET_OK;

    subsys_data_load_start[id] = (uint32_t *)start;
    data_load_stop[id] =  (uint32_t *)stop;

    return ret;
}

/*must called by lock get */
static void invalid_overlay_cache(enum HAL_OVERLAY_ID_T id)
{
    return;
}

static bool hal_overlay_subsys_is_used(void);
static void hal_overlay_subsys_acquire(enum HAL_OVERLAY_ID_T id);
static void hal_overlay_subsys_release(enum HAL_OVERLAY_ID_T id);

enum HAL_OVERLAY_RET_T hal_overlay_subsys_load(enum OVERLAY_SUBSYS_T chip_id,
                                                enum HAL_OVERLAY_ID_T id)
{
    enum HAL_OVERLAY_RET_T ret;

    CHECK_OVERLAY_ID(id);
    ret = HAL_OVERLAY_RET_OK;

    uint32_t lock;
    uint32_t *dst, *src;

    if (hal_overlay_subsys_is_used()) {
        ASSERT(0, "overlay %d is in use", id);
        return HAL_OVERLAY_RET_IN_USE;
    }

    hal_sysfreq_req(HAL_SYSFREQ_USER_OVERLAY_SUBSYS, HAL_CMU_FREQ_52M);
    lock = int_lock();

    if (cur_overlay_id == HAL_OVERLAY_ID_QTY) {
        cur_overlay_id = HAL_OVERLAY_ID_IN_CFG;
    } else if (cur_overlay_id == HAL_OVERLAY_ID_IN_CFG) {
        ret = HAL_OVERLAY_RET_IN_CFG;
    } else {
        ret = HAL_OVERLAY_RET_IN_USE;
    }

    if (ret != HAL_OVERLAY_RET_OK) {
        goto _exit;
    }

    hal_overlay_subsys_acquire(id);
    mpu_disable();

    for (dst = overlay_text_start, src = subsys_text_load_start[id];
            src < subsys_text_load_stop[id];
            dst++, src++) {
        *dst = *src;
    }

    for (dst = overlay_data_start, src = subsys_data_load_start[id];
            src < data_load_stop[id];
            dst++, src++) {
        *dst = *src;
    }

    mpu_enable();
    cur_overlay_id = id;
    segment_state[id] = OVERLAY_IS_USED;

_exit:
    int_unlock(lock);
    hal_sysfreq_req(HAL_SYSFREQ_USER_OVERLAY_SUBSYS, HAL_CMU_FREQ_32K);

    return ret;
}

enum HAL_OVERLAY_RET_T hal_overlay_subsys_unload(enum OVERLAY_SUBSYS_T chip_id,
                                                enum HAL_OVERLAY_ID_T id)
{
    enum HAL_OVERLAY_RET_T ret;

    CHECK_OVERLAY_ID(id);
    ret = HAL_OVERLAY_RET_OK;

    uint32_t lock;

    lock = int_lock();
    if (cur_overlay_id == id) {
        cur_overlay_id = HAL_OVERLAY_ID_QTY;
    } else if (cur_overlay_id == HAL_OVERLAY_ID_IN_CFG) {
        ret = HAL_OVERLAY_RET_IN_CFG;
    } else {
        ret = HAL_OVERLAY_RET_IN_USE;
    }
    hal_overlay_subsys_release(id);
    int_unlock(lock);

    return ret;
}

/*
 * acquire one overlay segment
 */
void hal_overlay_subsys_acquire(enum HAL_OVERLAY_ID_T id)
{
    uint32_t lock;

    CHECK_OVERLAY_ID(id);
    segment_state[id] = OVERLAY_IS_USED;

    lock = int_lock();
    invalid_overlay_cache(id);
    int_unlock(lock);
    return;
}

/*
 * release one overlay segment
 */
void hal_overlay_subsys_release(enum HAL_OVERLAY_ID_T id)
{
    CHECK_OVERLAY_ID(id);
    segment_state[id] = OVERLAY_IS_FREE;
    return;
}

/*
 * check if any overlay segment is used
 */
bool hal_overlay_subsys_is_used(void)
{
    int i;
    uint32_t lock;

    lock = int_lock();
    for (i = 0; i < HAL_OVERLAY_ID_QTY; i++) {
        // if any segment is in use, the overlay is used;
        if (segment_state[i] == OVERLAY_IS_USED ) {
            int_unlock(lock);
            return true;
        }
    }
    int_unlock(lock);
    return false;
}

static const struct OVERLAY_INFO_T *subsys_loader_get_overlay_info(uint32_t addr,
                                                        struct SUBSYS_SEGMENT *seg)
{
    return (const struct OVERLAY_INFO_T *)(addr + seg->laddr_offset);
}

static int subsys_loader_setup_overlay(enum OVERLAY_SUBSYS_T subsys_id,
                                uint32_t addr, struct SUBSYS_SEGMENT *seg,
                                HAL_OVERLAY_CONV_CB conv_cb)
{
    const struct OVERLAY_INFO_T *overlay_info = subsys_loader_get_overlay_info(addr, seg);
    const struct SUBSYS_OVERLAY_EXEC_T *exec_info = &overlay_info->exec_info;
    const struct SUBSYS_OVERLAY_ITEM_T *seg_info = &overlay_info->overlay_seg[0];

    uint32_t overlay_text_sz = exec_info->text_end_addr - exec_info->text_start_addr;
    uint32_t overlay_data_sz = exec_info->data_end_addr - exec_info->data_start_addr;
    uint32_t text_vma = exec_info->text_start_addr;
    uint32_t text_size = overlay_text_sz;

    uint32_t data_vma = exec_info->data_start_addr;
    uint32_t data_size = overlay_data_sz;

    if (conv_cb) {
        text_vma = conv_cb(text_vma);
        data_vma = conv_cb(data_vma);
    }

    hal_overlay_subsys_set_text_exec_addr(subsys_id, text_vma, text_size, data_vma, data_size);

    for (int id = 0; id < SUBSYS_OVERLAY_CNT; id++) {
        uint32_t text_load_start, text_load_stop;
        uint32_t data_load_start, data_load_stop;

        text_load_start = addr + seg_info->text_offset;
        text_load_stop = text_load_start + seg_info->text_size;
        hal_overlay_subsys_set_text_addr(subsys_id, id, text_load_start, text_load_stop);

        data_load_start = addr + seg_info->data_offset;
        data_load_stop = data_load_start + seg_info->data_size;
        hal_overlay_subsys_set_data_addr(subsys_id, id, data_load_start, data_load_stop);

        seg_info++;
    }

    //for test...
    /* hal_overlay_subsys_load(subsys_id, 1); */

    return 0;
}

int hal_overlay_subsys_init(uint32_t image_addr, enum OVERLAY_SUBSYS_T subsys_id,
                                                SUBSYS_EXEC_ADDR_CONV_CB conv_cb)
{
    struct SUBSYS_SEGMENT *overlay_seg;
    int ret;

    overlay_seg = subsys_loader_get_segment(image_addr, ".overlay_info");
    if (!overlay_seg)
        return 1;

    ret = subsys_loader_setup_overlay(subsys_id, image_addr, overlay_seg, conv_cb);
    if (ret) {
        return 2;
    }

    return 0;
}
#endif

#endif //NO_OVERLAY

