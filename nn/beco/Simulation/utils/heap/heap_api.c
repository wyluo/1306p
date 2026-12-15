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

#include "heap_api.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/*
 * Host-simulation heap allocator.
 *
 * Together with custom_allocator.h / heap_api.h (under Simulation/utils/heap)
 * this forms the self-contained heap used by the kws_demo test on the host.
 * It replaces utils/heap/heap_api.c + multi_heap.c, which are bound to the
 * chip HAL.
 *
 * First-fit allocator managing a singly-linked list of blocks over the buffer
 * passed to med_heap_init(); allocations split a free block and frees merge
 * adjacent free blocks.
 */

#define SIM_ALLOC_ALIGN 8u

typedef struct sim_blk
{
    uint32_t     size;          /* usable payload bytes of this block */
    int32_t      is_free;
    struct sim_blk *next;
} sim_blk_t;

static sim_blk_t *g_heap = NULL;

static uintptr_t sim_align_up(uintptr_t v, uintptr_t a)
{
    return (v + (a - 1u)) & ~(a - 1u);
}

void med_heap_init(void *begin_addr, size_t size)
{
    uintptr_t base = sim_align_up((uintptr_t)begin_addr, (uintptr_t)SIM_ALLOC_ALIGN);

    g_heap = (sim_blk_t *)base;
    g_heap->size    = (uint32_t)(size - (size_t)(base - (uintptr_t)begin_addr)
                                 - sizeof(sim_blk_t));
    g_heap->is_free = 1;
    g_heap->next    = NULL;
}

void *med_malloc(size_t size)
{
    if (g_heap == NULL || size == 0)
    {
        return NULL;
    }

    size = (size_t)sim_align_up((uintptr_t)size, (uintptr_t)SIM_ALLOC_ALIGN);

    sim_blk_t *cur = g_heap;
    while (cur != NULL)
    {
        if (cur->is_free && cur->size >= size)
        {
            break;
        }
        cur = cur->next;
    }

    if (cur == NULL)
    {
        return NULL;
    }

    /* Split if the leftover is large enough to hold a new header + payload. */
    if (cur->size >= size + sizeof(sim_blk_t))
    {
        sim_blk_t *next = (sim_blk_t *)((uint8_t *)cur + sizeof(*cur) + size);
        next->size    = cur->size - size - (uint32_t)sizeof(*cur);
        next->is_free = 1;
        next->next    = cur->next;

        cur->size = (uint32_t)size;
        cur->next = next;
    }

    cur->is_free = 0;
    return (void *)((uint8_t *)cur + sizeof(*cur));
}

void *med_calloc(size_t nmemb, size_t size)
{
    size_t total = nmemb * size;
    void  *p = med_malloc(total);

    if (p != NULL)
    {
        memset(p, 0, total);
    }
    return p;
}

void med_free(void *p)
{
    if (p == NULL || g_heap == NULL)
    {
        return;
    }

    sim_blk_t *blk = (sim_blk_t *)((uint8_t *)p - sizeof(*blk));
    blk->is_free = 1;

    /* Coalesce any pair of consecutive free blocks. */
    sim_blk_t *cur = g_heap;
    while (cur != NULL)
    {
        if (cur->is_free && cur->next != NULL && cur->next->is_free)
        {
            cur->size += (uint32_t)sizeof(*cur) + cur->next->size;
            cur->next  = cur->next->next;
        }
        else
        {
            cur = cur->next;
        }
    }
}

static custom_allocator sim_allocator = {
    med_malloc,
    med_calloc,
    med_free,
    (int (*)(uint32_t, const char *, ...))0,   /* log - unused on host */
    (int (*)(void))0,                          /* beco_init - unused on host */
    (int (*)(void))0,                          /* beco_exit - unused on host */
};

custom_allocator *default_allocator(void)
{
    return &sim_allocator;
}
