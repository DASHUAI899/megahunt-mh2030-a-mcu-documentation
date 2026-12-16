/**
 * @file    system_mh2030a.h
 * @brief   CMSIS Cortex-M0 system initialization interface for MH2030A series MCUs.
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

#ifndef SYSTEM_MH2030A_H
#define SYSTEM_MH2030A_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

extern uint32_t SystemCoreClock; /*!< Current system core clock frequency in Hz */

/**
 * @brief  Reset RCC clock configuration to default HSI state.
 */
void SystemInit(void);

/**
 * @brief  Recompute SystemCoreClock from the active RCC register settings.
 */
void SystemCoreClockUpdate(void);

#ifdef __cplusplus
}
#endif

#endif /* SYSTEM_MH2030A_H */
