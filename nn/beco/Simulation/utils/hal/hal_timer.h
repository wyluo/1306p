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

#pragma once

#include "hal_sysfreq.h"

#define FAST_TICKS_TO_US(t)         t

#define hal_fast_sys_timer_get()    (0)
#define hal_sys_timer_calc_cpu_freq(a,b) (HAL_CMU_FREQ_52M)
#define hal_sys_timer_delay(t)
