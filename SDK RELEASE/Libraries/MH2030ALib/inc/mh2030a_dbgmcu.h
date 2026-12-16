/**
 * @file    mh2030a_dbgmcu.h
 * @brief   Debug MCU (DBGMCU) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_DBGMCU_H
#define MH2030A_DBGMCU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* DBGMCU low-power debug mode bitmasks */
#define DBGMCU_STOP            MH_BIT(1U)
#define DBGMCU_STANDBY         MH_BIT(2U)
typedef uint32_t dbgmcu_lp_mask_t;

/* DBGMCU APB1 peripheral freeze bitmasks */
#define DBGMCU_APB1_TIM2_STOP  MH_BIT(0U)
#define DBGMCU_APB1_TIM3_STOP  MH_BIT(1U)
#define DBGMCU_APB1_TIM6_STOP  MH_BIT(4U)
#define DBGMCU_APB1_TIM7_STOP  MH_BIT(5U)
#define DBGMCU_APB1_TIM14_STOP MH_BIT(8U)
#define DBGMCU_APB1_RTC_STOP   MH_BIT(10U)
#define DBGMCU_APB1_WWDG_STOP  MH_BIT(11U)
#define DBGMCU_APB1_IWDG_STOP  MH_BIT(12U)
#define DBGMCU_APB1_I2C1_STOP  MH_BIT(21U)
typedef uint32_t dbgmcu_apb1_fz_mask_t;

/* DBGMCU APB2 peripheral freeze bitmasks */
#define DBGMCU_APB2_TIM1_STOP  MH_BIT(11U)
#define DBGMCU_APB2_TIM15_STOP MH_BIT(16U)
#define DBGMCU_APB2_TIM16_STOP MH_BIT(17U)
#define DBGMCU_APB2_TIM17_STOP MH_BIT(18U)
typedef uint32_t dbgmcu_apb2_fz_mask_t;

/* Parameter validation macros */
#define DBGMCU_LP_MASK_VALID(x)                                                                    \
    (((x) != 0UL) && (((x) & ~(DBGMCU_STOP | DBGMCU_STANDBY)) == 0UL))
#define DBGMCU_APB1_FZ_MASK_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                               \
     (((x) & ~(DBGMCU_APB1_TIM2_STOP | DBGMCU_APB1_TIM3_STOP | DBGMCU_APB1_TIM6_STOP |             \
               DBGMCU_APB1_TIM7_STOP | DBGMCU_APB1_TIM14_STOP | DBGMCU_APB1_RTC_STOP |             \
               DBGMCU_APB1_WWDG_STOP | DBGMCU_APB1_IWDG_STOP | DBGMCU_APB1_I2C1_STOP)) == 0UL))
#define DBGMCU_APB2_FZ_MASK_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                               \
     (((x) & ~(DBGMCU_APB2_TIM1_STOP | DBGMCU_APB2_TIM15_STOP | DBGMCU_APB2_TIM16_STOP |           \
               DBGMCU_APB2_TIM17_STOP)) == 0UL))

/**
 * @brief  Read the device revision identifier from DBGMCU->IDCODE.
 * @retval 16-bit revision identifier.
 */
uint32_t dbgmcu_rev_id_get(void);

/**
 * @brief  Read the device identifier from DBGMCU->IDCODE.
 * @retval 12-bit device identifier.
 */
uint32_t dbgmcu_dev_id_get(void);

/**
 * @brief  Enable or disable debug support during low-power modes.
 * @param  periph  Bitmask of DBGMCU_STOP / DBGMCU_STANDBY flags.
 * @param  enable  true to keep debug active in the selected mode(s), false to disable.
 */
void dbgmcu_config(dbgmcu_lp_mask_t periph, bool enable);

/**
 * @brief  Enable or disable APB1 peripheral clock freeze when the core is halted.
 * @param  periph  Bitmask of DBGMCU_APB1_*_STOP flags.
 * @param  enable  true to freeze peripheral clocks in debug halt, false to keep running.
 */
void dbgmcu_apb1_freeze_config(dbgmcu_apb1_fz_mask_t periph, bool enable);

/**
 * @brief  Enable or disable APB2 peripheral clock freeze when the core is halted.
 * @param  periph  Bitmask of DBGMCU_APB2_*_STOP flags.
 * @param  enable  true to freeze peripheral clocks in debug halt, false to keep running.
 */
void dbgmcu_apb2_freeze_config(dbgmcu_apb2_fz_mask_t periph, bool enable);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_DBGMCU_H */
