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
#include "awe_user.h"
#include "cmsis.h"
#include <stdint.h>

uint32_t aweuser_getCycleCount(void)
{
    return DWT->CYCCNT;
}

uint32_t aweuser_getElapsedCycles(uint32_t start, uint32_t end)
{
    return end - start;
}

void aweuser_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void awe_pltGPIOSetPinDir(uint32_t pin, uint32_t dir)
{
    (void)pin;
    (void)dir;
}

void awe_pltGPIOSetPin(uint32_t pin, uint32_t value)
{
    (void)pin;
    (void)value;
}

uint32_t awe_pltGPIOGetPin(uint32_t pin)
{
    (void)pin;
    return 0;
}
