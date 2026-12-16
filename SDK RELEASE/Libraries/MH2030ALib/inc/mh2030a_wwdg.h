/**
 * @file    mh2030a_wwdg.h
 * @brief   Window Watchdog (WWDG) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_WWDG_H
#define MH2030A_WWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    WWDG_PRESCALER_1 = 0U,
    WWDG_PRESCALER_2 = 1U,
    WWDG_PRESCALER_4 = 2U,
    WWDG_PRESCALER_8 = 3U
} wwdg_prescaler_t;

/* Parameter validation macros */
#define WWDG_PRESCALER_VALID(x)                                                                    \
    (((x) == WWDG_PRESCALER_1) || ((x) == WWDG_PRESCALER_2) || ((x) == WWDG_PRESCALER_4) ||        \
     ((x) == WWDG_PRESCALER_8))
#define WWDG_COUNTER_VALID(x) (((x) >= 0x40U) && ((x) <= 0x7FU))
#define WWDG_WINDOW_VALID(x)  (((x) >= 0x40U) && ((x) <= 0x7FU))

/**
 * @brief  Reset the WWDG peripheral registers via RCC APB1 reset.
 */
void wwdg_deinit(void);

/**
 * @brief  Configure the WWDG timer base prescaler.
 * @param  prescaler  Prescaler divider (WWDG_PRESCALER_1..WWDG_PRESCALER_8).
 */
void wwdg_prescaler_set(wwdg_prescaler_t prescaler);

/**
 * @brief  Set the WWDG refresh window threshold value.
 * @param  window  7-bit window value (0x40..0x7F).
 */
void wwdg_window_set(uint8_t window);

/**
 * @brief  Refresh the WWDG down-counter value.
 * @param  counter  7-bit counter value (0x40..0x7F).
 */
void wwdg_counter_set(uint8_t counter);

/**
 * @brief  Enable the Window Watchdog and load the initial counter value.
 * @param  counter  7-bit initial counter value (0x40..0x7F).
 */
void wwdg_enable(uint8_t counter);

/**
 * @brief  Enable the WWDG Early Wakeup Interrupt (EWI).
 */
void wwdg_it_enable(void);

/**
 * @brief  Check whether the WWDG Early Wakeup Interrupt flag (EWIF) is set.
 * @retval true if EWIF is set, false otherwise.
 */
bool wwdg_flag_get(void);

/**
 * @brief  Clear the WWDG Early Wakeup Interrupt flag (EWIF).
 */
void wwdg_flag_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_WWDG_H */
