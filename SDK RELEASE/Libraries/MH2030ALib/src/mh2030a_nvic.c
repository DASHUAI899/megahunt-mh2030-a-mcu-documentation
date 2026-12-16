/**
 * @file    mh2030a_nvic.c
 * @brief   NVIC and SysTick helper driver implementation for MH2030A series MCUs.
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

#include "mh2030a_nvic.h"

#define NVIC_PRIORITY_MASK ((1U << __NVIC_PRIO_BITS) - 1U)
#define NVIC_LP_ALL_MASK   (NVIC_LP_SEVONPEND | NVIC_LP_SLEEPDEEP | NVIC_LP_SLEEPONEXIT)

void nvic_irq_enable(IRQn_Type irqn, uint8_t priority)
{
    MH_ASSERT(NVIC_PRIORITY_VALID(priority));

    NVIC_SetPriority(irqn, (uint32_t)(priority & NVIC_PRIORITY_MASK));
    NVIC_EnableIRQ(irqn);
}

void nvic_irq_disable(IRQn_Type irqn)
{
    NVIC_DisableIRQ(irqn);
}

void nvic_lowpower_config(nvic_lp_mask_t lp_mode, bool enable)
{
    MH_ASSERT((((uint32_t)lp_mode) & ~((uint32_t)NVIC_LP_ALL_MASK)) == 0UL);

    if (enable) {
        SCB->SCR |= (uint32_t)lp_mode;
    } else {
        SCB->SCR &= ~(uint32_t)lp_mode;
    }
}

void systick_clock_source_set(systick_clk_src_t source)
{
    MH_ASSERT(SYSTICK_CLK_SRC_VALID(source));

    if (source == SYSTICK_CLK_HCLK) {
        SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;
    } else {
        SysTick->CTRL &= ~SysTick_CTRL_CLKSOURCE_Msk;
    }
}
