/**
 * @file    mh2030a_wwdg.c
 * @brief   Window Watchdog (WWDG) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_wwdg.h"
#include "mh2030a_rcc.h"

void wwdg_deinit(void)
{
    rcc_apb1_reset_enable(RCC_APB1_WWDG);
    rcc_apb1_reset_disable(RCC_APB1_WWDG);
}

void wwdg_prescaler_set(wwdg_prescaler_t prescaler)
{
    MH_ASSERT(WWDG_PRESCALER_VALID(prescaler));
    MH_REG_MOD(WWDG->cfr, WWDG_CFR_WDGTB_MASK,
               MH_FIELD_PREP(WWDG_CFR_WDGTB_MASK, WWDG_CFR_WDGTB_POS, prescaler));
}

void wwdg_window_set(uint8_t window)
{
    MH_ASSERT(WWDG_WINDOW_VALID(window));
    MH_REG_MOD(WWDG->cfr, WWDG_CFR_W_MASK, ((uint32_t)window) & WWDG_CFR_W_MASK);
}

void wwdg_counter_set(uint8_t counter)
{
    MH_ASSERT(WWDG_COUNTER_VALID(counter));
    WWDG->cr = ((uint32_t)counter) & WWDG_CR_T_MASK;
}

void wwdg_enable(uint8_t counter)
{
    MH_ASSERT(WWDG_COUNTER_VALID(counter));
    WWDG->cr = WWDG_CR_WDGA_MASK | (((uint32_t)counter) & WWDG_CR_T_MASK);
}

void wwdg_it_enable(void)
{
    WWDG->cfr |= WWDG_CFR_EWI_MASK;
}

bool wwdg_flag_get(void)
{
    return ((WWDG->sr & WWDG_SR_EWIF_MASK) != 0UL);
}

void wwdg_flag_clear(void)
{
    WWDG->sr = 0UL;
}
