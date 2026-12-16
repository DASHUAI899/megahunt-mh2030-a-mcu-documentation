/**
 * @file    mh2030a_syscfg.c
 * @brief   System Configuration Controller (SYSCFG) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_syscfg.h"

#define SYSCFG_EXTICR_PIN_SHIFT (2U)
#define SYSCFG_EXTICR_PIN_MASK  (0x03U)

void syscfg_deinit(void)
{
    uint32_t i;

    SYSCFG->cfgr1 &= SYSCFG_CFGR1_MEM_MODE_MASK;
    for (i = 0U; i < SYSCFG_EXTICR_REG_COUNT; i++) {
        SYSCFG->exticr[i] = 0UL;
    }
    SYSCFG->cfgr2 |= SYSCFG_FLAG_SRAM_PE;
}

void syscfg_memory_remap_set(syscfg_remap_t mode)
{
    MH_ASSERT(SYSCFG_REMAP_VALID(mode));

    MH_REG_MOD(SYSCFG->cfgr1, SYSCFG_CFGR1_MEM_MODE_MASK,
               MH_FIELD_PREP(SYSCFG_CFGR1_MEM_MODE_MASK, SYSCFG_CFGR1_MEM_MODE_POS, mode));
}

void syscfg_exti_line_config(syscfg_exti_port_t port, uint8_t pin_num)
{
    uint32_t idx;
    uint32_t shift;

    MH_ASSERT(SYSCFG_EXTI_PORT_VALID(port));
    MH_ASSERT(SYSCFG_EXTI_PIN_VALID(pin_num));

    idx   = (uint32_t)(pin_num >> SYSCFG_EXTICR_PIN_SHIFT);
    shift = (uint32_t)((pin_num & SYSCFG_EXTICR_PIN_MASK) * SYSCFG_EXTICR_FIELD_WIDTH);

    if (idx < SYSCFG_EXTICR_REG_COUNT) {
        MH_REG_MOD(SYSCFG->exticr[idx], SYSCFG_EXTICR_FIELD_MASK << shift,
                   ((uint32_t)port) << shift);
    }
}

void syscfg_dma_remap_enable(syscfg_dma_remap_mask_t remap)
{
    SYSCFG->cfgr1 |= remap;
}

void syscfg_dma_remap_disable(syscfg_dma_remap_mask_t remap)
{
    SYSCFG->cfgr1 &= ~remap;
}

void syscfg_i2c_fmp_enable(syscfg_i2c_fmp_mask_t pins)
{
    SYSCFG->cfgr1 |= pins;
}

void syscfg_i2c_fmp_disable(syscfg_i2c_fmp_mask_t pins)
{
    SYSCFG->cfgr1 &= ~pins;
}

void syscfg_break_enable(syscfg_break_mask_t source)
{
    SYSCFG->cfgr2 |= source;
}

bool syscfg_flag_get(syscfg_flag_mask_t flag)
{
    return ((SYSCFG->cfgr2 & flag) != 0UL);
}

void syscfg_flag_clear(syscfg_flag_mask_t flag)
{
    SYSCFG->cfgr2 |= flag;
}
