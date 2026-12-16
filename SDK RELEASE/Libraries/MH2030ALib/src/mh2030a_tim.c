/**
 * @file    mh2030a_tim.c
 * @brief   General-purpose and advanced Timer (TIM) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_tim.h"
#include "mh2030a_rcc.h"

#define TIM_DEFAULT_PERIOD    (0xFFFFUL)
#define TIM_CMS_CENTER_DOWN   (1U)
#define TIM_CMS_CENTER_UP     (2U)
#define TIM_CMS_CENTER_UPDOWN (3U)

void tim_deinit(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));

    if (tim == TIM1) {
        rcc_apb2_reset_enable(RCC_APB2_TIM1);
        rcc_apb2_reset_disable(RCC_APB2_TIM1);
    } else if (tim == TIM2) {
        rcc_apb1_reset_enable(RCC_APB1_TIM2);
        rcc_apb1_reset_disable(RCC_APB1_TIM2);
    } else if (tim == TIM3) {
        rcc_apb1_reset_enable(RCC_APB1_TIM3);
        rcc_apb1_reset_disable(RCC_APB1_TIM3);
    } else if (tim == TIM6) {
        rcc_apb1_reset_enable(RCC_APB1_TIM6);
        rcc_apb1_reset_disable(RCC_APB1_TIM6);
    } else if (tim == TIM7) {
        rcc_apb1_reset_enable(RCC_APB1_TIM7);
        rcc_apb1_reset_disable(RCC_APB1_TIM7);
    } else if (tim == TIM14) {
        rcc_apb1_reset_enable(RCC_APB1_TIM14);
        rcc_apb1_reset_disable(RCC_APB1_TIM14);
    } else if (tim == TIM15) {
        rcc_apb2_reset_enable(RCC_APB2_TIM15);
        rcc_apb2_reset_disable(RCC_APB2_TIM15);
    } else if (tim == TIM16) {
        rcc_apb2_reset_enable(RCC_APB2_TIM16);
        rcc_apb2_reset_disable(RCC_APB2_TIM16);
    } else if (tim == TIM17) {
        rcc_apb2_reset_enable(RCC_APB2_TIM17);
        rcc_apb2_reset_disable(RCC_APB2_TIM17);
    }
}

void tim_base_cfg_default(tim_base_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->prescaler   = 0U;
    cfg->count_mode  = TIM_COUNT_UP;
    cfg->period      = TIM_DEFAULT_PERIOD;
    cfg->clock_div   = TIM_CKD_DIV1;
    cfg->rep_counter = 0U;
}

void tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg)
{
    uint16_t cr1;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);

    if ((tim == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_COUNT_MODE_VALID(cfg->count_mode));
    MH_ASSERT(TIM_CKD_VALID(cfg->clock_div));

    cr1 = tim->cr1;
    if ((tim == TIM1) || (tim == TIM2) || (tim == TIM3)) {
        cr1 &= (uint16_t)~(TIM_CR1_DIR_MASK | TIM_CR1_CMS_MASK);
        switch (cfg->count_mode) {
        case TIM_COUNT_DOWN:
            cr1 |= TIM_CR1_DIR_MASK;
            break;
        case TIM_COUNT_CENTER_DOWN:
            cr1 |= (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, TIM_CMS_CENTER_DOWN);
            break;
        case TIM_COUNT_CENTER_UP:
            cr1 |= (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, TIM_CMS_CENTER_UP);
            break;
        case TIM_COUNT_CENTER_UPDOWN:
            cr1 |=
                (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, TIM_CMS_CENTER_UPDOWN);
            break;
        case TIM_COUNT_UP:
        default:
            break;
        }
    }

    if ((tim != TIM6) && (tim != TIM7)) {
        cr1 = (uint16_t)((cr1 & (uint16_t)~TIM_CR1_CKD_MASK) |
                         (uint16_t)MH_FIELD_PREP(TIM_CR1_CKD_MASK, TIM_CR1_CKD_POS,
                                                 cfg->clock_div));
    }

    tim->cr1 = cr1;
    tim->arr = cfg->period;
    tim->psc = cfg->prescaler;

    if ((tim == TIM1) || (tim == TIM15) || (tim == TIM16) || (tim == TIM17)) {
        tim->rcr = cfg->rep_counter;
    }

    /* Generate update event to reload prescaler immediately */
    tim->egr = TIM_EGR_UG_MASK;
}

void tim_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 |= TIM_CR1_CEN_MASK;
}

void tim_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 &= (uint16_t)~TIM_CR1_CEN_MASK;
}

void tim_arr_preload_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 |= TIM_CR1_ARPE_MASK;
}

void tim_arr_preload_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 &= (uint16_t)~TIM_CR1_ARPE_MASK;
}

void tim_counter_set(tim_reg_t *tim, uint32_t count)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cnt = count;
}

uint32_t tim_counter_get(const tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return tim->cnt;
}

void tim_autoreload_set(tim_reg_t *tim, uint32_t period)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->arr = period;
}

void tim_oc_cfg_default(tim_oc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->mode            = TIM_OC_MODE_TIMING;
    cfg->output_enable   = false;
    cfg->output_n_enable = false;
    cfg->pulse           = 0UL;
    cfg->polarity        = TIM_POL_HIGH;
    cfg->n_polarity      = TIM_POL_HIGH;
    cfg->idle_high       = false;
    cfg->n_idle_high     = false;
}

void tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint16_t ccer_val = 0U;
    uint16_t mode_bits;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);

    if ((tim == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_OC_MODE_VALID(cfg->mode));
    MH_ASSERT(TIM_POLARITY_VALID(cfg->polarity));
    MH_ASSERT(TIM_POLARITY_VALID(cfg->n_polarity));

    ccer_shift = (uint32_t)ch * TIM_CCER_CH_WIDTH;
    mode_bits  = (uint16_t)(((uint16_t)cfg->mode & TIM_CCMR_OCM_MASK) << TIM_CCMR_OCM_POS);

    /* Disable channel output before modifying CCMR */
    tim->ccer &= (uint16_t)~(TIM_CCER_CH_MASK << ccer_shift);

    switch (ch) {
    case TIM_CH_1:
        tim->ccmr1 = (uint16_t)((tim->ccmr1 & TIM_CCMR_CH_HIGH_MASK) | mode_bits);
        tim->ccr1  = cfg->pulse;
        break;
    case TIM_CH_2:
        tim->ccmr1 =
            (uint16_t)((tim->ccmr1 & TIM_CCMR_CH_LOW_MASK) | (uint16_t)(mode_bits << TIM_CCMR_CH_HIGH_POS));
        tim->ccr2  = cfg->pulse;
        break;
    case TIM_CH_3:
        tim->ccmr2 = (uint16_t)((tim->ccmr2 & TIM_CCMR_CH_HIGH_MASK) | mode_bits);
        tim->ccr3  = cfg->pulse;
        break;
    case TIM_CH_4:
        tim->ccmr2 =
            (uint16_t)((tim->ccmr2 & TIM_CCMR_CH_LOW_MASK) | (uint16_t)(mode_bits << TIM_CCMR_CH_HIGH_POS));
        tim->ccr4  = cfg->pulse;
        break;
    default:
        return;
    }

    if (cfg->output_enable) {
        ccer_val |= TIM_CCER_CCXE_MASK;
    }
    if (cfg->polarity == TIM_POL_LOW) {
        ccer_val |= TIM_CCER_CCXP_MASK;
    }
    if ((ch != TIM_CH_4) && cfg->output_n_enable) {
        ccer_val |= TIM_CCER_CCXNE_MASK;
    }
    if ((ch != TIM_CH_4) && (cfg->n_polarity == TIM_POL_LOW)) {
        ccer_val |= TIM_CCER_CCXNP_MASK;
    }

    tim->ccer |= (uint16_t)(ccer_val << ccer_shift);

    if ((tim == TIM1) || (tim == TIM15) || (tim == TIM16) || (tim == TIM17)) {
        uint32_t ois_shift = TIM_CR2_OIS_BASE_POS + ((uint32_t)ch * TIM_CR2_OIS_WIDTH);
        uint16_t cr2       = tim->cr2;
        cr2 &= (uint16_t)~(TIM_CR2_OIS_MASK << ois_shift);
        if (cfg->idle_high) {
            cr2 |= (uint16_t)(TIM_CR2_OIS_MAIN_MASK << ois_shift);
        }
        if ((ch != TIM_CH_4) && cfg->n_idle_high) {
            cr2 |= (uint16_t)(TIM_CR2_OIS_COMP_MASK << ois_shift);
        }
        tim->cr2 = cr2;
    }
}

void tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));

    switch (ch) {
    case TIM_CH_1:
        tim->ccmr1 |= TIM_CCMR_OCPE_MASK;
        break;
    case TIM_CH_2:
        tim->ccmr1 |= (uint16_t)(TIM_CCMR_OCPE_MASK << TIM_CCMR_CH_HIGH_POS);
        break;
    case TIM_CH_3:
        tim->ccmr2 |= TIM_CCMR_OCPE_MASK;
        break;
    case TIM_CH_4:
        tim->ccmr2 |= (uint16_t)(TIM_CCMR_OCPE_MASK << TIM_CCMR_CH_HIGH_POS);
        break;
    default:
        break;
    }
}

void tim_ccr_set(tim_reg_t *tim, tim_channel_t ch, uint32_t value)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));

    switch (ch) {
    case TIM_CH_1:
        tim->ccr1 = value;
        break;
    case TIM_CH_2:
        tim->ccr2 = value;
        break;
    case TIM_CH_3:
        tim->ccr3 = value;
        break;
    case TIM_CH_4:
        tim->ccr4 = value;
        break;
    default:
        break;
    }
}

uint32_t tim_ccr_get(const tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));

    switch (ch) {
    case TIM_CH_1:
        return tim->ccr1;
    case TIM_CH_2:
        return tim->ccr2;
    case TIM_CH_3:
        return tim->ccr3;
    case TIM_CH_4:
        return tim->ccr4;
    default:
        return 0UL;
    }
}

void tim_pwm_output_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->bdtr |= TIM_BDTR_MOE_MASK;
}

void tim_pwm_output_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->bdtr &= (uint16_t)~TIM_BDTR_MOE_MASK;
}

void tim_ic_cfg_default(tim_ic_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->channel   = TIM_CH_1;
    cfg->polarity  = TIM_IC_POL_RISING;
    cfg->selection = TIM_IC_SEL_DIRECT;
    cfg->prescaler = TIM_IC_PSC_DIV1;
    cfg->filter    = 0U;
}

void tim_ic_init(tim_reg_t *tim, const tim_ic_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint16_t ccmr_val;
    uint16_t pol_bits = 0U;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);

    if ((tim == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_CHANNEL_VALID(cfg->channel));
    MH_ASSERT(TIM_IC_POLARITY_VALID(cfg->polarity));
    MH_ASSERT(TIM_IC_SEL_VALID(cfg->selection));
    MH_ASSERT(TIM_IC_PSC_VALID(cfg->prescaler));
    MH_ASSERT(TIM_IC_FILTER_VALID(cfg->filter));

    ccer_shift = (uint32_t)cfg->channel * TIM_CCER_CH_WIDTH;
    tim->ccer &= (uint16_t)~(TIM_CCER_CH_MASK << ccer_shift);

    ccmr_val = (uint16_t)((((uint16_t)cfg->selection & TIM_CCMR_ICS_MASK) << TIM_CCMR_ICS_POS) |
                          (uint16_t)(((uint16_t)cfg->prescaler & TIM_CCMR_ICPSC_MASK)
                                     << TIM_CCMR_ICPSC_POS) |
                          (uint16_t)(((uint16_t)cfg->filter & TIM_CCMR_ICF_MASK)
                                     << TIM_CCMR_ICF_POS));

    switch (cfg->channel) {
    case TIM_CH_1:
        tim->ccmr1 = (uint16_t)((tim->ccmr1 & TIM_CCMR_CH_HIGH_MASK) | ccmr_val);
        break;
    case TIM_CH_2:
        tim->ccmr1 =
            (uint16_t)((tim->ccmr1 & TIM_CCMR_CH_LOW_MASK) | (uint16_t)(ccmr_val << TIM_CCMR_CH_HIGH_POS));
        break;
    case TIM_CH_3:
        tim->ccmr2 = (uint16_t)((tim->ccmr2 & TIM_CCMR_CH_HIGH_MASK) | ccmr_val);
        break;
    case TIM_CH_4:
        tim->ccmr2 =
            (uint16_t)((tim->ccmr2 & TIM_CCMR_CH_LOW_MASK) | (uint16_t)(ccmr_val << TIM_CCMR_CH_HIGH_POS));
        break;
    default:
        return;
    }

    if (cfg->polarity == TIM_IC_POL_FALLING) {
        pol_bits = TIM_CCER_CCXP_MASK;
    } else if (cfg->polarity == TIM_IC_POL_BOTH) {
        pol_bits = TIM_CCER_CCXPOL_MASK;
    }
    tim->ccer |= (uint16_t)((TIM_CCER_CCXE_MASK | pol_bits) << ccer_shift);
}

void tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_polarity_t polarity)
{
    uint32_t ccer_shift;
    uint16_t pol_bits = 0U;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    MH_ASSERT(TIM_IC_POLARITY_VALID(polarity));

    ccer_shift = (uint32_t)ch * TIM_CCER_CH_WIDTH;

    if (polarity == TIM_IC_POL_FALLING) {
        pol_bits = TIM_CCER_CCXP_MASK;
    } else if (polarity == TIM_IC_POL_BOTH) {
        pol_bits = TIM_CCER_CCXPOL_MASK;
    }

    tim->ccer = (uint16_t)((tim->ccer & (uint16_t)~(TIM_CCER_CCXPOL_MASK << ccer_shift)) |
                           (uint16_t)(pol_bits << ccer_shift));
}

void tim_remap_set(tim_reg_t *tim, tim14_remap_t remap)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM14_REMAP_VALID(remap));
    tim->or_reg = (uint16_t)remap;
}

void tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->dier |= it_mask;
}

void tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->dier &= (uint16_t)~it_mask;
}

bool tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return ((tim->sr & flag) != 0U);
}

void tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->sr = (uint16_t)~flags;
}

bool tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_flag)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return (((tim->sr & it_flag) != 0U) && ((tim->dier & it_flag) != 0U));
}

void tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_flags)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->sr = (uint16_t)~it_flags;
}

static tim_event_mask_t tim_event_sources(const tim_reg_t *tim)
{
    if (TIM_FULL_CAPTURE_INSTANCE(tim)) {
        return TIM_EVENT_UPDATE | TIM_EVENT_CC1 | TIM_EVENT_CC2 | TIM_EVENT_CC3 | TIM_EVENT_CC4 |
               TIM_EVENT_TRIGGER | ((tim == TIM1) ? (TIM_EVENT_COM | TIM_EVENT_BREAK) : 0U);
    }
    if (TIM_BREAK_INSTANCE(tim)) {
        return TIM_EVENT_UPDATE | TIM_EVENT_CC1 | TIM_EVENT_COM | TIM_EVENT_BREAK |
               ((tim == TIM15) ? (TIM_EVENT_CC2 | TIM_EVENT_TRIGGER) : 0U);
    }
    return TIM_EVENT_UPDATE | ((tim == TIM14) ? TIM_EVENT_CC1 : 0U);
}

static tim_dma_mask_t tim_dma_sources(const tim_reg_t *tim)
{
    if (TIM_FULL_CAPTURE_INSTANCE(tim)) {
        return TIM_DMA_UPDATE | TIM_DMA_CC1 | TIM_DMA_CC2 | TIM_DMA_CC3 | TIM_DMA_CC4 |
               TIM_DMA_TRIGGER | ((tim == TIM1) ? TIM_DMA_COM : 0U);
    }
    if (TIM_BREAK_INSTANCE(tim)) {
        return TIM_DMA_UPDATE | TIM_DMA_CC1 |
               ((tim == TIM15) ? (TIM_DMA_CC2 | TIM_DMA_TRIGGER) : 0U);
    }
    return TIM_BASIC_INSTANCE(tim) ? TIM_DMA_UPDATE : 0U;
}

static void tim_channel_field_write(tim_reg_t *tim, tim_channel_t channel, uint16_t mask, uint16_t value)
{
    volatile uint16_t *reg = channel <= TIM_CH_2 ? &tim->ccmr1 : &tim->ccmr2;
    uint32_t shift = ((channel == TIM_CH_2) || (channel == TIM_CH_4)) ? TIM_CCMR_CH_HIGH_POS : 0U;

    MH_REG_MOD(*reg, (uint16_t)(mask << shift), (uint16_t)(value << shift));
}


void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->psc = prescaler;
    if (immediate) {
        tim->egr = TIM_EGR_UG_MASK;
    }
}

uint16_t tim_prescaler_get(const tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return tim->psc;
}

void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((events != 0U) && ((events & ~tim_event_sources(tim)) == 0U));
    if ((events != 0U) && ((events & ~tim_event_sources(tim)) == 0U)) {
        tim->egr = events;
    }
}

void tim_dma_request_set(tim_reg_t *tim, tim_dma_mask_t requests, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((requests != 0U) && ((requests & ~tim_dma_sources(tim)) == 0U));
    if ((requests != 0U) && ((requests & ~tim_dma_sources(tim)) == 0U)) {
        MH_REG_MOD(tim->dier, requests, enable ? requests : 0U);
    }
}

void tim_cc_dma_on_update_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));

    if (TIM_BREAK_INSTANCE(tim)) {
        MH_REG_MOD(tim->cr2, TIM_CR2_CCDS_MASK, enable ? TIM_CR2_CCDS_MASK : 0U);
    }
}

void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_SYNC_INSTANCE(tim) || TIM_BREAK_INSTANCE(tim));
    MH_ASSERT(TIM_DMA_BURST_VALID(base, count));
    if (TIM_DMA_BURST_VALID(base, count) && (TIM_SYNC_INSTANCE(tim) || TIM_BREAK_INSTANCE(tim))) {
        tim->dcr = (uint16_t)(MH_FIELD_PREP(TIM_DCR_DBA_MASK, TIM_DCR_DBA_POS, base) |
                              MH_FIELD_PREP(TIM_DCR_DBL_MASK, TIM_DCR_DBL_POS, count - 1U));
    }
}

void tim_break_cfg_default(tim_break_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg != NULL) {
        *cfg = (tim_break_cfg_t){ 0U, TIM_BREAK_LOCK_OFF, false, false, false, TIM_POL_LOW, false };
    }
}

mh_status_t tim_break_config(tim_reg_t *tim, const tim_break_cfg_t *cfg)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_BREAK_INSTANCE(tim) || (cfg == NULL) || !TIM_BREAK_LOCK_VALID(cfg->lock) ||
        !TIM_POLARITY_VALID(cfg->break_polarity)) {
        return MH_ERR_PARAM;
    }
    if ((tim->bdtr & (TIM_BDTR_MOE_MASK | TIM_BDTR_LOCK_MASK)) != 0U) {
        return MH_ERR_BUSY;
    }

    tim->bdtr = (uint16_t)(cfg->dead_time |
                           MH_FIELD_PREP(TIM_BDTR_LOCK_MASK, TIM_BDTR_LOCK_POS, cfg->lock) |
                           (cfg->off_state_idle ? TIM_BDTR_OSSI_MASK : 0U) |
                           (cfg->off_state_run ? TIM_BDTR_OSSR_MASK : 0U) |
                           (cfg->break_enable ? TIM_BDTR_BKE_MASK : 0U) |
                           ((cfg->break_polarity == TIM_POL_HIGH) ? TIM_BDTR_BKP_MASK : 0U) |
                           (cfg->automatic_output ? TIM_BDTR_AOE_MASK : 0U));
    return MH_OK;
}

void tim_trigger_output_set(tim_reg_t *tim, tim_trgo_t source)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_SYNC_INSTANCE(tim) || TIM_BASIC_INSTANCE(tim));
    MH_ASSERT(TIM_TRGO_VALID(source));
    MH_ASSERT(!TIM_BASIC_INSTANCE(tim) || (source <= TIM_TRGO_UPDATE));
    MH_ASSERT((tim != TIM15) || (source <= TIM_TRGO_OC2REF));
    if ((TIM_SYNC_INSTANCE(tim) || TIM_BASIC_INSTANCE(tim)) &&
        (source <= (TIM_BASIC_INSTANCE(tim) ? TIM_TRGO_UPDATE :
                    (tim == TIM15 ? TIM_TRGO_OC2REF : TIM_TRGO_OC4REF)))) {
        MH_REG_MOD(tim->cr2, TIM_CR2_MMS_MASK,
                   MH_FIELD_PREP(TIM_CR2_MMS_MASK, TIM_CR2_MMS_POS, source));
    }
}

void tim_slave_config(tim_reg_t *tim, tim_slave_mode_t mode, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((mode == TIM_SLAVE_DISABLED) || ((mode >= TIM_SLAVE_RESET) && TIM_SLAVE_MODE_VALID(mode)));
    MH_ASSERT(TIM_TRIGGER_VALID(trigger));
    MH_ASSERT((tim != TIM15) || (trigger != TIM_TRIGGER_ETR));
    MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK | TIM_SMCR_TS_MASK,
               MH_FIELD_PREP(TIM_SMCR_SMS_MASK, TIM_SMCR_SMS_POS, mode) |
               MH_FIELD_PREP(TIM_SMCR_TS_MASK, TIM_SMCR_TS_POS, trigger));
}

void tim_master_slave_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_REG_MOD(tim->smcr, TIM_SMCR_MSM_MASK,
               enable ? TIM_SMCR_MSM_MASK : 0U);
}

void tim_internal_clock_select(tim_reg_t *tim)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    if (TIM_SYNC_INSTANCE(tim)) {
        tim->smcr &= (uint16_t)~(TIM_SMCR_SMS_MASK |
                      (TIM_FULL_CAPTURE_INSTANCE(tim) ? TIM_SMCR_ECE_MASK : 0U));
    }
}

void tim_etr_config(tim_reg_t *tim, tim_etr_psc_t prescaler, tim_polarity_t polarity,
                    uint8_t filter, bool external_mode2)
{
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    MH_ASSERT(TIM_ETR_PSC_VALID(prescaler));
    MH_ASSERT(TIM_POLARITY_VALID(polarity));
    MH_ASSERT(TIM_IC_FILTER_VALID(filter));
    MH_REG_MOD(tim->smcr, TIM_SMCR_ETF_MASK | TIM_SMCR_ETPS_MASK | TIM_SMCR_ECE_MASK | TIM_SMCR_ETP_MASK,
               MH_FIELD_PREP(TIM_SMCR_ETF_MASK, TIM_SMCR_ETF_POS, filter) |
               MH_FIELD_PREP(TIM_SMCR_ETPS_MASK, TIM_SMCR_ETPS_POS, prescaler) |
               (external_mode2 ? TIM_SMCR_ECE_MASK : 0U) |
               (polarity == TIM_POL_LOW ? TIM_SMCR_ETP_MASK : 0U));
}

void tim_pwm_input_config(tim_reg_t *tim, const tim_ic_cfg_t *input)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(input != NULL);
    MH_ASSERT((input == NULL) || (input->selection == TIM_IC_SEL_DIRECT));
    tim_ic_cfg_t opposite;

    if ((input == NULL) || !TIM_SYNC_INSTANCE(tim) ||
        ((input->channel != TIM_CH_1) && (input->channel != TIM_CH_2)) ||
        (input->selection != TIM_IC_SEL_DIRECT) ||
        ((input->polarity != TIM_IC_POL_RISING) && (input->polarity != TIM_IC_POL_FALLING))) {
        return;
    }
    opposite = *input;
    opposite.channel = input->channel == TIM_CH_1 ? TIM_CH_2 : TIM_CH_1;
    opposite.selection = TIM_IC_SEL_INDIRECT;
    opposite.polarity = input->polarity == TIM_IC_POL_RISING ? TIM_IC_POL_FALLING : TIM_IC_POL_RISING;
    tim_ic_init(tim, input);
    tim_ic_init(tim, &opposite);
    tim_slave_config(tim, TIM_SLAVE_RESET,
                     input->channel == TIM_CH_1 ? TIM_TRIGGER_TI1 : TIM_TRIGGER_TI2);
}

void tim_encoder_config(tim_reg_t *tim, tim_slave_mode_t mode,
                        tim_polarity_t ti1_polarity, tim_polarity_t ti2_polarity)
{
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    MH_ASSERT(TIM_ENCODER_MODE_VALID(mode));
    MH_ASSERT(TIM_POLARITY_VALID(ti1_polarity));
    MH_ASSERT(TIM_POLARITY_VALID(ti2_polarity));
    tim_ic_cfg_t input;

    tim_ic_cfg_default(&input);
    input.channel = TIM_CH_1;
    input.polarity = ti1_polarity == TIM_POL_HIGH ? TIM_IC_POL_RISING : TIM_IC_POL_FALLING;
    tim_ic_init(tim, &input);
    input.channel = TIM_CH_2;
    input.polarity = ti2_polarity == TIM_POL_HIGH ? TIM_IC_POL_RISING : TIM_IC_POL_FALLING;
    tim_ic_init(tim, &input);
    MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK, MH_FIELD_PREP(TIM_SMCR_SMS_MASK, TIM_SMCR_SMS_POS, mode));
}

void tim_hall_sensor_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    MH_REG_MOD(tim->cr2, TIM_CR2_TI1S_MASK,
               enable ? TIM_CR2_TI1S_MASK : 0U);
}

void tim_one_pulse_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim != TIM14);
    MH_REG_MOD(tim->cr1, TIM_CR1_OPM_MASK,
               enable ? TIM_CR1_OPM_MASK : 0U);
}

void tim_cc_control_preload_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    MH_REG_MOD(tim->cr2, TIM_CR2_CCPC_MASK,
               enable ? TIM_CR2_CCPC_MASK : 0U);
}

void tim_commutation_on_trigger_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    MH_REG_MOD(tim->cr2, TIM_CR2_CCUS_MASK,
               enable ? TIM_CR2_CCUS_MASK : 0U);
}

void tim_oc_clear_source_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    MH_REG_MOD(tim->smcr, TIM_SMCR_OCCS_MASK,
               enable ? TIM_SMCR_OCCS_MASK : 0U);
}

void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t channel)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    tim_channel_field_write(tim, channel, TIM_CCMR_OCPE_MASK, 0U);
}

void tim_oc_fast_set(tim_reg_t *tim, tim_channel_t channel, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    tim_channel_field_write(tim, channel, TIM_CCMR_OCFE_MASK, enable ? TIM_CCMR_OCFE_MASK : 0U);
}

void tim_oc_clear_set(tim_reg_t *tim, tim_channel_t channel, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    tim_channel_field_write(tim, channel, TIM_CCMR_OCCE_MASK, enable ? TIM_CCMR_OCCE_MASK : 0U);
}

void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t channel, tim_oc_mode_t mode)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    MH_ASSERT(TIM_OC_MODE_VALID(mode));
    tim_channel_field_write(tim, channel, TIM_CCMR_OCM_MASK << TIM_CCMR_OCM_POS,
                            (uint16_t)mode << TIM_CCMR_OCM_POS);
}

void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t channel, tim_ic_psc_t prescaler)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    MH_ASSERT(TIM_IC_PSC_VALID(prescaler));
    tim_channel_field_write(tim, channel, TIM_CCMR_ICPSC_MASK << TIM_CCMR_ICPSC_POS,
                            (uint16_t)prescaler << TIM_CCMR_ICPSC_POS);
}

void tim_channel_enable_set(tim_reg_t *tim, tim_channel_t channel, bool complementary, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    uint16_t bit;
    uint16_t mask;

    MH_ASSERT(!complementary || TIM_COMPLEMENTARY_AVAILABLE(tim, channel));
    bit = complementary ? TIM_CCER_CCXNE_MASK : TIM_CCER_CCXE_MASK;
    mask = (uint16_t)(bit << ((uint32_t)channel * TIM_CCER_CH_WIDTH));

    MH_REG_MOD(tim->ccer, mask, enable ? mask : 0U);
}

void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                         tim_polarity_t polarity)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_AVAILABLE(tim, channel));
    MH_ASSERT(!complementary || TIM_COMPLEMENTARY_AVAILABLE(tim, channel));
    MH_ASSERT(TIM_POLARITY_VALID(polarity));
    uint16_t bit = complementary ? TIM_CCER_CCXNP_MASK : TIM_CCER_CCXP_MASK;
    uint16_t mask = (uint16_t)(bit << ((uint32_t)channel * TIM_CCER_CH_WIDTH));

    MH_REG_MOD(tim->ccer, mask, polarity == TIM_POL_LOW ? mask : 0U);
}

void tim_trigger_input_set(tim_reg_t *tim, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(TIM_TRIGGER_VALID(trigger));
    MH_ASSERT((tim != TIM15) || (trigger != TIM_TRIGGER_ETR));
    MH_REG_MOD(tim->smcr, TIM_SMCR_TS_MASK,
               MH_FIELD_PREP(TIM_SMCR_TS_MASK, TIM_SMCR_TS_POS, trigger));
}

void tim_external_input_clock_config(tim_reg_t *tim, tim_trigger_t source,
                                     const tim_ic_cfg_t *input)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(input != NULL);
    if ((input == NULL) || !TIM_SYNC_INSTANCE(tim) ||
        ((source != TIM_TRIGGER_TI1_EDGE) && (source != TIM_TRIGGER_TI1) && (source != TIM_TRIGGER_TI2)) ||
        (input->channel != (source == TIM_TRIGGER_TI2 ? TIM_CH_2 : TIM_CH_1)) ||
        (input->selection != TIM_IC_SEL_DIRECT)) {
        return;
    }
    tim_ic_init(tim, input);
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, source);
}

void tim_count_mode_set(tim_reg_t *tim, tim_count_mode_t mode)
{
    uint16_t cr1;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    MH_ASSERT(TIM_COUNT_MODE_VALID(mode));

    cr1 = (uint16_t)(tim->cr1 & (uint16_t)~(TIM_CR1_DIR_MASK | TIM_CR1_CMS_MASK));
    switch (mode) {
    case TIM_COUNT_DOWN:
        cr1 |= TIM_CR1_DIR_MASK;
        break;
    case TIM_COUNT_CENTER_DOWN:
        cr1 |= (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 1U);
        break;
    case TIM_COUNT_CENTER_UP:
        cr1 |= (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 2U);
        break;
    case TIM_COUNT_CENTER_UPDOWN:
        cr1 |= (uint16_t)MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 3U);
        break;
    case TIM_COUNT_UP:
    default:
        break;
    }
    tim->cr1 = cr1;
}

void tim_update_disable_set(tim_reg_t *tim, bool disable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_MOD(tim->cr1, TIM_CR1_UDIS_MASK, disable ? TIM_CR1_UDIS_MASK : 0U);
}

void tim_update_request_set(tim_reg_t *tim, tim_update_src_t source)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_UPDATE_SRC_VALID(source));
    MH_REG_MOD(tim->cr1, TIM_CR1_URS_MASK,
               (source == TIM_UPDATE_SRC_REGULAR) ? TIM_CR1_URS_MASK : 0U);
}

void tim_clock_division_set(tim_reg_t *tim, tim_ckd_t ckd)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(!TIM_BASIC_INSTANCE(tim));
    MH_ASSERT(TIM_CKD_VALID(ckd));
    MH_REG_MOD(tim->cr1, TIM_CR1_CKD_MASK,
               (uint16_t)MH_FIELD_PREP(TIM_CR1_CKD_MASK, TIM_CR1_CKD_POS, ckd));
}

void tim_etr_clock_mode1_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter)
{
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    tim_etr_config(tim, prescaler, polarity, filter, false);
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, TIM_TRIGGER_ETR);
}

void tim_etr_clock_mode2_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter)
{
    MH_ASSERT(TIM_FULL_CAPTURE_INSTANCE(tim));
    tim_etr_config(tim, prescaler, polarity, filter, true);
}

void tim_itrx_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(TIM_INTERNAL_TRIGGER_VALID(trigger));
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, trigger);
}
