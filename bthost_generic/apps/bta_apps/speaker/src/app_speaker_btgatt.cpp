/***************************************************************************
 *
 * Copyright 2015-2025 BES.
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

#include "app_speaker_btgatt.h"

#if defined(__GATT_OVER_BR_EDR__)

#include <stdint.h>
#include <string.h>

#include "cmsis_os2.h"
#include "hal_trace.h"

#include "bt_base_types.h"
#include "bta_gatt_api.h"
#include "besbt.h"

#ifndef TRACE
#define TRACE(attr, str, ...)               TR_INFO(attr, str, ##__VA_ARGS__)
#endif

#define APP_SPEAKER_BTGATT_RETRY_DELAY_MS      (1000)
#define APP_SPEAKER_BTGATT_RETRY_MAX           (2)

typedef struct
{
    osTimerId_t timer;
    bt_bdaddr_t addr;
    uint32_t generation;
    uint8_t retry_count;
    bool pending;
    bool retry_blocked;
    bool valid;
} app_speaker_btgatt_retry_ctx_t;

static app_speaker_btgatt_retry_ctx_t g_speaker_btgatt_retry_ctx[BT_DEVICE_NUM];
static uint32_t g_speaker_btgatt_retry_generation;

static void app_speaker_btgatt_client_retry_create_bearer_handler(void *argument);
static void app_speaker_btgatt_client_create_bearer_in_bt_thread(uint32_t ctx_index, uint32_t generation);

static bool app_speaker_btgatt_addr_equal(const bt_bdaddr_t *a, const bt_bdaddr_t *b)
{
    return (a != NULL && b != NULL && memcmp(a->address, b->address, sizeof(a->address)) == 0);
}

static app_speaker_btgatt_retry_ctx_t *app_speaker_btgatt_client_get_retry_ctx(const bt_bdaddr_t *addr, bool alloc)
{
    app_speaker_btgatt_retry_ctx_t *free_ctx = NULL;

    if (addr == NULL)
    {
        return NULL;
    }

    for (uint8_t i = 0; i < BT_DEVICE_NUM; i++)
    {
        app_speaker_btgatt_retry_ctx_t *ctx = &g_speaker_btgatt_retry_ctx[i];

        if (ctx->valid && app_speaker_btgatt_addr_equal(&ctx->addr, addr))
        {
            return ctx;
        }

        if (free_ctx == NULL && !ctx->valid)
        {
            free_ctx = ctx;
        }
    }

    if (!alloc || free_ctx == NULL)
    {
        return NULL;
    }

    free_ctx->addr = *addr;
    free_ctx->generation = ++g_speaker_btgatt_retry_generation;
    free_ctx->retry_count = 0;
    free_ctx->pending = false;
    free_ctx->retry_blocked = false;
    free_ctx->valid = true;

    return free_ctx;
}

static void app_speaker_btgatt_client_clear_retry_ctx(app_speaker_btgatt_retry_ctx_t *ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    if (ctx->timer != NULL && osTimerIsRunning(ctx->timer))
    {
        osTimerStop(ctx->timer);
    }

    ctx->retry_count = 0;
    ctx->pending = false;
    ctx->retry_blocked = false;
    memset(&ctx->addr, 0, sizeof(ctx->addr));
    ctx->valid = false;
}

void app_speaker_btgatt_client_clear_all_retry_ctx(void)
{
    for (uint8_t i = 0; i < BT_DEVICE_NUM; i++)
    {
        app_speaker_btgatt_client_clear_retry_ctx(&g_speaker_btgatt_retry_ctx[i]);
    }
}

void app_speaker_btgatt_client_clear_retry_ctx_by_addr(const bt_bdaddr_t *addr)
{
    app_speaker_btgatt_retry_ctx_t *ctx = app_speaker_btgatt_client_get_retry_ctx(addr, false);

    if (ctx != NULL)
    {
        TRACE(0, "speaker: btgatt clear retry count %d pending %d", ctx->retry_count, ctx->pending);
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
    }
}

static void app_speaker_btgatt_client_schedule_retry_create_bearer(const bt_bdaddr_t *addr)
{
    app_speaker_btgatt_retry_ctx_t *ctx = app_speaker_btgatt_client_get_retry_ctx(addr, false);

    if (ctx == NULL)
    {
        TRACE(0, "speaker: btgatt retry no ctx");
        return;
    }

    if (ctx->pending)
    {
        TRACE(0, "speaker: btgatt retry skip pending count %d", ctx->retry_count);
        return;
    }

    if (ctx->retry_blocked)
    {
        TRACE(0, "speaker: btgatt retry blocked count %d", ctx->retry_count);
        return;
    }

    if (ctx->timer != NULL && osTimerIsRunning(ctx->timer))
    {
        TRACE(0, "speaker: btgatt retry skip active count %d", ctx->retry_count);
        return;
    }

    if (ctx->timer == NULL)
    {
        ctx->timer = osTimerNew(app_speaker_btgatt_client_retry_create_bearer_handler, osTimerOnce, ctx, NULL);
    }

    if (ctx->timer == NULL)
    {
        TRACE(0, "speaker: btgatt retry timer create failed");
        ctx->retry_blocked = true;
        return;
    }

    osStatus_t status = osTimerStart(ctx->timer, APP_SPEAKER_BTGATT_RETRY_DELAY_MS);
    if (status != osOK)
    {
        TRACE(0, "speaker: btgatt retry timer start failed %d", status);
        ctx->retry_blocked = true;
        return;
    }
}

static void app_speaker_btgatt_client_bearer_state_changed(
    const bt_bdaddr_t *addr, bool is_connected, uint8_t reason)
{
    app_speaker_btgatt_retry_ctx_t *ctx = app_speaker_btgatt_client_get_retry_ctx(addr, false);

    TRACE(0, "speaker: btgatt bearer state connected %d reason %d pending %d",
        is_connected, reason, ctx != NULL && ctx->pending);

    if (ctx == NULL)
    {
        return;
    }

    if (is_connected)
    {
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    if (!ctx->pending)
    {
        return;
    }

    ctx->pending = false;
    app_speaker_btgatt_client_schedule_retry_create_bearer(addr);
}

void app_speaker_btgatt_client_create_bearer(const bt_bdaddr_t *addr, bool schedule_retry, const char *trigger)
{
    if (addr == NULL)
    {
        return;
    }

    bool enabled = bta_gatt_over_bredr_is_enabled();
    bool connected = enabled ? bta_gatt_over_bredr_is_connected(addr) : false;
    app_speaker_btgatt_retry_ctx_t *ctx = app_speaker_btgatt_client_get_retry_ctx(addr, false);
    bool pending = (ctx != NULL && ctx->pending);
    bool timer_running = (ctx != NULL && ctx->timer != NULL && osTimerIsRunning(ctx->timer));
    const char *event = (trigger != NULL) ? trigger : "unknown";

    TRACE(0, "speaker: btgatt %s enabled %d connected %d pending %d timer %d",
        event, enabled, connected, pending, timer_running);

    if (!enabled)
    {
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    if (connected)
    {
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    if (ctx != NULL && ctx->retry_blocked)
    {
        TRACE(0, "speaker: btgatt retry blocked event %s count %d", event, ctx->retry_count);
        return;
    }

    if (pending || timer_running)
    {
        return;
    }

    if (schedule_retry && ctx == NULL)
    {
        ctx = app_speaker_btgatt_client_get_retry_ctx(addr, true);
        if (ctx == NULL)
        {
            TRACE(0, "speaker: btgatt %s no retry ctx", event);
            return;
        }
    }

    if (schedule_retry)
    {
        ctx->pending = true;
    }

    int ret = bta_gatt_over_bredr_connect(addr);
    TRACE(0, "speaker: btgatt %s connect ret %d", event, ret);

    if (!schedule_retry)
    {
        return;
    }

    if (ctx == NULL)
    {
        TRACE(0, "speaker: btgatt %s missing retry ctx", event);
        return;
    }

    if (ret == 0)
    {
        if (bta_gatt_over_bredr_is_connected(addr))
        {
            app_speaker_btgatt_client_clear_retry_ctx(ctx);
        }
        return;
    }

    ctx->pending = false;
    if (ctx->retry_count >= APP_SPEAKER_BTGATT_RETRY_MAX)
    {
        TRACE(0, "speaker: btgatt retry exhausted count %d ret %d", ctx->retry_count, ret);
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    app_speaker_btgatt_client_schedule_retry_create_bearer(addr);
}

static void app_speaker_btgatt_client_create_bearer_in_bt_thread(uint32_t ctx_index, uint32_t generation)
{
    if (ctx_index >= BT_DEVICE_NUM)
    {
        return;
    }

    app_speaker_btgatt_retry_ctx_t *ctx = &g_speaker_btgatt_retry_ctx[ctx_index];

    if (!ctx->valid || ctx->generation != generation)
    {
        return;
    }

    if (!bta_gatt_over_bredr_is_enabled() || bta_gatt_over_bredr_is_connected(&ctx->addr))
    {
        TRACE(0, "speaker: btgatt retry done count %d", ctx->retry_count);
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    if (ctx->pending)
    {
        TRACE(0, "speaker: btgatt retry wait pending count %d", ctx->retry_count);
        return;
    }

    if (ctx->retry_blocked)
    {
        TRACE(0, "speaker: btgatt retry blocked count %d", ctx->retry_count);
        return;
    }

    if (ctx->retry_count >= APP_SPEAKER_BTGATT_RETRY_MAX)
    {
        TRACE(0, "speaker: btgatt retry exhausted count %d", ctx->retry_count);
        app_speaker_btgatt_client_clear_retry_ctx(ctx);
        return;
    }

    ctx->retry_count++;
    app_speaker_btgatt_client_create_bearer(&ctx->addr, true, "retry");
}

static void app_speaker_btgatt_client_retry_create_bearer_handler(void *argument)
{
    app_speaker_btgatt_retry_ctx_t *ctx = (app_speaker_btgatt_retry_ctx_t *)argument;

    if (ctx == NULL)
    {
        return;
    }

    uint32_t ctx_index = (uint32_t)(ctx - g_speaker_btgatt_retry_ctx);
    int ret = app_bt_start_custom_function_in_bt_thread(ctx_index, ctx->generation,
        (uint32_t)(uintptr_t)app_speaker_btgatt_client_create_bearer_in_bt_thread);
    if (ret != 0)
    {
        TRACE(0, "speaker: btgatt retry post failed %d", ret);
    }
}

void app_speaker_btgatt_client_init(void)
{
    bta_gatt_over_bredr_register_state_cb(app_speaker_btgatt_client_bearer_state_changed);
}

#endif
