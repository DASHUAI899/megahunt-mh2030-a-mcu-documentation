/**
 * @file    mh2030a_adc.c
 * @brief   Analog-to-Digital Converter (ADC) driver implementation for MH2030A series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#include "mh2030a_adc.h"
#include "mh2030a_rcc.h"

#define ADC_CAL_TIMEOUT (0x00010000UL)

void adc_deinit(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if (adc == ADC1) {
        rcc_apb2_reset_enable(RCC_APB2_ADC1);
        rcc_apb2_reset_disable(RCC_APB2_ADC1);
    }
}

void adc_cfg_default(adc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->resolution = ADC_RES_12BIT;
    cfg->continuous = false;
    cfg->trig_edge  = ADC_TRIG_EDGE_NONE;
    cfg->trig_src   = 0U;
    cfg->align      = ADC_ALIGN_RIGHT;
    cfg->scan_dir   = ADC_SCAN_UPWARD;
}

void adc_init(adc_reg_t *adc, const adc_cfg_t *cfg)
{
    uint32_t cfgr1 = 0UL;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(cfg != NULL);

    if ((adc == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(ADC_RES_VALID(cfg->resolution));
    MH_ASSERT(ADC_TRIG_EDGE_VALID(cfg->trig_edge));
    MH_ASSERT(ADC_TRIG_SRC_VALID(cfg->trig_src));
    MH_ASSERT(ADC_ALIGN_VALID(cfg->align));
    MH_ASSERT(ADC_SCAN_DIR_VALID(cfg->scan_dir));

    cfgr1 |= MH_FIELD_PREP(ADC_CFGR1_RES_MASK, ADC_CFGR1_RES_POS, cfg->resolution);
    if (cfg->continuous) {
        cfgr1 |= ADC_CFGR1_CONT_MASK;
    }
    cfgr1 |= MH_FIELD_PREP(ADC_CFGR1_EXTEN_MASK, ADC_CFGR1_EXTEN_POS, cfg->trig_edge);
    cfgr1 |= MH_FIELD_PREP(ADC_CFGR1_EXTSEL_MASK, ADC_CFGR1_EXTSEL_POS, cfg->trig_src);
    if (cfg->align == ADC_ALIGN_LEFT) {
        cfgr1 |= ADC_CFGR1_ALIGN_MASK;
    }
    if (cfg->scan_dir == ADC_SCAN_BACKWARD) {
        cfgr1 |= ADC_CFGR1_SCANDIR_MASK;
    }

    MH_REG_MOD(adc->cfgr1,
               ADC_CFGR1_RES_MASK | ADC_CFGR1_CONT_MASK | ADC_CFGR1_EXTEN_MASK |
                   ADC_CFGR1_EXTSEL_MASK | ADC_CFGR1_ALIGN_MASK | ADC_CFGR1_SCANDIR_MASK,
               cfgr1);
}

void adc_clock_mode_set(adc_reg_t *adc, adc_clk_mode_t mode)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_CLK_MODE_VALID(mode));

    MH_REG_MOD(adc->cfgr2, ADC_CFGR2_CKMODE_MASK,
               MH_FIELD_PREP(ADC_CFGR2_CKMODE_MASK, ADC_CFGR2_CKMODE_POS, mode));
}

void adc_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr |= ADC_CR_ADEN_MASK;
}

void adc_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr |= ADC_CR_ADDIS_MASK;
}

uint32_t adc_calibrate(adc_reg_t *adc)
{
    uint32_t factor = 0U;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    (void)adc_calibrate_checked(adc, &factor);
    return factor;
}

mh_status_t adc_calibrate_checked(adc_reg_t *adc, uint32_t *factor)
{
    uint32_t remaining = ADC_CAL_TIMEOUT;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(factor != NULL);
    if (!ADC_INSTANCE_VALID(adc) || (factor == NULL)) {
        return MH_ERR_PARAM;
    }
    if (adc_control_state_get(adc, ADC_CTRL_ALL)) {
        return MH_ERR_BUSY;
    }

    adc->cr |= ADC_CR_ADCAL_MASK;
    while ((adc->cr & ADC_CR_ADCAL_MASK) != 0U) {
        if (remaining == 0U) {
            return MH_ERR_TIMEOUT;
        }
        remaining--;
    }
    *factor = adc->dr;
    return MH_OK;
}

bool adc_control_state_get(const adc_reg_t *adc, adc_control_mask_t mask)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_CONTROL_MASK_VALID(mask));
    return (adc->cr & mask) != 0U;
}

mh_status_t adc_dma_mode_set(adc_reg_t *adc, adc_dma_mode_t mode)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_DMA_MODE_VALID(mode));
    if (!ADC_INSTANCE_VALID(adc) || !ADC_DMA_MODE_VALID(mode)) {
        return MH_ERR_PARAM;
    }
    if (adc_control_state_get(adc, ADC_CTRL_CONVERSION_ACTIVE)) {
        return MH_ERR_BUSY;
    }
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_DMACFG_MASK,
               (mode == ADC_DMA_CIRCULAR) ? ADC_CFGR1_DMACFG_MASK : 0U);
    return MH_OK;
}

void adc_channel_config(adc_reg_t *adc, adc_ch_mask_t channels, adc_sample_time_t sample_time)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_SAMPLE_TIME_VALID(sample_time));

    adc->chselr |= channels;
    adc->smpr    = (uint32_t)sample_time;
}

void adc_channel_clear(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->chselr = 0UL;
}

void adc_start(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr |= ADC_CR_ADSTART_MASK;
}

void adc_stop(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr |= ADC_CR_ADSTP_MASK;
}

uint16_t adc_data_get(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (uint16_t)adc->dr;
}

void adc_dma_enable(adc_reg_t *adc, bool circular)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if (circular) {
        adc->cfgr1 |= (ADC_CFGR1_DMAEN_MASK | ADC_CFGR1_DMACFG_MASK);
    } else {
        adc->cfgr1 = (adc->cfgr1 & ~ADC_CFGR1_DMACFG_MASK) | ADC_CFGR1_DMAEN_MASK;
    }
}

void adc_dma_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cfgr1 &= ~ADC_CFGR1_DMAEN_MASK;
}

void adc_vrefint_enable(void)
{
    ADC_COMMON->ccr |= ADC_CCR_VREFEN_MASK;
}

void adc_vrefint_disable(void)
{
    ADC_COMMON->ccr &= ~ADC_CCR_VREFEN_MASK;
}

void adc_tempsensor_enable(void)
{
    ADC_COMMON->ccr |= ADC_CCR_TSEN_MASK;
}

void adc_tempsensor_disable(void)
{
    ADC_COMMON->ccr &= ~ADC_CCR_TSEN_MASK;
}

void adc_it_enable(adc_reg_t *adc, adc_it_mask_t it_mask)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->ier |= it_mask;
}

void adc_it_disable(adc_reg_t *adc, adc_it_mask_t it_mask)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->ier &= ~it_mask;
}

bool adc_flag_get(const adc_reg_t *adc, adc_flag_mask_t flag)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return ((adc->isr & flag) != 0UL);
}

void adc_flag_clear(adc_reg_t *adc, adc_flag_mask_t flags)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->isr = flags;
}

bool adc_it_flag_get(const adc_reg_t *adc, adc_it_mask_t it_flag)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (((adc->isr & it_flag) != 0UL) && ((adc->ier & it_flag) != 0UL));
}

void adc_it_flag_clear(adc_reg_t *adc, adc_it_mask_t it_flags)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->isr = it_flags;
}

void adc_continuous_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_CONT_MASK,
               enable ? ADC_CFGR1_CONT_MASK : 0U);
}

void adc_auto_power_off_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_AUTOFF_MASK,
               enable ? ADC_CFGR1_AUTOFF_MASK : 0U);
}

void adc_wait_mode_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_WAIT_MASK,
               enable ? ADC_CFGR1_WAIT_MASK : 0U);
}

void adc_discontinuous_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_DISCEN_MASK,
               enable ? ADC_CFGR1_DISCEN_MASK : 0U);
}

void adc_overrun_overwrite_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_OVRMOD_MASK,
               enable ? ADC_CFGR1_OVRMOD_MASK : 0U);
}

void adc_watchdog_enable_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_AWDEN_MASK,
               enable ? ADC_CFGR1_AWDEN_MASK : 0U);
}

void adc_watchdog_single_channel_set(adc_reg_t *adc, bool enable)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_AWDSGL_MASK,
               enable ? ADC_CFGR1_AWDSGL_MASK : 0U);
}

void adc_vbat_set(bool enable)
{
    MH_REG_MOD(ADC_COMMON->ccr, ADC_CCR_VBATEN_MASK, enable ? ADC_CCR_VBATEN_MASK : 0U);
}

void adc_watchdog_channel_set(adc_reg_t *adc, uint8_t channel)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_WATCHDOG_CHANNEL_VALID(channel));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    MH_REG_MOD(adc->cfgr1, ADC_CFGR1_AWDCH_MASK,
               MH_FIELD_PREP(ADC_CFGR1_AWDCH_MASK, ADC_CFGR1_AWDCH_POS, channel));
}

void adc_watchdog_thresholds_set(adc_reg_t *adc, uint16_t low, uint16_t high)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_WATCHDOG_THRESHOLDS_VALID(low, high));
    MH_ASSERT((adc->cr & ADC_CR_ADSTART_MASK) == 0U);
    adc->tr = MH_FIELD_PREP(ADC_TR_LT_MASK, ADC_TR_LT_POS, low) |
              MH_FIELD_PREP(ADC_TR_HT_MASK, ADC_TR_HT_POS, high);
}
