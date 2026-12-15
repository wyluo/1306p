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
#ifndef __DMA_POLLING_CONFIG_H__
#define __DMA_POLLING_CONFIG_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DMA_POLLING_STATUS_T {
    DMA_POLLING_STATUS_INIT,
    DMA_POLLING_STATUS_OPEN,
    DMA_POLLING_STATUS_GET,
    DMA_POLLING_STATUS_SEND,
    DMA_POLLING_STATUS_RECV,
    DMA_POLLING_STATUS_CLOSE,
    DMA_POLLING_STATUS_DEINIT,

    DMA_POLLING_STATUS_QTY
};

enum MIC_CHANNEL_INDEX_T {
    MIC_FF = 0,
    MIC_FF_L,
    MIC_FF_R,
    MIC_FF1_L,
    MIC_FF1_R,
    MIC_FB,
    MIC_FB_L,
    MIC_FB_R,
    MIC_TALK,
    MIC_TALK_L,
    MIC_TALK_R,
    MIC_REF,
    MIC_REF_L,
    MIC_REF_R,
    MIC_QTY
};

struct dma_polling_cmd {
    /* uint32_t (not enum) on purpose: this struct is shared between
     * cores and enum underlying types are toolchain defined; values
     * come from enum DMA_POLLING_STATUS_T */
    uint32_t status;
    uint8_t  *data_ptr;
    uint32_t data_size;
    uint32_t dma_reg_ptr;   /* DMA register base address (not a pointer) */
    uint32_t dma_irq_ms;
    uint32_t sample_rate;
    uint32_t channel_map;
    uint32_t channel_num;
    uint32_t sample_bytes;
    uint32_t sample_blocks;
    uint32_t algo_name;     /* algorithm ID (not a string) */
    uint8_t  mic_index[MIC_QTY];
};

/* entry of the service side command handler, called directly by the
 * cli when service and cli run on the same core (no DMA_POLLING_SRV_CORE) */
void app_dsp_m55_dma_polling_handler(void *ptr, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* __DMA_POLLING_CONFIG_H__ */
