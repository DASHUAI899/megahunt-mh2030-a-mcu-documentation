/**
 * @file    mh2030a_divsqrt.c
 * @brief   Hardware divider and square-root (DIVSQRT) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_divsqrt.h"

void divsqrt_mode_set(divsqrt_mode_t mode)
{
    MH_ASSERT(DIVSQRT_MODE_VALID(mode));

    if (mode == DIVSQRT_MODE_UNSIGNED) {
        DIVSQRT->divcr |= DIVSQRT_CR_UNSIGNED_MASK;
    } else {
        DIVSQRT->divcr &= ~DIVSQRT_CR_UNSIGNED_MASK;
    }
}

void divsqrt_dividend_set(int32_t dividend)
{
    DIVSQRT->dividend = (uint32_t)dividend;
}

void divsqrt_divisor_set(int32_t divisor)
{
    DIVSQRT->divisor = (uint32_t)divisor;
}

int32_t divsqrt_quotient_get(void)
{
    return (int32_t)DIVSQRT->divres;
}

int32_t divsqrt_remainder_get(void)
{
    uint16_t raw = (uint16_t)(DIVSQRT->remainder & DIVSQRT_REMAINDER_MASK);

    if ((DIVSQRT->divcr & DIVSQRT_CR_UNSIGNED_MASK) != 0UL) {
        return (int32_t)raw;
    }

    /* Hardware remainder register is 16-bit; sign-extend in signed division mode */
    return (int32_t)(int16_t)raw;
}

void divsqrt_radicand_set(uint32_t radicand)
{
    DIVSQRT->radicand = radicand;
}

uint32_t divsqrt_sqrt_get(void)
{
    return DIVSQRT->sqrtres;
}

void divsqrt_it_enable(divsqrt_it_mask_t it_mask)
{
    MH_ASSERT(DIVSQRT_IT_MASK_VALID(it_mask));
    DIVSQRT->divcr |= it_mask;
}

void divsqrt_it_disable(divsqrt_it_mask_t it_mask)
{
    MH_ASSERT(DIVSQRT_IT_MASK_VALID(it_mask));
    DIVSQRT->divcr &= ~it_mask;
}

bool divsqrt_flag_get(divsqrt_flag_mask_t flag)
{
    MH_ASSERT(DIVSQRT_FLAG_MASK_VALID(flag));
    return ((DIVSQRT->divsr & flag) != 0UL);
}

void divsqrt_flag_clear(divsqrt_flag_mask_t flag)
{
    MH_ASSERT(DIVSQRT_FLAG_MASK_VALID(flag));
    DIVSQRT->divsr = flag;
}
