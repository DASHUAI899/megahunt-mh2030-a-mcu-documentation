/**
 * @file    mh2030a_iwdg.c
 * @brief   Independent Watchdog (IWDG) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_iwdg.h"

#define IWDG_KEY_UNLOCK (0x5555UL)
#define IWDG_KEY_LOCK   (0x0000UL)
#define IWDG_KEY_RELOAD (0xAAAAUL)
#define IWDG_KEY_ENABLE (0xCCCCUL)

void iwdg_write_access_enable(void)
{
    IWDG->kr = IWDG_KEY_UNLOCK;
}

void iwdg_write_access_disable(void)
{
    IWDG->kr = IWDG_KEY_LOCK;
}

void iwdg_prescaler_set(iwdg_prescaler_t prescaler)
{
    MH_ASSERT(IWDG_PRESCALER_VALID(prescaler));
    IWDG->pr = (uint32_t)prescaler;
}

void iwdg_reload_set(uint16_t reload)
{
    MH_ASSERT(IWDG_RELOAD_VALID(reload));
    IWDG->rlr = (uint32_t)(reload & IWDG_RLR_MAX);
}

void iwdg_window_set(uint16_t window)
{
    MH_ASSERT(IWDG_WINDOW_VALID(window));
    IWDG->winr = (uint32_t)(window & IWDG_WINR_MAX);
}

void iwdg_reload(void)
{
    IWDG->kr = IWDG_KEY_RELOAD;
}

void iwdg_enable(void)
{
    IWDG->kr = IWDG_KEY_ENABLE;
}

bool iwdg_flag_get(iwdg_flag_mask_t flag)
{
    MH_ASSERT(IWDG_FLAG_MASK_VALID(flag));
    return ((IWDG->sr & flag) != 0UL);
}
