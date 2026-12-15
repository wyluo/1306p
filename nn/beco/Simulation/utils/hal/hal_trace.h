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

#include "stdio.h"
#define TRACE(level, fmt, ...) printf("<%d> " fmt "\n", level, ##__VA_ARGS__)
#define TRACE_FLUSH()

#define ASSERT(cond, str, ...) do { if (!(cond)) { TRACE(1, str, ##__VA_ARGS__); while(1); } } while(0)
