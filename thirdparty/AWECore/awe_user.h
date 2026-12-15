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
#ifndef AWE_USER_H
#define AWE_USER_H

#include <stdint.h>

uint32_t aweuser_getCycleCount(void);
uint32_t aweuser_getElapsedCycles(uint32_t start, uint32_t end);
void aweuser_init(void);

#endif
