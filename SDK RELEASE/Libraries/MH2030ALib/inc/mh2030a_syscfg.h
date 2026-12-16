/**
 * @file    mh2030a_syscfg.h
 * @brief   System Configuration Controller (SYSCFG) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_SYSCFG_H
#define MH2030A_SYSCFG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* Parameter validation macros */
#define SYSCFG_EXTI_PORT_VALID(x)                                                    \
    (((x) == SYSCFG_EXTI_PORT_A) || ((x) == SYSCFG_EXTI_PORT_B) ||                   \
     ((x) == SYSCFG_EXTI_PORT_C) || ((x) == SYSCFG_EXTI_PORT_D) ||                   \
     ((x) == SYSCFG_EXTI_PORT_F))
#define SYSCFG_EXTI_PIN_VALID(x)  ((x) <= 15U)
#define SYSCFG_REMAP_VALID(x)                                                        \
    (((x) == SYSCFG_REMAP_FLASH) || ((x) == SYSCFG_REMAP_SYSTEM) ||                  \
     ((x) == SYSCFG_REMAP_SRAM))

/**
 * @brief EXTI GPIO port source selection.
 */
typedef enum {
    SYSCFG_EXTI_PORT_A = 0U, /*!< Port A */
    SYSCFG_EXTI_PORT_B = 1U, /*!< Port B */
    SYSCFG_EXTI_PORT_C = 2U, /*!< Port C */
    SYSCFG_EXTI_PORT_D = 3U, /*!< Port D */
    SYSCFG_EXTI_PORT_F = 5U  /*!< Port F */
} syscfg_exti_port_t;

/**
 * @brief Memory remap mode selection.
 */
typedef enum {
    SYSCFG_REMAP_FLASH  = 0U, /*!< Main Flash memory mapped at 0x00000000 */
    SYSCFG_REMAP_SYSTEM = 1U, /*!< System Flash memory mapped at 0x00000000 */
    SYSCFG_REMAP_SRAM   = 3U  /*!< Embedded SRAM mapped at 0x00000000 */
} syscfg_remap_t;

/* DMA channel remap masks in SYSCFG_CFGR1 (combinable with '|') */
#define SYSCFG_DMA_REMAP_ADC1      MH_BIT(8U)
#define SYSCFG_DMA_REMAP_USART1_TX MH_BIT(9U)
#define SYSCFG_DMA_REMAP_USART1_RX MH_BIT(10U)
#define SYSCFG_DMA_REMAP_TIM16     MH_BIT(11U)
#define SYSCFG_DMA_REMAP_TIM17     MH_BIT(12U)
typedef uint32_t syscfg_dma_remap_mask_t;

/* I2C Fast-Mode Plus drive capability masks in SYSCFG_CFGR1 (combinable with '|') */
#define SYSCFG_I2C_FMP_PB6         MH_BIT(16U)
#define SYSCFG_I2C_FMP_PB7         MH_BIT(17U)
#define SYSCFG_I2C_FMP_PB8         MH_BIT(18U)
#define SYSCFG_I2C_FMP_PB9         MH_BIT(19U)
#define SYSCFG_I2C_FMP_I2C1        MH_BIT(20U)
#define SYSCFG_I2C_FMP_PA9         MH_BIT(22U)
#define SYSCFG_I2C_FMP_PA10        MH_BIT(23U)
typedef uint32_t syscfg_i2c_fmp_mask_t;

/* TIM1 break lockup sources in SYSCFG_CFGR2 (combinable with '|') */
#define SYSCFG_BREAK_LOCKUP        MH_BIT(0U)
#define SYSCFG_BREAK_SRAM_PARITY   MH_BIT(1U)
#define SYSCFG_BREAK_PVD           MH_BIT(2U)
typedef uint32_t syscfg_break_mask_t;

/* SYSCFG status flags (combinable with '|') */
#define SYSCFG_FLAG_SRAM_PE        MH_BIT(8U)
typedef uint32_t syscfg_flag_mask_t;

/**
 * @brief  Reset SYSCFG registers to their default values (preserving memory remap).
 */
void syscfg_deinit(void);

/**
 * @brief  Configure memory mapping at address 0x00000000.
 * @param  mode  Memory remap mode (syscfg_remap_t).
 */
void syscfg_memory_remap_set(syscfg_remap_t mode);

/**
 * @brief  Select the GPIO port source for an EXTI line (0..15).
 * @param  port     GPIO port source (syscfg_exti_port_t).
 * @param  pin_num  EXTI line / pin number (0..15).
 */
void syscfg_exti_line_config(syscfg_exti_port_t port, uint8_t pin_num);

/**
 * @brief  Enable DMA channel remap bits in SYSCFG_CFGR1.
 * @param  remap  Bitmask of SYSCFG_DMA_REMAP_* flags (syscfg_dma_remap_mask_t).
 */
void syscfg_dma_remap_enable(syscfg_dma_remap_mask_t remap);

/**
 * @brief  Disable DMA channel remap bits in SYSCFG_CFGR1.
 * @param  remap  Bitmask of SYSCFG_DMA_REMAP_* flags (syscfg_dma_remap_mask_t).
 */
void syscfg_dma_remap_disable(syscfg_dma_remap_mask_t remap);

/**
 * @brief  Enable I2C Fast-Mode Plus driving capability on selected pins.
 * @param  pins  Bitmask of SYSCFG_I2C_FMP_* flags (syscfg_i2c_fmp_mask_t).
 */
void syscfg_i2c_fmp_enable(syscfg_i2c_fmp_mask_t pins);

/**
 * @brief  Disable I2C Fast-Mode Plus driving capability on selected pins.
 * @param  pins  Bitmask of SYSCFG_I2C_FMP_* flags (syscfg_i2c_fmp_mask_t).
 */
void syscfg_i2c_fmp_disable(syscfg_i2c_fmp_mask_t pins);

/**
 * @brief  Connect selected safety fault sources to the TIM1 break input.
 * @param  source  Bitmask of SYSCFG_BREAK_* flags (syscfg_break_mask_t).
 */
void syscfg_break_enable(syscfg_break_mask_t source);

/**
 * @brief  Check whether the specified SYSCFG status flag is set.
 * @param  flag  Flag bitmask (syscfg_flag_mask_t: SYSCFG_FLAG_*).
 * @retval true if set, false otherwise.
 */
bool syscfg_flag_get(syscfg_flag_mask_t flag);

/**
 * @brief  Clear the specified SYSCFG status flag(s).
 * @param  flag  Flag bitmask (syscfg_flag_mask_t: SYSCFG_FLAG_*).
 */
void syscfg_flag_clear(syscfg_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_SYSCFG_H */
