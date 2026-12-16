/**
 * @file    mh2030a_iwdg.h
 * @brief   Independent Watchdog (IWDG) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_IWDG_H
#define MH2030A_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    IWDG_PRESCALER_4   = 0U,
    IWDG_PRESCALER_8   = 1U,
    IWDG_PRESCALER_16  = 2U,
    IWDG_PRESCALER_32  = 3U,
    IWDG_PRESCALER_64  = 4U,
    IWDG_PRESCALER_128 = 5U,
    IWDG_PRESCALER_256 = 6U
} iwdg_prescaler_t;

/* IWDG status flag bitmasks */
#define IWDG_FLAG_PVU IWDG_SR_PVU_MASK
#define IWDG_FLAG_RVU IWDG_SR_RVU_MASK
#define IWDG_FLAG_WVU IWDG_SR_WVU_MASK
typedef uint32_t iwdg_flag_mask_t;

/* Parameter validation macros */
#define IWDG_PRESCALER_VALID(x)                                                                    \
    (((x) == IWDG_PRESCALER_4) || ((x) == IWDG_PRESCALER_8) || ((x) == IWDG_PRESCALER_16) ||       \
     ((x) == IWDG_PRESCALER_32) || ((x) == IWDG_PRESCALER_64) || ((x) == IWDG_PRESCALER_128) ||    \
     ((x) == IWDG_PRESCALER_256))
#define IWDG_RELOAD_VALID(x) ((x) <= IWDG_RLR_MAX)
#define IWDG_WINDOW_VALID(x) ((x) <= IWDG_WINR_MAX)
#define IWDG_FLAG_MASK_VALID(x)                                                                    \
    (((x) != 0UL) && (((x) & ~(IWDG_FLAG_PVU | IWDG_FLAG_RVU | IWDG_FLAG_WVU)) == 0UL))

/**
 * @brief  Unlock write access to IWDG_PR, IWDG_RLR, and IWDG_WINR registers.
 */
void iwdg_write_access_enable(void);

/**
 * @brief  Lock write access to IWDG_PR, IWDG_RLR, and IWDG_WINR registers.
 */
void iwdg_write_access_disable(void);

/**
 * @brief  Set the IWDG clock prescaler divider.
 * @param  prescaler  Prescaler selection (IWDG_PRESCALER_4..IWDG_PRESCALER_256).
 */
void iwdg_prescaler_set(iwdg_prescaler_t prescaler);

/**
 * @brief  Set the 12-bit IWDG counter reload value.
 * @param  reload  Reload value (0..IWDG_RLR_MAX).
 */
void iwdg_reload_set(uint16_t reload);

/**
 * @brief  Set the 12-bit IWDG window value.
 * @param  window  Window threshold value (0..IWDG_WINR_MAX).
 */
void iwdg_window_set(uint16_t window);

/**
 * @brief  Reload the IWDG down-counter with the value in IWDG_RLR.
 */
void iwdg_reload(void);

/**
 * @brief  Start the Independent Watchdog (IWDG).
 */
void iwdg_enable(void);

/**
 * @brief  Check whether the specified IWDG status flag is set.
 * @param  flag  Bitmask of IWDG_FLAG_* flags to test.
 * @retval true if any specified flag is set, false otherwise.
 */
bool iwdg_flag_get(iwdg_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_IWDG_H */
