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
#include <stddef.h>

#include "hal_trace.h"
#include "hal_codec.h"
#include "hal_timer.h"
#include "hal_aud.h"
#include "cmsis.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"
#include "mcu_dsp_m55_app.h"
#include "app_dsp_m55.h"
#include "app_rpc_api.h"
#include "audioflinger.h"
#include "app_utils.h"
#include "tgt_hardware.h"
#include "string.h"
#include "reg_dma.h"
#include "hal_dma.h"
#ifdef DMA_POLLING_SRV_CORE
#include "mcx.h"
#endif
#include "dma_polling_cli.h"
#include "dma_polling_config.h"

#ifdef DMA_POLLING_SRV_CORE
#define MCX_NODE_CONCAT(prefix, suffix) prefix##suffix
#define MCX_NODE_MAP(suffix) MCX_NODE_CONCAT(MCX_NODE_, suffix)

#define MCX_NODE_CORE MCX_NODE_MAP(DMA_POLLING_SRV_CORE)

#if MCX_VERSION_CODE >= MCX_VERSION(1, 2, 0)
static mcx_type_t g_dma_polling_type = 0;
static mcx_endpoint_t g_dma_polling_ep;
#endif
#endif

/* cli state machine + mutex: the public APIs can be called both from
 * the application thread (stream already open -> start directly) and
 * from the audioflinger status callback (af_thread) when the capture
 * stream starts/closes later. The lock serializes both paths and the
 * state makes repeated init/open/close/deinit harmless no-ops */
typedef enum {
    DMA_POLLING_CLI_IDLE = 0,
    DMA_POLLING_CLI_INITED,
    DMA_POLLING_CLI_OPENED,
} dma_polling_cli_state_t;

static volatile dma_polling_cli_state_t g_cli_state = DMA_POLLING_CLI_IDLE;

/* geometry of the last successful INIT, resent by set_irq_ms so the
 * service side can recalculate the frame size from a complete command */
static struct dma_polling_cmd g_last_cmd;

/* max 1ms-ticks to wait for the peer thread to publish the mutex */
#define DMA_POLLING_CLI_MUTEX_WAIT_MAX  (500)

static const osMutexAttr_t g_cli_mutex_attr = {
    .name = "dpa_cli",
};
static osMutexId_t g_cli_mutex = NULL;
static volatile bool g_cli_mutex_creating = false;

static void dma_polling_cli_lock(void)
{
    if (g_cli_mutex == NULL) {
        bool creator = false;
        uint32_t lock = int_lock();
        if (!g_cli_mutex_creating) {
            g_cli_mutex_creating = true;
            creator = true;
        }
        int_unlock(lock);

        if (creator) {
            /* NOTE: osMutexNew allocates RTOS objects and must not be
             * called inside the int_lock critical section above */
            osMutexId_t mutex = osMutexNew(&g_cli_mutex_attr);
            ASSERT(mutex != NULL, "[%s] mutex create failed", __func__);
            g_cli_mutex = mutex;
        } else {
            /* the peer thread is creating it: bounded wait, a stuck
             * creator must not hang this thread forever */
            uint32_t wait_cnt = 0;
            while (g_cli_mutex == NULL) {
                osDelay(1);
                ASSERT(++wait_cnt < DMA_POLLING_CLI_MUTEX_WAIT_MAX,
                       "[%s] ERROR: wait mutex create timeout", __func__);
            }
        }
    }

    osMutexAcquire(g_cli_mutex, osWaitForever);
}

static void dma_polling_cli_unlock(void)
{
    osMutexRelease(g_cli_mutex);
}

static int remote_core_init(void)
{
    TRACE(1, "[%s]", __func__);
#ifdef DMA_POLLING_SRV_CORE
#if MCX_VERSION_CODE >= MCX_VERSION(1, 2, 0)
    mcx_status_t status = MCX_OK;
    mcx_type_alloc("dma_polling", &g_dma_polling_type, &status);
    if (status != MCX_OK) {
        TRACE(1, "mcx_type_alloc failed: %d", status);
        return -1;
    }

    g_dma_polling_ep = mcx_endpoint_open(MCX_NODE_CORE, g_dma_polling_type, &status);
    if (status != MCX_OK) {
        TRACE(2, "%s, mcx_endpoint_open failed: %d", __func__, status);
        return -1;
    }
#else
    mcx_type_init(MCX_TYPE_DMA_POLLING, MCX_NODE_CORE);
#endif
#endif
    return 0;
}

static void remote_core_deinit(void)
{
    TRACE(1, "[%s]", __func__);
#ifdef DMA_POLLING_SRV_CORE
#if MCX_VERSION_CODE >= MCX_VERSION(1, 2, 0)
    if (g_dma_polling_ep != 0) {
        mcx_status_t status = MCX_OK;
        mcx_close(g_dma_polling_ep, &status);
        if (status != MCX_OK) {
            TRACE(2, "[%s] mcx_close failed: %d", __func__, status);
        }
        g_dma_polling_ep = 0;
        g_dma_polling_type = 0;
    }
#else
    mcx_type_deinit(MCX_TYPE_DMA_POLLING, MCX_NODE_CORE);
#endif
#endif
}

static int dma_polling_send_cmd(struct dma_polling_cmd *cmd)
{
    if (cmd == NULL) {
        TRACE(1, "[%s] ERROR: cmd is NULL", __func__);
        return -1;
    }

#ifdef DMA_POLLING_SRV_CORE
#if MCX_VERSION_CODE >= MCX_VERSION(1, 2, 0)
    mcx_status_t status = MCX_OK;

    mcx_send(g_dma_polling_ep, (const uint8_t *)cmd, sizeof(struct dma_polling_cmd), &status);
    if (status != MCX_OK) {
        TRACE(2, "[%s] ERROR: mcx_send status:%d failed:%d", __func__, cmd->status, status);
        return -2;
    }
#else
    mcx_send(MCX_TYPE_DMA_POLLING, MCX_NODE_CORE, (const uint8_t *)cmd, sizeof(struct dma_polling_cmd));
#endif
#else
    app_dsp_m55_dma_polling_handler((void *)cmd, sizeof(struct dma_polling_cmd));
#endif

    TRACE(1, "[%s] status:%d done", __func__, cmd->status);

    return 0;
}

static void dma_polling_get_mic_index(uint32_t mic_cfg, struct dma_polling_cmd *cmd)
{
    uint32_t pos   = 0;
    uint32_t index = 0;

    if (cmd == NULL) {
        TRACE(1, "[%s] ERROR: cmd is NULL", __func__);
        return;
    }

    for (uint32_t i = 0; i < ARRAY_SIZE(cmd->mic_index); ++i) {
        cmd->mic_index[i] = MIC_QTY;
    }

    while (mic_cfg) {
        if (mic_cfg & 0x1) {
            uint32_t bit_mask = (0x1 << pos);
            if (bit_mask & ANC_FF_MIC_CH_L) {
                cmd->mic_index[MIC_FF_L] = index;
            } else if (bit_mask & ANC_FF_MIC_CH_R) {
                cmd->mic_index[MIC_FF_R] = index;
            } else if (bit_mask & ANC_FB_MIC_CH_L) {
                cmd->mic_index[MIC_FB_L] = index;
            } else if (bit_mask & ANC_FB_MIC_CH_R) {
                cmd->mic_index[MIC_FB_R] = index;
            } else if (bit_mask & ANC_TALK_MIC_CH_L) {
                cmd->mic_index[MIC_TALK_L] = index;
            } else if (bit_mask & ANC_TALK_MIC_CH_R) {
                cmd->mic_index[MIC_TALK_R] = index;
            } else if (bit_mask & ANC_REF_MIC_CH_L) {
                cmd->mic_index[MIC_REF_L] = index;
            } else if (bit_mask & ANC_REF_MIC_CH_R) {
                cmd->mic_index[MIC_REF_R] = index;
            }
            index++;
        }

        pos++;
        mic_cfg >>= 1;
    }

    TRACE(9, "ff_l:%d ff_r:%d fb_l:%d fb_r:%d talk_l:%d talk_r:%d ref_l:%d ref_r:%d",
          cmd->mic_index[MIC_FF_L], cmd->mic_index[MIC_FF_R],
          cmd->mic_index[MIC_FB_L], cmd->mic_index[MIC_FB_R],
          cmd->mic_index[MIC_TALK_L], cmd->mic_index[MIC_TALK_R],
          cmd->mic_index[MIC_REF_L], cmd->mic_index[MIC_REF_R]);
}

static int dma_polling_init(uint32_t id, uint32_t sample_blocks, uint32_t ms)
{
    struct dma_polling_cmd cmd;
    uint32_t dst_ch;
    uint32_t dma_base;
    int ret;
    struct AF_STREAM_CONFIG_T *stream_cfg = NULL;

    TRACE(3, "[%s] id:%d sample_blocks:%d", __func__, id, sample_blocks);

    if (sample_blocks == 0 && ms == 0) {
        TRACE(1, "[%s] ERROR: both sample_blocks and ms are 0", __func__);
        return -1;
    }

    dma_polling_cli_lock();

    if (g_cli_state != DMA_POLLING_CLI_IDLE) {
        /* already inited via the direct path or a previous callback:
         * a repeated init (e.g. STARTING cb after direct open) is a no-op */
        TRACE(2, "[%s] WARNING: already inited, state:%d, skip", __func__, g_cli_state);
        dma_polling_cli_unlock();
        return 0;
    }

    if (remote_core_init() != 0) {
        TRACE(1, "[%s] ERROR: remote_core_init failed", __func__);
        dma_polling_cli_unlock();
        return -3;
    }

    memset(&cmd, 0, sizeof(struct dma_polling_cmd));
    ret = af_stream_get_cfg(id, AUD_STREAM_CAPTURE, &stream_cfg, false);
    if (ret != 0 || stream_cfg == NULL) {
        TRACE(3, "[%s] ERROR: af_stream_get_cfg failed, ret:%d stream_cfg:%p", __func__, ret, stream_cfg);
        remote_core_deinit();
        dma_polling_cli_unlock();
        return -2;
    }

    cmd.channel_num = stream_cfg->channel_num;
    cmd.channel_map = stream_cfg->channel_map;
    cmd.sample_rate = stream_cfg->sample_rate;
    // Calculate even-numbered bytes
    cmd.sample_bytes = (stream_cfg->bits + 8) / 16 * 2;
    cmd.data_ptr = stream_cfg->data_ptr;
    cmd.data_size = stream_cfg->data_size;
    cmd.dma_irq_ms = ms;
    cmd.sample_blocks = sample_blocks;
    dma_polling_get_mic_index(stream_cfg->channel_map, &cmd);
    dst_ch = af_stream_get_dma_chan(id, AUD_STREAM_CAPTURE);
    if (dst_ch == HAL_DMA_CHAN_NONE) {
        TRACE(2, "[%s] ERROR: stream id %d has no dma channel assigned", __func__, id);
        remote_core_deinit();
        dma_polling_cli_unlock();
        return -4;
    }
    dma_base = hal_dma_get_base_addr(dst_ch);
    // Obtain a pointer to the DMA address
    cmd.dma_reg_ptr = dma_base + offsetof(struct DMA_T, CH[0]) + (dst_ch & 0xF) * sizeof(struct DMA_CH_T) + 4;

    TRACE(6, "[%s] sample_blocks:%d ch_num:%d rate:%d bytes:%d data_size:%d",
          __func__, sample_blocks, cmd.channel_num, cmd.sample_rate, cmd.sample_bytes, cmd.data_size);

    cmd.status = DMA_POLLING_STATUS_INIT;
    ret = dma_polling_send_cmd(&cmd);
    if (ret != 0) {
        remote_core_deinit();
        dma_polling_cli_unlock();
        return ret;
    }

    /* cache the complete geometry so set_irq_ms can resend it */
    g_last_cmd = cmd;

    g_cli_state = DMA_POLLING_CLI_INITED;

    dma_polling_cli_unlock();

    return 0;
}

int dma_polling_init_sample_blocks(uint32_t id, uint32_t sample_blocks)
{
    return dma_polling_init(id, sample_blocks, 0);
}

int dma_polling_init_ms(uint32_t id, uint32_t irq_ms)
{
    return dma_polling_init(id, 0, irq_ms);
}

int dma_polling_open(void)
{
    struct dma_polling_cmd cmd;
    int ret;

    TRACE(1, "[%s]", __func__);

    dma_polling_cli_lock();

    if (g_cli_state == DMA_POLLING_CLI_OPENED) {
        TRACE(1, "[%s] WARNING: already opened, skip", __func__);
        dma_polling_cli_unlock();
        return 0;
    }
    if (g_cli_state != DMA_POLLING_CLI_INITED) {
        TRACE(1, "[%s] ERROR: not inited", __func__);
        dma_polling_cli_unlock();
        return -1;
    }

    memset(&cmd, 0, sizeof(struct dma_polling_cmd));
    cmd.status = DMA_POLLING_STATUS_OPEN;
    ret = dma_polling_send_cmd(&cmd);
    if (ret != 0) {
        dma_polling_cli_unlock();
        return ret;
    }

    g_cli_state = DMA_POLLING_CLI_OPENED;

    dma_polling_cli_unlock();

    return 0;
}

int dma_polling_set_irq_ms(uint32_t irq_ms)
{
    struct dma_polling_cmd cmd;
    int ret;

    if (irq_ms == 0) {
        TRACE(1, "[%s] ERROR: irq_ms is 0", __func__);
        return -1;
    }

    dma_polling_cli_lock();

    if (g_cli_state == DMA_POLLING_CLI_IDLE) {
        TRACE(1, "[%s] ERROR: not inited", __func__);
        dma_polling_cli_unlock();
        return -1;
    }

    /* resend the geometry cached at init: the service side recalculates
     * the frame size from the whole command, a zeroed packet would wipe
     * rate/ch/bytes and the recalculation would fail */
    cmd = g_last_cmd;
    cmd.status = DMA_POLLING_STATUS_SEND;
    cmd.dma_irq_ms = irq_ms;
    cmd.sample_blocks = 0;
    TRACE(2, "[%s] irq_ms:%d", __func__, irq_ms);
    ret = dma_polling_send_cmd(&cmd);
    if (ret == 0) {
        g_last_cmd = cmd;
    }

    dma_polling_cli_unlock();

    return ret;
}

int dma_polling_close(void)
{
    struct dma_polling_cmd cmd;
    int ret;

    TRACE(1, "[%s]", __func__);

    dma_polling_cli_lock();

    if (g_cli_state != DMA_POLLING_CLI_OPENED) {
        /* not opened, or already closed by the other thread: no-op */
        dma_polling_cli_unlock();
        return 0;
    }

    memset(&cmd, 0, sizeof(struct dma_polling_cmd));
    cmd.status = DMA_POLLING_STATUS_CLOSE;
    ret = dma_polling_send_cmd(&cmd);
    if (ret != 0) {
        dma_polling_cli_unlock();
        return ret;
    }

    g_cli_state = DMA_POLLING_CLI_INITED;

    dma_polling_cli_unlock();

    return 0;
}

int dma_polling_deinit(void)
{
    struct dma_polling_cmd cmd;

    TRACE(1, "[%s]", __func__);

    dma_polling_cli_lock();

    if (g_cli_state == DMA_POLLING_CLI_IDLE) {
        /* already deinted by the other thread: no-op */
        dma_polling_cli_unlock();
        return 0;
    }

    if (g_cli_state == DMA_POLLING_CLI_OPENED) {
        /* self-heal: close before deinit if the caller skipped close */
        memset(&cmd, 0, sizeof(struct dma_polling_cmd));
        cmd.status = DMA_POLLING_STATUS_CLOSE;
        dma_polling_send_cmd(&cmd);
    }

    memset(&cmd, 0, sizeof(struct dma_polling_cmd));
    cmd.status = DMA_POLLING_STATUS_DEINIT;
    dma_polling_send_cmd(&cmd);

    remote_core_deinit();

    memset(&g_last_cmd, 0, sizeof(g_last_cmd));
    g_cli_state = DMA_POLLING_CLI_IDLE;

    dma_polling_cli_unlock();

    return 0;
}
