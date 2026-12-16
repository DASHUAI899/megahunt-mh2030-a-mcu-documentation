/**
 * @file    mh2030a_exti.h
 * @brief   External Interrupt/Event Controller (EXTI) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_EXTI_H
#define MH2030A_EXTI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* Parameter validation macros */
#define EXTI_MODE_VALID(x)                                                           \
    (((x) == EXTI_MODE_INTERRUPT) || ((x) == EXTI_MODE_EVENT))
#define EXTI_TRIGGER_VALID(x)                                                        \
    (((x) == EXTI_TRIG_RISING) || ((x) == EXTI_TRIG_FALLING) ||                      \
     ((x) == EXTI_TRIG_RISING_FALLING))

/* EXTI line bitmasks (combinable with '|') */
#define EXTI_LINE_0       MH_BIT(0U)
#define EXTI_LINE_1       MH_BIT(1U)
#define EXTI_LINE_2       MH_BIT(2U)
#define EXTI_LINE_3       MH_BIT(3U)
#define EXTI_LINE_4       MH_BIT(4U)
#define EXTI_LINE_5       MH_BIT(5U)
#define EXTI_LINE_6       MH_BIT(6U)
#define EXTI_LINE_7       MH_BIT(7U)
#define EXTI_LINE_8       MH_BIT(8U)
#define EXTI_LINE_9       MH_BIT(9U)
#define EXTI_LINE_10      MH_BIT(10U)
#define EXTI_LINE_11      MH_BIT(11U)
#define EXTI_LINE_12      MH_BIT(12U)
#define EXTI_LINE_13      MH_BIT(13U)
#define EXTI_LINE_14      MH_BIT(14U)
#define EXTI_LINE_15      MH_BIT(15U)
#define EXTI_LINE_16      MH_BIT(16U) /*!< PVD output */
#define EXTI_LINE_17      MH_BIT(17U) /*!< RTC alarm */
#define EXTI_LINE_19      MH_BIT(19U) /*!< RTC tamper and timestamp */
#define EXTI_LINE_20      MH_BIT(20U) /*!< RTC wakeup timer */
#define EXTI_LINE_21      MH_BIT(21U) /*!< COMP1 output */
#define EXTI_LINE_22      MH_BIT(22U) /*!< COMP2 output */
#define EXTI_LINE_23      MH_BIT(23U) /*!< I2C1 wakeup */
#define EXTI_LINE_25      MH_BIT(25U) /*!< USART1 wakeup */
#define EXTI_LINE_26      MH_BIT(26U) /*!< USART2 wakeup */
#define EXTI_LINE_27      MH_BIT(27U) /*!< CEC wakeup */
typedef uint32_t exti_line_mask_t;

/**
 * @brief EXTI line operating mode.
 */
typedef enum {
    EXTI_MODE_INTERRUPT = 0U, /*!< Generate NVIC interrupt */
    EXTI_MODE_EVENT     = 1U  /*!< Generate CPU wake-up event */
} exti_mode_t;

/**
 * @brief EXTI edge trigger selection.
 */
typedef enum {
    EXTI_TRIG_RISING         = 0U, /*!< Rising edge trigger */
    EXTI_TRIG_FALLING        = 1U, /*!< Falling edge trigger */
    EXTI_TRIG_RISING_FALLING = 2U  /*!< Both rising and falling edge trigger */
} exti_trigger_t;

/**
 * @brief EXTI line initialization configuration structure.
 */
typedef struct {
    exti_line_mask_t lines;   /*!< Bitmask of EXTI_LINE_* lines */
    exti_mode_t      mode;    /*!< Interrupt or event mode */
    exti_trigger_t   trigger; /*!< Trigger edge selection */
    bool             enable;  /*!< true to enable selected lines, false to mask them */
} exti_cfg_t;

/**
 * @brief  Reset all EXTI registers to their default values.
 */
void exti_deinit(void);

/**
 * @brief  Populate an exti_cfg_t structure with safe default values.
 * @param  cfg  Pointer to the configuration structure.
 */
void exti_cfg_default(exti_cfg_t *cfg);

/**
 * @brief  Configure one or more EXTI lines according to the specified parameters.
 * @param  cfg  Pointer to the configuration structure.
 */
void exti_init(const exti_cfg_t *cfg);

/**
 * @brief  Generate a software interrupt/event on the selected EXTI lines.
 * @param  lines  Bitmask of EXTI_LINE_* lines (exti_line_mask_t).
 */
void exti_sw_trigger(exti_line_mask_t lines);

/**
 * @brief  Check whether the specified EXTI line pending flag is set.
 * @param  line  Single EXTI_LINE_* bitmask (exti_line_mask_t).
 * @retval true if pending, false otherwise.
 */
bool exti_flag_get(exti_line_mask_t line);

/**
 * @brief  Clear pending flag(s) for the selected EXTI lines.
 * @param  lines  Bitmask of EXTI_LINE_* lines (exti_line_mask_t).
 */
void exti_flag_clear(exti_line_mask_t lines);

/**
 * @brief  Check whether the specified EXTI line interrupt is both enabled and pending.
 * @param  line  Single EXTI_LINE_* bitmask (exti_line_mask_t).
 * @retval true if enabled and pending, false otherwise.
 */
bool exti_it_flag_get(exti_line_mask_t line);

/**
 * @brief  Clear interrupt pending flag(s) for the selected EXTI lines.
 * @param  lines  Bitmask of EXTI_LINE_* lines (exti_line_mask_t).
 */
void exti_it_flag_clear(exti_line_mask_t lines);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_EXTI_H */
