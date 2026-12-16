/**
 * @file    mh2030a_dma.h
 * @brief   Direct Memory Access (DMA) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_DMA_H
#define MH2030A_DMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* DMA channel interrupt enable bitmasks */
#define DMA_IT_TC            DMA_CCR_TCIE_MASK
#define DMA_IT_HT            DMA_CCR_HTIE_MASK
#define DMA_IT_TE            DMA_CCR_TEIE_MASK
typedef uint32_t dma_it_mask_t;

/* DMA1 status / clear flag bitmasks */
#define DMA1_FLAG_GL1        MH_BIT(0U)
#define DMA1_FLAG_TC1        MH_BIT(1U)
#define DMA1_FLAG_HT1        MH_BIT(2U)
#define DMA1_FLAG_TE1        MH_BIT(3U)
#define DMA1_FLAG_GL2        MH_BIT(4U)
#define DMA1_FLAG_TC2        MH_BIT(5U)
#define DMA1_FLAG_HT2        MH_BIT(6U)
#define DMA1_FLAG_TE2        MH_BIT(7U)
#define DMA1_FLAG_GL3        MH_BIT(8U)
#define DMA1_FLAG_TC3        MH_BIT(9U)
#define DMA1_FLAG_HT3        MH_BIT(10U)
#define DMA1_FLAG_TE3        MH_BIT(11U)
#define DMA1_FLAG_GL4        MH_BIT(12U)
#define DMA1_FLAG_TC4        MH_BIT(13U)
#define DMA1_FLAG_HT4        MH_BIT(14U)
#define DMA1_FLAG_TE4        MH_BIT(15U)
#define DMA1_FLAG_GL5        MH_BIT(16U)
#define DMA1_FLAG_TC5        MH_BIT(17U)
#define DMA1_FLAG_HT5        MH_BIT(18U)
#define DMA1_FLAG_TE5        MH_BIT(19U)
typedef uint32_t dma_flag_mask_t;

typedef enum {
    DMA_DIR_PERIPH_TO_MEM = 0U,
    DMA_DIR_MEM_TO_PERIPH = 1U,
    DMA_DIR_MEM_TO_MEM    = 2U
} dma_dir_t;

typedef enum {
    DMA_WIDTH_8BIT  = 0U,
    DMA_WIDTH_16BIT = 1U,
    DMA_WIDTH_32BIT = 2U
} dma_width_t;

typedef enum {
    DMA_PRIO_LOW       = 0U,
    DMA_PRIO_MEDIUM    = 1U,
    DMA_PRIO_HIGH      = 2U,
    DMA_PRIO_VERY_HIGH = 3U
} dma_prio_t;

typedef struct {
    uint32_t    periph_addr;
    uint32_t    mem_addr;
    uint16_t    count;
    dma_dir_t   dir;
    dma_width_t periph_width;
    dma_width_t mem_width;
    bool        periph_inc;
    bool        mem_inc;
    bool        circular;
    dma_prio_t  priority;
} dma_cfg_t;

/* Parameter validation macros */
#define DMA_INSTANCE_VALID(x) ((x) == DMA1)
#define DMA_CHANNEL_VALID(x)                                                                       \
    (((x) == DMA1_CH1) || ((x) == DMA1_CH2) || ((x) == DMA1_CH3) || ((x) == DMA1_CH4) ||           \
     ((x) == DMA1_CH5))
#define DMA_DIR_VALID(x)                                                                           \
    (((x) == DMA_DIR_PERIPH_TO_MEM) || ((x) == DMA_DIR_MEM_TO_PERIPH) ||                           \
     ((x) == DMA_DIR_MEM_TO_MEM))
#define DMA_WIDTH_VALID(x)                                                                         \
    (((x) == DMA_WIDTH_8BIT) || ((x) == DMA_WIDTH_16BIT) || ((x) == DMA_WIDTH_32BIT))
#define DMA_PRIO_VALID(x)                                                                          \
    (((x) == DMA_PRIO_LOW) || ((x) == DMA_PRIO_MEDIUM) || ((x) == DMA_PRIO_HIGH) ||                \
     ((x) == DMA_PRIO_VERY_HIGH))
#define DMA_CH_INDEX_VALID(x)   (((x) >= 1U) && ((x) <= 5U))
#define DMA_REMAP_CODE_VALID(x) ((x) <= 15U)
#define DMA_IT_MASK_VALID(x)    (((x) != 0UL) && (((x) & ~(DMA_IT_TC | DMA_IT_HT | DMA_IT_TE)) == 0UL))
#define DMA_FLAG_MASK_VALID(x)                                                                     \
    (((x) != 0UL) &&                                                                               \
     (((x) & ~(DMA1_FLAG_GL1 | DMA1_FLAG_TC1 | DMA1_FLAG_HT1 | DMA1_FLAG_TE1 | DMA1_FLAG_GL2 |     \
               DMA1_FLAG_TC2 | DMA1_FLAG_HT2 | DMA1_FLAG_TE2 | DMA1_FLAG_GL3 | DMA1_FLAG_TC3 |     \
               DMA1_FLAG_HT3 | DMA1_FLAG_TE3 | DMA1_FLAG_GL4 | DMA1_FLAG_TC4 | DMA1_FLAG_HT4 |     \
               DMA1_FLAG_TE4 | DMA1_FLAG_GL5 | DMA1_FLAG_TC5 | DMA1_FLAG_HT5 | DMA1_FLAG_TE5)) ==  \
      0UL))

/**
 * @brief  Reset a DMA channel's registers and clear its pending interrupt flags.
 * @param  ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_deinit(dma_ch_reg_t *ch);

/**
 * @brief  Populate a DMA configuration structure with default values.
 * @param  cfg  Pointer to the configuration structure to initialize.
 */
void dma_cfg_default(dma_cfg_t *cfg);

/**
 * @brief  Configure a DMA channel according to the specified parameters.
 * @param  ch   DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param  cfg  Pointer to the DMA channel configuration structure.
 */
void dma_init(dma_ch_reg_t *ch, const dma_cfg_t *cfg);

/**
 * @brief  Enable the specified DMA channel.
 * @param  ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_enable(dma_ch_reg_t *ch);

/**
 * @brief  Disable the specified DMA channel.
 * @param  ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_disable(dma_ch_reg_t *ch);

/**
 * @brief  Set the number of data items to transfer on a disabled DMA channel.
 * @param  ch     DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param  count  Number of data transfers (0..65535).
 */
void dma_count_set(dma_ch_reg_t *ch, uint16_t count);

/**
 * @brief  Read the remaining number of data items to transfer.
 * @param  ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @retval Remaining data transfer count.
 */
uint16_t dma_count_get(const dma_ch_reg_t *ch);

/**
 * @brief  Configure the peripheral request remap code for a DMA channel.
 * @param  dma            DMA controller instance (DMA1).
 * @param  channel_index  1-based channel index (1..5).
 * @param  remap_code     4-bit remap selection code (0..15).
 */
void dma_remap_set(dma_reg_t *dma, uint8_t channel_index, uint8_t remap_code);

/**
 * @brief  Enable one or more DMA channel interrupts.
 * @param  ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param  it_mask  Bitmask of DMA_IT_* flags.
 */
void dma_it_enable(dma_ch_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief  Disable one or more DMA channel interrupts.
 * @param  ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param  it_mask  Bitmask of DMA_IT_* flags.
 */
void dma_it_disable(dma_ch_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief  Check whether the specified DMA status flag is set.
 * @param  dma   DMA controller instance (DMA1).
 * @param  flag  Bitmask of DMA1_FLAG_* flags to test.
 * @retval true if any specified flag is set, false otherwise.
 */
bool dma_flag_get(const dma_reg_t *dma, dma_flag_mask_t flag);

/**
 * @brief  Clear one or more DMA status flags.
 * @param  dma    DMA controller instance (DMA1).
 * @param  flags  Bitmask of DMA1_FLAG_* flags to clear.
 */
void dma_flag_clear(dma_reg_t *dma, dma_flag_mask_t flags);

/**
 * @brief  Check whether the specified DMA interrupt flag is pending and enabled on the channel.
 * @param  dma      DMA controller instance (DMA1).
 * @param  ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param  it_flag  Bitmask of DMA1_FLAG_* flags for the specified channel.
 * @retval true if any specified flag is set and its corresponding interrupt is enabled.
 */
bool dma_it_flag_get(const dma_reg_t *dma, const dma_ch_reg_t *ch, dma_flag_mask_t it_flag);

/**
 * @brief  Clear one or more DMA interrupt pending flags.
 * @param  dma       DMA controller instance (DMA1).
 * @param  it_flags  Bitmask of DMA1_FLAG_* flags to clear.
 */
void dma_it_flag_clear(dma_reg_t *dma, dma_flag_mask_t it_flags);

/** @brief DMA request select codes for MH2030AxC. Check the channel-specific routing table. */
typedef enum {
    DMA_REMAP_DEFAULT = 0U,
    DMA_REMAP_ADC_CH1 = 1U,
    DMA_REMAP_ADC_CH2 = 1U,
    DMA_REMAP_TIM6_UP_CH3 = 1U,
    DMA_REMAP_TIM7_UP_CH4 = 1U,
    DMA_REMAP_I2C1_TX_CH2 = 2U,
    DMA_REMAP_I2C1_RX_CH3 = 2U,
    DMA_REMAP_I2C2_TX_CH4 = 2U,
    DMA_REMAP_I2C2_RX_CH5 = 2U,
    DMA_REMAP_SPI1_RX_CH2 = 3U,
    DMA_REMAP_SPI1_TX_CH3 = 3U,
    DMA_REMAP_SPI2_RX_CH4 = 3U,
    DMA_REMAP_SPI2_TX_CH5 = 3U,
    DMA_REMAP_TIM1_CH1_CH2 = 4U,
    DMA_REMAP_TIM1_CH2_CH3 = 4U,
    DMA_REMAP_TIM1_CH3_CH5 = 4U,
    DMA_REMAP_TIM2_CH2_CH3 = 5U,
    DMA_REMAP_TIM2_CH4_CH4 = 5U,
    DMA_REMAP_TIM3_CH1_TRIG_CH4 = 6U,
    DMA_REMAP_TIM17_CH1_UP_CH1_CH2 = 7U,
    DMA_REMAP_TIM16_CH1_UP_CH3_CH4 = 7U,
    DMA_REMAP_USART1 = 8U,
    DMA_REMAP_USART2 = 9U,
    DMA_REMAP_USART3 = 10U,
    DMA_REMAP_USART4 = 11U,
    DMA_REMAP_USART5 = 12U,
    DMA_REMAP_USART6 = 13U
} dma_remap_code_t;

/** @brief Test whether the xC request select code is listed for the channel. */
bool dma_remap_xc_valid(uint8_t channel_index, dma_remap_code_t code);

/**
 * @brief Set an xC DMA request selection from the reference manual routing table.
 * @note x8 and xB devices use their fixed channel routing. Disable the channel before changing its request.
 * @return MH_ERR_PARAM for an unsupported channel/code pair or MH_ERR_BUSY if the channel is enabled.
 */
mh_status_t dma_remap_xc_set(dma_reg_t *dma, uint8_t channel_index, dma_remap_code_t code);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_DMA_H */
