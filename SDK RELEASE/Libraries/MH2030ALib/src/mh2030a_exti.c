/**
 * @file    mh2030a_exti.c
 * @brief   External Interrupt/Event Controller (EXTI) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_exti.h"

void exti_deinit(void)
{
    EXTI->imr  = EXTI_IMR_RESET_VAL;
    EXTI->emr  = 0UL;
    EXTI->rtsr = 0UL;
    EXTI->ftsr = 0UL;
    EXTI->pr   = EXTI_PR_CLEAR_ALL_MASK;
}

void exti_cfg_default(exti_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->lines   = 0UL;
    cfg->mode    = EXTI_MODE_INTERRUPT;
    cfg->trigger = EXTI_TRIG_FALLING;
    cfg->enable  = false;
}

void exti_init(const exti_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(EXTI_MODE_VALID(cfg->mode));
    MH_ASSERT(EXTI_TRIGGER_VALID(cfg->trigger));

    EXTI->imr  &= ~cfg->lines;
    EXTI->emr  &= ~cfg->lines;
    EXTI->rtsr &= ~cfg->lines;
    EXTI->ftsr &= ~cfg->lines;

    if (!cfg->enable) {
        return;
    }

    if (cfg->mode == EXTI_MODE_INTERRUPT) {
        EXTI->imr |= cfg->lines;
    } else {
        EXTI->emr |= cfg->lines;
    }

    if ((cfg->trigger == EXTI_TRIG_RISING) || (cfg->trigger == EXTI_TRIG_RISING_FALLING)) {
        EXTI->rtsr |= cfg->lines;
    }
    if ((cfg->trigger == EXTI_TRIG_FALLING) || (cfg->trigger == EXTI_TRIG_RISING_FALLING)) {
        EXTI->ftsr |= cfg->lines;
    }
}

void exti_sw_trigger(exti_line_mask_t lines)
{
    EXTI->swier |= lines;
}

bool exti_flag_get(exti_line_mask_t line)
{
    return ((EXTI->pr & line) != 0UL);
}

void exti_flag_clear(exti_line_mask_t lines)
{
    EXTI->pr = lines;
}

bool exti_it_flag_get(exti_line_mask_t line)
{
    return (((EXTI->pr & line) != 0UL) && ((EXTI->imr & line) != 0UL));
}

void exti_it_flag_clear(exti_line_mask_t lines)
{
    EXTI->pr = lines;
}
