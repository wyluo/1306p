/***************************************************************************
 *
 * Copyright 2015-2019 BES.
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


#ifndef __ANC_FF_IIR_LMS_CFG_H__
#define __ANC_FF_IIR_LMS_CFG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "anc_fir_lms_common.h"
#include "event_detection.h"
#include "ada_ff_iir_cfg.h"
#include "anc_ff_iir_lms_cfg.h"
#include "speech_eq_cfg.h"

#define VIRTUAL_FILTER_LEN (FIR_BLOCK_SIZE)

typedef struct {
    uint32_t debug_en;
    int32_t max_cnt;
    float delta_thresh;
    int32_t period_cnt;

    float step;
    float leaky;

    int32_t mc_max_cnt;
    int32_t mc_period_cnt;

    ADA_FF_IIR_CFG_T iir_cfg;

    FIR_LMS_FILTER_CFG_T  mc_filt_cfg;
    FIR_LMS_FILTER_CFG_T  ff_filt_cfg;
    FIR_LMS_FILTER_CFG_T  fb_filt_cfg;
    EqConfig custom_weighting_cfg;
    EqConfig mc_custom_weighting_cfg;

    float Cp[VIRTUAL_FILTER_LEN];
    float Cs[VIRTUAL_FILTER_LEN];
    float Csop[VIRTUAL_FILTER_LEN];
    int32_t  use_Csop;

    EventDetectionConfig event_cfg;
} ANC_FF_IIR_LMS_CFG_T;

#ifdef __cplusplus
}
#endif

#endif