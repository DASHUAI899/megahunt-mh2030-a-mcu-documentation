/**
 * @file    mh2030a_dma.c
 * @brief   Direct Memory Access (DMA) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_dma.h"

void dma_deinit(dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));

    if (ch == NULL) {
        return;
    }

    ch->ccr   &= ~DMA_CCR_EN_MASK;
    ch->ccr    = 0UL;
    ch->cndtr  = 0UL;
    ch->cpar   = 0UL;
    ch->cmar   = 0UL;

    if (ch == DMA1_CH1) {
        DMA1->ifcr = DMA1_FLAG_GL1 | DMA1_FLAG_TC1 | DMA1_FLAG_HT1 | DMA1_FLAG_TE1;
    } else if (ch == DMA1_CH2) {
        DMA1->ifcr = DMA1_FLAG_GL2 | DMA1_FLAG_TC2 | DMA1_FLAG_HT2 | DMA1_FLAG_TE2;
    } else if (ch == DMA1_CH3) {
        DMA1->ifcr = DMA1_FLAG_GL3 | DMA1_FLAG_TC3 | DMA1_FLAG_HT3 | DMA1_FLAG_TE3;
    } else if (ch == DMA1_CH4) {
        DMA1->ifcr = DMA1_FLAG_GL4 | DMA1_FLAG_TC4 | DMA1_FLAG_HT4 | DMA1_FLAG_TE4;
    } else if (ch == DMA1_CH5) {
        DMA1->ifcr = DMA1_FLAG_GL5 | DMA1_FLAG_TC5 | DMA1_FLAG_HT5 | DMA1_FLAG_TE5;
    }
}

void dma_cfg_default(dma_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->periph_addr  = 0UL;
    cfg->mem_addr     = 0UL;
    cfg->count        = 0U;
    cfg->dir          = DMA_DIR_PERIPH_TO_MEM;
    cfg->periph_width = DMA_WIDTH_8BIT;
    cfg->mem_width    = DMA_WIDTH_8BIT;
    cfg->periph_inc   = false;
    cfg->mem_inc      = false;
    cfg->circular     = false;
    cfg->priority     = DMA_PRIO_LOW;
}

void dma_init(dma_ch_reg_t *ch, const dma_cfg_t *cfg)
{
    uint32_t ccr = 0UL;

    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);

    if ((ch == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(DMA_DIR_VALID(cfg->dir));
    MH_ASSERT(DMA_WIDTH_VALID(cfg->periph_width));
    MH_ASSERT(DMA_WIDTH_VALID(cfg->mem_width));
    MH_ASSERT(DMA_PRIO_VALID(cfg->priority));

    if (cfg->dir == DMA_DIR_MEM_TO_PERIPH) {
        ccr |= DMA_CCR_DIR_MASK;
    } else if (cfg->dir == DMA_DIR_MEM_TO_MEM) {
        ccr |= DMA_CCR_MEM2MEM_MASK;
    }

    if (cfg->circular) {
        ccr |= DMA_CCR_CIRC_MASK;
    }
    if (cfg->periph_inc) {
        ccr |= DMA_CCR_PINC_MASK;
    }
    if (cfg->mem_inc) {
        ccr |= DMA_CCR_MINC_MASK;
    }

    ccr |= MH_FIELD_PREP(DMA_CCR_PSIZE_MASK, DMA_CCR_PSIZE_POS, cfg->periph_width);
    ccr |= MH_FIELD_PREP(DMA_CCR_MSIZE_MASK, DMA_CCR_MSIZE_POS, cfg->mem_width);
    ccr |= MH_FIELD_PREP(DMA_CCR_PL_MASK, DMA_CCR_PL_POS, cfg->priority);

    MH_REG_MOD(ch->ccr,
               DMA_CCR_DIR_MASK | DMA_CCR_CIRC_MASK | DMA_CCR_PINC_MASK | DMA_CCR_MINC_MASK |
                   DMA_CCR_PSIZE_MASK | DMA_CCR_MSIZE_MASK | DMA_CCR_PL_MASK |
                   DMA_CCR_MEM2MEM_MASK,
               ccr);

    ch->cndtr = cfg->count;
    ch->cpar  = cfg->periph_addr;
    ch->cmar  = cfg->mem_addr;
}

void dma_enable(dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->ccr |= DMA_CCR_EN_MASK;
}

void dma_disable(dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->ccr &= ~DMA_CCR_EN_MASK;
}

void dma_count_set(dma_ch_reg_t *ch, uint16_t count)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->cndtr = count;
}

uint16_t dma_count_get(const dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    return (uint16_t)ch->cndtr;
}

void dma_remap_set(dma_reg_t *dma, uint8_t channel_index, uint8_t remap_code)
{
    uint32_t shift;

    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_CH_INDEX_VALID(channel_index));
    MH_ASSERT(DMA_REMAP_CODE_VALID(remap_code));

    if ((dma == NULL) || !DMA_CH_INDEX_VALID(channel_index)) {
        return;
    }

    shift = (uint32_t)(channel_index - 1U) * DMA_RMPCR_FIELD_WIDTH;
    MH_REG_MOD(dma->rmpcr, DMA_RMPCR_FIELD_MASK << shift,
               (((uint32_t)remap_code) & DMA_RMPCR_FIELD_MASK) << shift);
}

void dma_it_enable(dma_ch_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(DMA_IT_MASK_VALID(it_mask));
    ch->ccr |= it_mask;
}

void dma_it_disable(dma_ch_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(DMA_IT_MASK_VALID(it_mask));
    ch->ccr &= ~it_mask;
}

bool dma_flag_get(const dma_reg_t *dma, dma_flag_mask_t flag)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_FLAG_MASK_VALID(flag));
    return ((dma->isr & flag) != 0UL);
}

void dma_flag_clear(dma_reg_t *dma, dma_flag_mask_t flags)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_FLAG_MASK_VALID(flags));
    dma->ifcr = flags;
}

bool dma_it_flag_get(const dma_reg_t *dma, const dma_ch_reg_t *ch, dma_flag_mask_t it_flag)
{
    uint32_t shift;
    uint32_t ch_isr;
    uint32_t ch_ccr;
    uint32_t enabled_mask = 0UL;

    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(DMA_FLAG_MASK_VALID(it_flag));

    if (ch == DMA1_CH1) {
        shift = 0U;
    } else if (ch == DMA1_CH2) {
        shift = 4U;
    } else if (ch == DMA1_CH3) {
        shift = 8U;
    } else if (ch == DMA1_CH4) {
        shift = 12U;
    } else if (ch == DMA1_CH5) {
        shift = 16U;
    } else {
        return false;
    }

    ch_isr = (dma->isr & it_flag) >> shift;
    ch_ccr = ch->ccr;

    if ((ch_ccr & DMA_CCR_TCIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_TC1 | DMA1_FLAG_GL1);
    }
    if ((ch_ccr & DMA_CCR_HTIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_HT1 | DMA1_FLAG_GL1);
    }
    if ((ch_ccr & DMA_CCR_TEIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_TE1 | DMA1_FLAG_GL1);
    }

    return ((ch_isr & enabled_mask) != 0UL);
}

void dma_it_flag_clear(dma_reg_t *dma, dma_flag_mask_t it_flags)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_FLAG_MASK_VALID(it_flags));
    dma->ifcr = it_flags;
}

/* Each mask lists the CxS values documented for the corresponding xC channel. */
#define DMA_XC_COMMON_CODES (MH_BIT(DMA_REMAP_DEFAULT) | MH_BIT(DMA_REMAP_USART1) | \
                             MH_BIT(DMA_REMAP_USART2) | MH_BIT(DMA_REMAP_USART3) | \
                             MH_BIT(DMA_REMAP_USART4) | MH_BIT(DMA_REMAP_USART5) | \
                             MH_BIT(DMA_REMAP_USART6))

bool dma_remap_xc_valid(uint8_t channel_index, dma_remap_code_t code)
{
    static const uint16_t valid_codes[] = {
        DMA_XC_COMMON_CODES | MH_BIT(DMA_REMAP_ADC_CH1) | MH_BIT(DMA_REMAP_TIM17_CH1_UP_CH1_CH2),
        DMA_XC_COMMON_CODES | MH_BIT(DMA_REMAP_ADC_CH2) | MH_BIT(DMA_REMAP_I2C1_TX_CH2) |
            MH_BIT(DMA_REMAP_SPI1_RX_CH2) | MH_BIT(DMA_REMAP_TIM1_CH1_CH2) |
            MH_BIT(DMA_REMAP_TIM17_CH1_UP_CH1_CH2),
        DMA_XC_COMMON_CODES | MH_BIT(DMA_REMAP_TIM6_UP_CH3) | MH_BIT(DMA_REMAP_I2C1_RX_CH3) |
            MH_BIT(DMA_REMAP_SPI1_TX_CH3) | MH_BIT(DMA_REMAP_TIM1_CH2_CH3) |
            MH_BIT(DMA_REMAP_TIM2_CH2_CH3) | MH_BIT(DMA_REMAP_TIM16_CH1_UP_CH3_CH4),
        DMA_XC_COMMON_CODES | MH_BIT(DMA_REMAP_TIM7_UP_CH4) | MH_BIT(DMA_REMAP_I2C2_TX_CH4) |
            MH_BIT(DMA_REMAP_SPI2_RX_CH4) | MH_BIT(DMA_REMAP_TIM2_CH4_CH4) |
            MH_BIT(DMA_REMAP_TIM3_CH1_TRIG_CH4) | MH_BIT(DMA_REMAP_TIM16_CH1_UP_CH3_CH4),
        DMA_XC_COMMON_CODES | MH_BIT(DMA_REMAP_I2C2_RX_CH5) | MH_BIT(DMA_REMAP_SPI2_TX_CH5) |
            MH_BIT(DMA_REMAP_TIM1_CH3_CH5)
    };

    return DMA_CH_INDEX_VALID(channel_index) && ((uint32_t)code <= DMA_REMAP_USART6) &&
           ((valid_codes[channel_index - 1U] & MH_BIT(code)) != 0U);
}


mh_status_t dma_remap_xc_set(dma_reg_t *dma, uint8_t channel_index, dma_remap_code_t code)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(dma_remap_xc_valid(channel_index, code));
    static dma_ch_reg_t *const channels[] = { DMA1_CH1, DMA1_CH2, DMA1_CH3, DMA1_CH4, DMA1_CH5 };

    if (!DMA_INSTANCE_VALID(dma) || !dma_remap_xc_valid(channel_index, code)) {
        return MH_ERR_PARAM;
    }
    if ((channels[channel_index - 1U]->ccr & DMA_CCR_EN_MASK) != 0U) {
        return MH_ERR_BUSY;
    }
    dma_remap_set(dma, channel_index, (uint8_t)code);
    return MH_OK;
}
