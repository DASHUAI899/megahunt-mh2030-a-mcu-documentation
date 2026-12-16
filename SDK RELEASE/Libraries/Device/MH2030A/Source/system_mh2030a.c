/**
 * @file    system_mh2030a.c
 * @brief   CMSIS Cortex-M0 system initialization implementation for MH2030A series MCUs.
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

#include "mh2030a.h"

#define RCC_PLLMUL_LOW_MAX_CODE (16U)
#define RCC_PLLMUL_LOW_OFFSET   (2U)
#define RCC_PLLMUL_HIGH_OFFSET  (1U)

uint32_t SystemCoreClock = HSI_VALUE;

static const uint8_t s_ahb_presc_shift[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

void SystemInit(void)
{
    /* Enable internal HSI oscillator */
    RCC->cr |= RCC_CR_HSION_MASK;

    /* Reset SW, HPRE, PPRE, ADCPRE, MCOSEL, MCOPRE and PLLNODIV */
    RCC->cfgr &= RCC_CFGR_RESET_MASK;

    /* Disable HSE, CSS and PLL */
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_CSSON_MASK | RCC_CR_PLLON_MASK);

    /* Clear HSE bypass */
    RCC->cr &= ~RCC_CR_HSEBYP_MASK;

    /* Reset PLLSRC, PLLXTPRE and PLLMUL */
    RCC->cfgr &= ~(RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLXTPRE_MASK | RCC_CFGR_PLLMUL_MASK);

    /* Reset PREDIV1 */
    RCC->cfgr2 &= ~RCC_CFGR2_PREDIV_MASK;

    /* Reset peripheral clock selection bits */
    RCC->cfgr3 &= RCC_CFGR3_RESET_MASK;

    /* Disable HSI14 */
    RCC->cr2 &= ~RCC_CR2_HSI14ON_MASK;

    /* Disable all RCC interrupts */
    RCC->cir = 0UL;

    SystemCoreClock = HSI_VALUE;
}

void SystemCoreClockUpdate(void)
{
    uint32_t sws = MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
    uint32_t sysclk;
    uint32_t hpre_idx;

    switch (sws) {
    case RCC_CFGR_SWS_HSI:
        sysclk = HSI_VALUE;
        break;
    case RCC_CFGR_SWS_HSE:
        sysclk = HSE_VALUE;
        break;
    case RCC_CFGR_SWS_PLL: {
        uint32_t pllmul_bits = MH_FIELD_GET(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, RCC->cfgr);
        uint32_t pllmul      = (pllmul_bits < RCC_PLLMUL_LOW_MAX_CODE)
                                   ? (pllmul_bits + RCC_PLLMUL_LOW_OFFSET)
                                   : (pllmul_bits + RCC_PLLMUL_HIGH_OFFSET);
        uint32_t pllsrc      = RCC->cfgr & RCC_CFGR_PLLSRC_MASK;
        uint32_t prediv      = MH_FIELD_GET(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, RCC->cfgr2) + 1UL;

        if (pllsrc == RCC_CFGR_PLLSRC_HSI_DIV2) {
            sysclk = (HSI_VALUE >> 1U) * pllmul;
        } else if (pllsrc == RCC_CFGR_PLLSRC_HSI_PREDIV) {
            sysclk = (HSI_VALUE / prediv) * pllmul;
        } else {
            sysclk = (HSE_VALUE / prediv) * pllmul;
        }
        break;
    }
    default:
        sysclk = HSI_VALUE;
        break;
    }

    hpre_idx        = MH_FIELD_GET(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, RCC->cfgr);
    SystemCoreClock = sysclk >> s_ahb_presc_shift[hpre_idx];
}
