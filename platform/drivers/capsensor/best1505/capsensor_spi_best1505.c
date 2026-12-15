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
#ifdef CAPSENSOR_ENABLE

#include "hal_trace.h"
#include "hal_timer.h"
#include "tgt_hardware_capsensor.h"
#include "capsensor_spi_best1505.h"
#include "reg_capsensor_best1505.h"
#include "capsensor_driver.h"
#include "pmu.h"
#include "analog.h"
#ifdef RTOS
#include "cmsis_os.h"
#endif

#define CAP_APPL_SAMP_FS_TO_REG_COEF        33
#define SDM_VAL_FULL_SCALE                  19117945.0f
#define SDM_PF_FULL_SCALE                   10.0f
#define CAP_MAX_CHAN_NUM                    8
#define CAP_APPL_TRACE_RAW_DATA             0

#define cap_reg_read(reg, val)              hal_analogif_reg_read(CAP_REG(reg), val)
#define cap_reg_write(reg, val)             hal_analogif_reg_write(CAP_REG(reg), val)

enum CAP_IRQ_MODE_T {
    CAP_IRQ_MODE_FP,
    CAP_IRQ_MODE_PRESS,

    CAP_IRQ_MODE_QTY,
};

static bool baseline_dr_flag = false;

static void capsensor_fp_mode_int(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_88, &value);
    value &= ~(FP_MODE_RD_INT_MASK);
    cap_reg_write(CAP_REG_88, value);

    cap_reg_read(CAP_REG_87, &value);
    value |= FP_MODE_RD_INT_RAW_EN_REG;
    cap_reg_write(CAP_REG_87, value);
}

static void capsensor_fifo_num_and_capture_config(uint8_t chan_num_m1, uint8_t cap_conversion_num, uint16_t cap_samp_fs)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_80, &value);
    value |= FIFO_DATA_SDM_ONLY;
    value &= ~(FIFO_TAG_EN);
    cap_reg_write(CAP_REG_80, value);

    cap_reg_read(CAP_REG_02, &value);
    value |= CDC_RSTB;
    value = SET_BITFIELD(value, ACTIVE_CH_NUM, chan_num_m1);
    cap_reg_write(CAP_REG_02, value);

    cap_reg_read(CAP_REG_3E, &value);
    value = SET_BITFIELD(value, FIFO_DATA_NUM_TH, (chan_num_m1 + 1) * cap_conversion_num);
    cap_reg_write(CAP_REG_3E, value);

    cap_reg_read(CAP_REG_3C, &value);
    value = SET_BITFIELD(value, LP_SLEEP_TIME, (cap_samp_fs * CAP_APPL_SAMP_FS_TO_REG_COEF));
    cap_reg_write(CAP_REG_3C, value);
}

static void capsensor_ch_map_config(uint8_t chan_num_m1, uint16_t cap_ch_map)
{
    uint16_t value = 0;
    uint16_t ch_map[CAP_MAX_CHAN_NUM] = {0};

    ASSERT(chan_num_m1 < CAP_MAX_CHAN_NUM, "[%s] invalid chan_num_m1, chan_num_m1 = %d", __func__, chan_num_m1);

    for (uint8_t i = 0, j = 0; i < CAP_MAX_CHAN_NUM; i++) {
        if (cap_ch_map & (1 << i)) {
            ch_map[j++] = i;
            if (j >= (chan_num_m1 + 1)) {
                break;
            }
        }
    }

    cap_reg_read(CAP_REG_55, &value);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_0, ch_map[0]);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_1, ch_map[1]);
    cap_reg_write(CAP_REG_55, value);

    cap_reg_read(CAP_REG_56, &value);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_2, ch_map[2]);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_3, ch_map[3]);
    cap_reg_write(CAP_REG_56, value);

    cap_reg_read(CAP_REG_57, &value);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_4, ch_map[4]);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_5, ch_map[5]);
    cap_reg_write(CAP_REG_57, value);

    cap_reg_read(CAP_REG_58, &value);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_6, ch_map[6]);
    value = SET_BITFIELD(value, CH_CONFIG_IDX_7, ch_map[7]);
    cap_reg_write(CAP_REG_58, value);
}

static void capsensor_down_sel_and_cin_config(void)
{
    uint16_t value = 0;

    for (int i = 0; i < CAP_MAX_CHAN_NUM; i++) {
        cap_reg_read(CAP_REG_0C + i, &value);
        value |= CDC_COMP_1K_EN_CH0_REG;
        value = SET_BITFIELD(value, CDC_SDM_OP_CIN1_CH0_REG, 0x5);
        cap_reg_write(CAP_REG_0C + i, value);
    }
}

static void capsensor_fir_filter_and_sample_point_config(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_66, &value);
    value = SET_BITFIELD(value, REG_COI_FILTE_DELAY, 0x19);
    value |= (REG_CDC_PU_LDO_DR | REG_CDC_PU_LDO | REG_CDC_PU_VREFBUF_DR |
              REG_CDC_PU_VREFBUF | REG_FILTE_COI_MODE | REG_CDC_PU_VCMBUF_DR |
              REG_CDC_PU_VCMBUF | REG_CDC_CAPLESS_MODE);
    cap_reg_write(CAP_REG_66, value);

    cap_reg_read(CAP_REG_67, &value);
    value = SET_BITFIELD(value, REG_COI_FILTE_OSR, 0xFF);
    cap_reg_write(CAP_REG_67, value);

    cap_reg_read(CAP_REG_04, &value);
    value = SET_BITFIELD(value, CH_IDX_0_SAMPLE_POINT, 0x1);
    value = SET_BITFIELD(value, CH_IDX_1_SAMPLE_POINT, 0x1);
    cap_reg_write(CAP_REG_04, value);

    cap_reg_read(CAP_REG_05, &value);
    value = SET_BITFIELD(value, CH_IDX_2_SAMPLE_POINT, 0x1);
    value = SET_BITFIELD(value, CH_IDX_3_SAMPLE_POINT, 0x1);
    cap_reg_write(CAP_REG_05, value);

    cap_reg_read(CAP_REG_06, &value);
    value = SET_BITFIELD(value, CH_IDX_4_SAMPLE_POINT, 0x1);
    value = SET_BITFIELD(value, CH_IDX_5_SAMPLE_POINT, 0x1);
    cap_reg_write(CAP_REG_06, value);

    cap_reg_read(CAP_REG_07, &value);
    value = SET_BITFIELD(value, CH_IDX_6_SAMPLE_POINT, 0x1);
    value = SET_BITFIELD(value, CH_IDX_7_SAMPLE_POINT, 0x1);
    cap_reg_write(CAP_REG_07, value);

    cap_reg_read(CAP_REG_7F, &value);
    value = SET_BITFIELD(value, CH_SAMPLE_START, 0x0);
    cap_reg_write(CAP_REG_7F, value);
}

void capsensor_setup_cfg(struct CAPSENSOR_CFG_T *cap_cfg)
{
    uint16_t value = 0;
    uint8_t idle_chan = 0;

    hal_cmu_pu_rc_enable(HAL_CMU_PU_RC_USER_CAPSENSOR);
    osDelay(1);

    baseline_dr_flag = false;

    cap_reg_read(CAP_REG_84, &value);
    value = SET_BITFIELD(value, REG_CDC_VREFBUF_DRV, 0x2);
    value &= ~PU_OSC_CAP_SENSOR_DR;
    cap_reg_write(CAP_REG_84, value);

    capsensor_fp_mode_int();
    capsensor_fifo_num_and_capture_config(cap_cfg->ch_num, cap_cfg->conversion_num, cap_cfg->samp_fs);
    capsensor_ch_map_config(cap_cfg->ch_num, cap_cfg->ch_map);
    capsensor_down_sel_and_cin_config();
    capsensor_fir_filter_and_sample_point_config();

    cap_reg_read(CAP_REG_03, &value);
    value = SET_BITFIELD(value, CDC_SDM_OP_CO1, 0x3);
    value |= CDC_CHOP_RSTN_SEL | PDAC_MODE_REG | PDAC_MODE_DR;
    cap_reg_write(CAP_REG_03, value);

    cap_reg_read(CAP_REG_8B, &value);
    for (uint8_t i = 0; i < CAP_MAX_CHAN_NUM; i++) {
        if (cap_cfg->ch_map & (1 << i)) {
            idle_chan |= (1 << i);
        }
    }
    value = SET_BITFIELD(value, CDC_PD_IDLE_CHAN, idle_chan);
    cap_reg_write(CAP_REG_8B, value);

    cap_reg_read(CAP_REG_85, &value);
    value = SET_BITFIELD(value, CLK_SETTLE_TIME, 0xC);
    cap_reg_write(CAP_REG_85, value);
    osDelay(1);

    cap_reg_read(CAP_REG_01, &value);
    value |= FSM_EN;
    cap_reg_write(CAP_REG_01, value);
    osDelay(1);

    cap_reg_read(CAP_REG_66, &value);
    value &= ~REG_CDC_PU_LDO_DR;
    value &= ~REG_CDC_PU_VCMBUF_DR;
    cap_reg_write(CAP_REG_66, value);

    hal_cmu_pu_rc_disable(HAL_CMU_PU_RC_USER_CAPSENSOR);
}

static void capsensor_get_sample(struct capsensor_sample_data *sample, int i, int num)
{
    uint32_t sdm_low;
    uint32_t sdm_high;
    uint16_t value = 0;

    ASSERT(i < num, "[%s] invalid index: i=%d num=%d", __func__, i, num);

    cap_reg_read(CAP_REG_63, &value); /* Dummy read to advance FIFO */

    cap_reg_read(CAP_REG_43, &value);
    sample[i].ch = (value >> 10) & 0xF;
    sdm_high = value & 0x3FF;

    cap_reg_read(CAP_REG_44, &value);
    sdm_low = (value);
    sample[i].sdm = (sdm_high << 16) | sdm_low;
}

static void capsensor_stop_hw_wr_start_sw_rd(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_54, &value);
    value |= FIFO_CLK_DR | FIFO_RD_DIRECTION_REG;
    value &= ~FIFO_RD_CLK_DR;
    cap_reg_write(CAP_REG_54, value);
}

static void capsensor_stop_sw_rd_start_hw_wr(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_54, &value);
    value &= ~(FIFO_CLK_DR | FIFO_RD_START_REG);
    cap_reg_write(CAP_REG_54, value);
}

static void capsensor_select_sort_sample_data(struct capsensor_sample_data *sample, int chnum)
{
    struct capsensor_sample_data temp;

    for (int i = 0; i < chnum - 1; i++) {
        for (int j = i + 1; j < chnum; j++) {
            if (sample[j].ch < sample[i].ch) {
                temp = sample[i];
                sample[i] = sample[j];
                sample[j] = temp;
            }
        }
    }
}

#if (CAP_APPL_TRACE_RAW_DATA)
static void capsensor_count_sdm_value(struct capsensor_sample_data *sample_value)
{
    float sdm_value = ((sample_value->sdm) / (SDM_VAL_FULL_SCALE) * SDM_PF_FULL_SCALE);
    sample_value->sdm_int = (int)sdm_value;
    sample_value->sdm_float = (int)((sdm_value - (float)(sample_value->sdm_int)) * 1000000);
}

POSSIBLY_UNUSED static void capsensor_calculate_sample_data(struct capsensor_sample_data *sample, uint8_t cap_num)
{
    for (int data = 0; data < cap_num; data++) {
        capsensor_count_sdm_value(&sample[data]);
    }
}
#endif

static enum CAP_IRQ_MODE_T capsensor_irq_type_judge(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_88, &value);
    if ((value & (FP_MODE_RD_INT)) == (FP_MODE_RD_INT)) {
        value |= FP_MODE_RD_INT_CLR_REG;
        cap_reg_write(CAP_REG_88, value);
        return CAP_IRQ_MODE_FP;
    } else if ((value & (PRESS_INT)) == (PRESS_INT)) {
        return CAP_IRQ_MODE_PRESS;
    } else {
        return CAP_IRQ_MODE_QTY;
    }
}

static void capsensor_fifo_reset(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_91, &value);
    value &= ~RESETN_FIFO_REG;
    cap_reg_write(CAP_REG_91, value);
    value |= RESETN_FIFO_REG;
    cap_reg_write(CAP_REG_91, value);
}

static void capsensor_baseline_dr_from_reg(uint8_t chan_num)
{
    uint16_t value;
    uint16_t baseline_val;

    ASSERT(chan_num <= CAP_MAX_CHAN_NUM, "[%s] invalid chan_num, chan_num = %d", __func__, chan_num);

    for (uint8_t i = 0; i < chan_num; i++) {
        cap_reg_read(CAP_REG_0C + i, &value);

        if (value & CDC_BASELINE_P_BIT_IN_CH0_DR) {
            baseline_val = GET_BITFIELD(value, CDC_BASELINE_P_OUT_CH0_REG);
            TRACE(0, "[%s] baseline[%d] already dr:0x%x",  __func__, i, baseline_val);
        } else {
            cap_reg_read(CAP_REG_14 + i, &value);
            baseline_val = GET_BITFIELD(value, CDC_BASELINE_P_OUT_CH0_R);

            cap_reg_read(CAP_REG_0C + i, &value);
            value |= CDC_BASELINE_P_BIT_IN_CH0_DR;
            value = SET_BITFIELD(value, CDC_BASELINE_P_OUT_CH0_REG, baseline_val);
            cap_reg_write(CAP_REG_0C + i, value);

            TRACE(0, "[%s] baseline[%d] dr success:0x%x", __func__, i, baseline_val);
        }
    }
}

static void capsensor_pu_rc_dr(bool en)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_84, &value);
    if (en) {
        value |= PU_OSC_CAP_SENSOR_DR | PU_OSC_CAP_SENSOR_REG;
    } else {
        value &= ~PU_OSC_CAP_SENSOR_DR;
    }
    cap_reg_write(CAP_REG_84, value);
}

int capsensor_get_raw_data(struct capsensor_sample_data *sample, int num)
{
    int cap_irq_mode = 0;

    ASSERT(sample, "%s: sample is NULL", __func__);
    ASSERT(num > 0 && num <= CAP_MAX_CHAN_NUM, "%s: invalid num=%d", __func__, num);

    capsensor_pu_rc_dr(true);
    cap_irq_mode = capsensor_irq_type_judge();

    switch (cap_irq_mode) {
    case CAP_IRQ_MODE_FP:
        capsensor_stop_hw_wr_start_sw_rd();
        for (int i = 0; i < num; i++) {
            capsensor_get_sample(sample, i, num);
        }
        capsensor_fifo_reset();
        capsensor_stop_sw_rd_start_hw_wr();

        capsensor_select_sort_sample_data(sample, num);
        if (baseline_dr_flag == false) {
            capsensor_baseline_dr_from_reg(num);
            baseline_dr_flag = true;
        }
#if (CAP_APPL_TRACE_RAW_DATA)
        capsensor_calculate_sample_data(sample, num);

        for (int k = 0; k < num; k++) {
            TRACE(0, "cap_data:%d\t%x\t%d.%06d",
                     sample[k].ch, sample[k].sdm, sample[k].sdm_int, sample[k].sdm_float);
        }
        TRACE(0, "\n");
#endif
        break;

    case CAP_IRQ_MODE_PRESS:
        break;

    default:
        break;
    }
    capsensor_pu_rc_dr(false);

    return 0;
}

void capsensor_fp_mode_set_mask(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_88, &value);
    value |= FP_MODE_RD_INT_MASK;
    cap_reg_write(CAP_REG_88, value);
}

void capsensor_fp_mode_clr_mask(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_88, &value);
    value &= ~FP_MODE_RD_INT_MASK;
    cap_reg_write(CAP_REG_88, value);
}

void capsensor_fp_mode_clear_irq(void)
{
    uint16_t value = 0;

    cap_reg_read(CAP_REG_88, &value);
    value |= FP_MODE_RD_INT_CLR_REG;
    cap_reg_write(CAP_REG_88, value);
}

#endif /*CAPSENSOR_ENABLE*/
