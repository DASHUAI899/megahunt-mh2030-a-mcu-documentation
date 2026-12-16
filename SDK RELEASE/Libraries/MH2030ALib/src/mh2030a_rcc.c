/**
 * @file    mh2030a_rcc.c
 * @brief   Reset and Clock Control (RCC) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_rcc.h"

#define RCC_PLL_MUL_MIN         (2U)
#define RCC_PLL_MUL_MAX         (32U)
#define RCC_PLL_MUL_SPLIT       (16U)
#define RCC_PLL_PREDIV_MIN      (1U)
#define RCC_PLL_PREDIV_MAX      (16U)
#define RCC_MCO_SRC_BITS_MASK   (0x07UL)
#define RCC_MCO_PLLNODIV_FLAG   (0x80UL)
#define RCC_FLAG_REG_SHIFT      (5U)
#define RCC_FLAG_BIT_MASK       (0x1FU)
#define RCC_FLAG_REG_CR         (0U)
#define RCC_FLAG_REG_BDCR       (1U)
#define RCC_FLAG_REG_CSR        (2U)

static const uint8_t s_ahb_shift[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

static const uint8_t s_apb_shift[8] = {
    0U, 0U, 0U, 0U, 1U, 2U, 3U, 4U
};

void rcc_deinit(void)
{
    RCC->cr |= RCC_CR_HSION_MASK;
    RCC->cfgr &= RCC_CFGR_RESET_MASK;
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_CSSON_MASK | RCC_CR_PLLON_MASK);
    RCC->cr &= ~RCC_CR_HSEBYP_MASK;
    RCC->cfgr &= ~(RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLXTPRE_MASK | RCC_CFGR_PLLMUL_MASK);
    RCC->cfgr2 &= ~RCC_CFGR2_PREDIV_MASK;
    RCC->cfgr3 &= RCC_CFGR3_RESET_MASK;
    RCC->cr2 &= ~RCC_CR2_HSI14ON_MASK;
    RCC->cir = 0UL;
}

void rcc_hsi_enable(void)
{
    RCC->cr |= RCC_CR_HSION_MASK;
}

void rcc_hsi_disable(void)
{
    RCC->cr &= ~RCC_CR_HSION_MASK;
}

void rcc_hsi14_enable(void)
{
    RCC->cr2 |= RCC_CR2_HSI14ON_MASK;
}

void rcc_hsi14_disable(void)
{
    RCC->cr2 &= ~RCC_CR2_HSI14ON_MASK;
}

void rcc_hsi14_adc_request_enable(void)
{
    RCC->cr2 &= ~RCC_CR2_HSI14DIS_MASK;
}

void rcc_hsi14_adc_request_disable(void)
{
    RCC->cr2 |= RCC_CR2_HSI14DIS_MASK;
}

void rcc_hse_enable(void)
{
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
    RCC->cr |= RCC_CR_HSEON_MASK;
}

void rcc_hse_bypass_enable(void)
{
    RCC->cr &= ~RCC_CR_HSEON_MASK;
    RCC->cr |= (RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
}

void rcc_hse_disable(void)
{
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
}

void rcc_lsi_enable(void)
{
    RCC->csr |= RCC_CSR_LSION_MASK;
}

void rcc_lsi_disable(void)
{
    RCC->csr &= ~RCC_CSR_LSION_MASK;
}

void rcc_lse_enable(void)
{
    RCC->bdcr &= ~(RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
    RCC->bdcr |= RCC_BDCR_LSEON_MASK;
}

void rcc_lse_bypass_enable(void)
{
    RCC->bdcr &= ~RCC_BDCR_LSEON_MASK;
    RCC->bdcr |= (RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
}

void rcc_lse_disable(void)
{
    RCC->bdcr &= ~(RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
}

void rcc_pll_config(rcc_pll_src_t source, uint8_t mul, uint8_t prediv)
{
    uint32_t pllmul_bits;
    uint32_t pllsrc_bits;
    uint32_t prediv_bits;

    MH_ASSERT(RCC_PLL_SRC_VALID(source));
    MH_ASSERT(RCC_PLL_MUL_VALID(mul));
    MH_ASSERT(RCC_PLL_PREDIV_VALID(prediv));

    if (mul < RCC_PLL_MUL_MIN) {
        mul = RCC_PLL_MUL_MIN;
    } else if (mul > RCC_PLL_MUL_MAX) {
        mul = RCC_PLL_MUL_MAX;
    }

    if (mul <= RCC_PLL_MUL_SPLIT) {
        pllmul_bits = (uint32_t)(mul - RCC_PLL_MUL_MIN);
    } else {
        pllmul_bits = (uint32_t)(mul - 1U);
    }

    if (prediv < RCC_PLL_PREDIV_MIN) {
        prediv = RCC_PLL_PREDIV_MIN;
    } else if (prediv > RCC_PLL_PREDIV_MAX) {
        prediv = RCC_PLL_PREDIV_MAX;
    }
    prediv_bits = (uint32_t)(prediv - RCC_PLL_PREDIV_MIN);

    switch (source) {
    case RCC_PLL_SRC_HSI_DIV2:
        pllsrc_bits = RCC_CFGR_PLLSRC_HSI_DIV2;
        break;
    case RCC_PLL_SRC_HSI_PREDIV:
        pllsrc_bits = RCC_CFGR_PLLSRC_HSI_PREDIV;
        break;
    case RCC_PLL_SRC_HSE_PREDIV:
    default:
        pllsrc_bits = RCC_CFGR_PLLSRC_HSE_PREDIV;
        break;
    }

    MH_REG_MOD(RCC->cfgr2, RCC_CFGR2_PREDIV_MASK,
               MH_FIELD_PREP(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, prediv_bits));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLMUL_MASK,
               pllsrc_bits | MH_FIELD_PREP(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, pllmul_bits));
}

void rcc_pll_enable(void)
{
    RCC->cr |= RCC_CR_PLLON_MASK;
}

void rcc_pll_disable(void)
{
    RCC->cr &= ~RCC_CR_PLLON_MASK;
}

void rcc_sysclk_source_set(rcc_sysclk_src_t source)
{
    MH_ASSERT(RCC_SYSCLK_SRC_VALID(source));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_SW_MASK,
               MH_FIELD_PREP(RCC_CFGR_SW_MASK, RCC_CFGR_SW_POS, source));
    while (rcc_sysclk_source_get() != source) {
    }
}

rcc_sysclk_src_t rcc_sysclk_source_get(void)
{
    return (rcc_sysclk_src_t)MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
}

void rcc_hclk_prescaler_set(rcc_hclk_div_t div)
{
    MH_ASSERT(RCC_HCLK_DIV_VALID(div));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_HPRE_MASK,
               MH_FIELD_PREP(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, div));
}

void rcc_pclk_prescaler_set(rcc_pclk_div_t div)
{
    MH_ASSERT(RCC_PCLK_DIV_VALID(div));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_PPRE_MASK,
               MH_FIELD_PREP(RCC_CFGR_PPRE_MASK, RCC_CFGR_PPRE_POS, div));
}

void rcc_clocks_get(rcc_clocks_t *clocks)
{
    uint32_t sws;
    uint32_t hpre;
    uint32_t ppre;
    uint32_t usart1sw;

    MH_ASSERT(clocks != NULL);

    if (clocks == NULL) {
        return;
    }

    sws = MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
    switch (sws) {
    case RCC_CFGR_SWS_HSI:
        clocks->sysclk = HSI_VALUE;
        break;
    case RCC_CFGR_SWS_HSE:
        clocks->sysclk = HSE_VALUE;
        break;
    case RCC_CFGR_SWS_PLL: {
        uint32_t pllmul_bits = MH_FIELD_GET(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, RCC->cfgr);
        uint32_t pllmul =
            (pllmul_bits < RCC_PLL_MUL_SPLIT) ? (pllmul_bits + RCC_PLL_MUL_MIN) : (pllmul_bits + 1U);
        uint32_t pllsrc = RCC->cfgr & RCC_CFGR_PLLSRC_MASK;
        uint32_t prediv =
            MH_FIELD_GET(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, RCC->cfgr2) + 1UL;

        if (pllsrc == RCC_CFGR_PLLSRC_HSI_DIV2) {
            clocks->sysclk = (HSI_VALUE >> 1U) * pllmul;
        } else if (pllsrc == RCC_CFGR_PLLSRC_HSI_PREDIV) {
            clocks->sysclk = (HSI_VALUE / prediv) * pllmul;
        } else {
            clocks->sysclk = (HSE_VALUE / prediv) * pllmul;
        }
        break;
    }
    default:
        clocks->sysclk = HSI_VALUE;
        break;
    }

    hpre         = MH_FIELD_GET(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, RCC->cfgr);
    ppre         = MH_FIELD_GET(RCC_CFGR_PPRE_MASK, RCC_CFGR_PPRE_POS, RCC->cfgr);
    clocks->hclk = clocks->sysclk >> s_ahb_shift[hpre];
    clocks->pclk = clocks->hclk >> s_apb_shift[ppre];

    /* ADC clock */
    if ((RCC->cfgr3 & RCC_CFGR3_ADCSW_MASK) != 0UL) {
        uint32_t mode = ((RCC->cfgr & RCC_CFGR_ADCPRE_MASK) != 0U) ? RCC_ADC_CLK_PCLK_DIV4
                                                                  : RCC_ADC_CLK_PCLK_DIV2;

        if ((RCC->apb2enr & RCC_APB2_ADC1) != 0U) {
            uint32_t adc_mode = MH_FIELD_GET(ADC_CFGR2_CKMODE_MASK, ADC_CFGR2_CKMODE_POS, ADC1->cfgr2);
            if (adc_mode != RCC_ADC_CLK_HSI14) {
                mode = adc_mode;
            }
        }
        clocks->adcclk = clocks->pclk >> mode;
    } else {
        clocks->adcclk = HSI14_VALUE;
    }

    /* I2C1 clock */
    if ((RCC->cfgr3 & RCC_CFGR3_I2C1SW_MASK) != 0UL) {
        clocks->i2c1clk = clocks->sysclk;
    } else {
        clocks->i2c1clk = HSI_VALUE;
    }

    /* USART1 clock */
    usart1sw = MH_FIELD_GET(RCC_CFGR3_USART1SW_MASK, RCC_CFGR3_USART1SW_POS, RCC->cfgr3);
    switch (usart1sw) {
    case RCC_USART1_SRC_SYSCLK:
        clocks->usart1clk = clocks->sysclk;
        break;
    case RCC_USART1_SRC_LSE:
        clocks->usart1clk = LSE_VALUE;
        break;
    case RCC_USART1_SRC_HSI:
        clocks->usart1clk = HSI_VALUE;
        break;
    case RCC_USART1_SRC_PCLK:
    default:
        clocks->usart1clk = clocks->pclk;
        break;
    }
}

void rcc_mco_config(rcc_mco_src_t source, rcc_mco_div_t div)
{
    uint32_t mco_bits;
    uint32_t pre_bits;
    uint32_t nodiv;

    MH_ASSERT(RCC_MCO_SRC_VALID(source));
    MH_ASSERT(RCC_MCO_DIV_VALID(div));

    mco_bits = MH_FIELD_PREP(RCC_CFGR_MCO_MASK, RCC_CFGR_MCO_POS,
                             (uint32_t)source & RCC_MCO_SRC_BITS_MASK);
    pre_bits = MH_FIELD_PREP(RCC_CFGR_MCOPRE_MASK, RCC_CFGR_MCOPRE_POS, (uint32_t)div);
    nodiv    = (((uint32_t)source & RCC_MCO_PLLNODIV_FLAG) != 0UL) ? RCC_CFGR_PLLNODIV_MASK : 0UL;

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_MCO_MASK | RCC_CFGR_MCOPRE_MASK | RCC_CFGR_PLLNODIV_MASK,
               mco_bits | pre_bits | nodiv);
}

void rcc_usart1_clock_source_set(rcc_usart1_src_t source)
{
    MH_ASSERT(RCC_USART1_SRC_VALID(source));

    MH_REG_MOD(RCC->cfgr3, RCC_CFGR3_USART1SW_MASK,
               MH_FIELD_PREP(RCC_CFGR3_USART1SW_MASK, RCC_CFGR3_USART1SW_POS, source));
}

void rcc_i2c1_clock_source_set(rcc_i2c1_src_t source)
{
    MH_ASSERT(RCC_I2C1_SRC_VALID(source));

    if (source == RCC_I2C1_SRC_SYSCLK) {
        RCC->cfgr3 |= RCC_CFGR3_I2C1SW_MASK;
    } else {
        RCC->cfgr3 &= ~RCC_CFGR3_I2C1SW_MASK;
    }
}

void rcc_rtc_clock_source_set(rcc_rtc_src_t source)
{
    MH_ASSERT(RCC_RTC_SRC_VALID(source));

    MH_REG_MOD(RCC->bdcr, RCC_BDCR_RTCSEL_MASK,
               MH_FIELD_PREP(RCC_BDCR_RTCSEL_MASK, RCC_BDCR_RTCSEL_POS, source));
}

void rcc_rtc_clock_enable(void)
{
    RCC->bdcr |= RCC_BDCR_RTCEN_MASK;
}

void rcc_rtc_clock_disable(void)
{
    RCC->bdcr &= ~RCC_BDCR_RTCEN_MASK;
}

void rcc_backup_reset_enable(void)
{
    RCC->bdcr |= RCC_BDCR_BDRST_MASK;
}

void rcc_backup_reset_disable(void)
{
    RCC->bdcr &= ~RCC_BDCR_BDRST_MASK;
}

void rcc_ahb_clock_enable(rcc_ahb_periph_mask_t periph)
{
    RCC->ahbenr |= periph;
}

void rcc_ahb_clock_disable(rcc_ahb_periph_mask_t periph)
{
    RCC->ahbenr &= ~periph;
}

void rcc_apb1_clock_enable(rcc_apb1_periph_mask_t periph)
{
    RCC->apb1enr |= periph;
}

void rcc_apb1_clock_disable(rcc_apb1_periph_mask_t periph)
{
    RCC->apb1enr &= ~periph;
}

void rcc_apb2_clock_enable(rcc_apb2_periph_mask_t periph)
{
    RCC->apb2enr |= periph;
}

void rcc_apb2_clock_disable(rcc_apb2_periph_mask_t periph)
{
    RCC->apb2enr &= ~periph;
}

void rcc_ahb_reset_enable(rcc_ahb_periph_mask_t periph)
{
    RCC->ahbrstr |= periph;
}

void rcc_ahb_reset_disable(rcc_ahb_periph_mask_t periph)
{
    RCC->ahbrstr &= ~periph;
}

void rcc_apb1_reset_enable(rcc_apb1_periph_mask_t periph)
{
    RCC->apb1rstr |= periph;
}

void rcc_apb1_reset_disable(rcc_apb1_periph_mask_t periph)
{
    RCC->apb1rstr &= ~periph;
}

void rcc_apb2_reset_enable(rcc_apb2_periph_mask_t periph)
{
    RCC->apb2rstr |= periph;
}

void rcc_apb2_reset_disable(rcc_apb2_periph_mask_t periph)
{
    RCC->apb2rstr &= ~periph;
}

bool rcc_flag_get(rcc_flag_t flag)
{
    uint32_t reg_id;
    uint32_t bit_pos;
    uint32_t reg_val;

    MH_ASSERT(RCC_FLAG_VALID(flag));

    reg_id  = ((uint32_t)flag) >> RCC_FLAG_REG_SHIFT;
    bit_pos = ((uint32_t)flag) & RCC_FLAG_BIT_MASK;

    switch (reg_id) {
    case RCC_FLAG_REG_CR:
        reg_val = RCC->cr;
        break;
    case RCC_FLAG_REG_BDCR:
        reg_val = RCC->bdcr;
        break;
    case RCC_FLAG_REG_CSR:
        reg_val = RCC->csr;
        break;
    default:
        reg_val = RCC->cr2;
        break;
    }

    return ((reg_val & MH_BIT(bit_pos)) != 0UL);
}

void rcc_flag_wait(rcc_flag_t flag, bool expected)
{
    MH_ASSERT(RCC_FLAG_VALID(flag));

    while (rcc_flag_get(flag) != expected) {
    }
}

void rcc_reset_flags_clear(void)
{
    RCC->csr |= RCC_CSR_RMVF_MASK;
}

void rcc_clock_security_set(bool enable)
{
    MH_REG_MOD(RCC->cr, RCC_CR_CSSON_MASK, enable ? RCC_CR_CSSON_MASK : 0U);
}

void rcc_it_enable_set(rcc_it_mask_t interrupts, bool enable)
{
    MH_ASSERT(RCC_IT_READY_VALID(interrupts));
    uint32_t mask = interrupts << RCC_CIR_IE_POS;
    uint32_t enabled = RCC->cir & RCC_CIR_IE_MASK;

    RCC->cir = enable ? (enabled | mask) : (enabled & ~mask);
}

bool rcc_it_flag_get(rcc_it_mask_t interrupts)
{
    MH_ASSERT(RCC_IT_MASK_VALID(interrupts));
    return (RCC->cir & interrupts) != 0U;
}

void rcc_it_flag_clear(rcc_it_mask_t interrupts)
{
    MH_ASSERT(RCC_IT_MASK_VALID(interrupts));
    RCC->cir = (RCC->cir & RCC_CIR_IE_MASK) | (interrupts << RCC_CIR_CLEAR_POS);
}

void rcc_hsi_trim_set(uint8_t trim)
{
    MH_ASSERT(RCC_HSI_TRIM_VALID(trim));
    MH_REG_MOD(RCC->cr, RCC_CR_HSITRIM_MASK,
               MH_FIELD_PREP(RCC_CR_HSITRIM_MASK, RCC_CR_HSITRIM_POS, trim));
}

void rcc_hsi14_trim_set(uint8_t trim)
{
    MH_ASSERT(RCC_HSI14_TRIM_VALID(trim));
    MH_REG_MOD(RCC->cr2, RCC_CR2_HSI14TRIM_MASK,
               MH_FIELD_PREP(RCC_CR2_HSI14TRIM_MASK, RCC_CR2_HSI14TRIM_POS, trim));
}

void rcc_lse_drive_set(rcc_lse_drive_t drive)
{
    MH_ASSERT(RCC_LSE_DRIVE_VALID(drive));
    MH_REG_MOD(RCC->bdcr, RCC_BDCR_LSEDRV_MASK,
               MH_FIELD_PREP(RCC_BDCR_LSEDRV_MASK, RCC_BDCR_LSEDRV_POS, drive));
}

void rcc_adc_clock_config(rcc_adc_clk_t clock)
{
    MH_ASSERT(RCC_ADC_CLK_VALID(clock));
    MH_ASSERT((RCC->apb2enr & RCC_APB2_ADC1) != 0U);
    MH_ASSERT((ADC1->cr & ADC_CR_ADEN_MASK) == 0U);
    MH_REG_MOD(ADC1->cfgr2, ADC_CFGR2_CKMODE_MASK,
               MH_FIELD_PREP(ADC_CFGR2_CKMODE_MASK, ADC_CFGR2_CKMODE_POS, clock));
    MH_REG_MOD(RCC->cfgr3, RCC_CFGR3_ADCSW_MASK,
               clock == RCC_ADC_CLK_HSI14 ? 0U : RCC_CFGR3_ADCSW_MASK);
}

#ifndef RCC_HSE_STARTUP_TIMEOUT
#define RCC_HSE_STARTUP_TIMEOUT (0x5000UL)
#endif

mh_status_t rcc_hse_startup_wait(void)
{
    uint32_t counter = 0UL;

    while ((!rcc_flag_get(RCC_FLAG_HSERDY)) && (counter < RCC_HSE_STARTUP_TIMEOUT)) {
        counter++;
    }

    return rcc_flag_get(RCC_FLAG_HSERDY) ? MH_OK : MH_ERR_TIMEOUT;
}

void rcc_prediv_set(uint8_t prediv)
{
    uint32_t prediv_bits;

    MH_ASSERT(RCC_PLL_PREDIV_VALID(prediv));

    if (prediv < RCC_PLL_PREDIV_MIN) {
        prediv = RCC_PLL_PREDIV_MIN;
    } else if (prediv > RCC_PLL_PREDIV_MAX) {
        prediv = RCC_PLL_PREDIV_MAX;
    }
    prediv_bits = (uint32_t)(prediv - RCC_PLL_PREDIV_MIN);

    MH_REG_MOD(RCC->cfgr2, RCC_CFGR2_PREDIV_MASK,
               MH_FIELD_PREP(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, prediv_bits));
}
