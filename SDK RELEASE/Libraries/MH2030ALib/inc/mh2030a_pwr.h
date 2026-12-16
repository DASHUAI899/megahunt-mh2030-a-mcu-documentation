/**
 * @file    mh2030a_pwr.h
 * @brief   Power Control (PWR) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_PWR_H
#define MH2030A_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* Parameter validation macros */
#define PWR_PVD_LEVEL_VALID(x)                                                       \
    (((x) == PWR_PVD_LEVEL_0) || ((x) == PWR_PVD_LEVEL_1) ||                         \
     ((x) == PWR_PVD_LEVEL_2) || ((x) == PWR_PVD_LEVEL_3) ||                         \
     ((x) == PWR_PVD_LEVEL_4) || ((x) == PWR_PVD_LEVEL_5) ||                         \
     ((x) == PWR_PVD_LEVEL_6) || ((x) == PWR_PVD_LEVEL_7))
#define PWR_REGULATOR_VALID(x)                                                       \
    (((x) == PWR_REGULATOR_ON) || ((x) == PWR_REGULATOR_LOW_POWER))
#define PWR_ENTRY_VALID(x) (((x) == PWR_ENTRY_WFI) || ((x) == PWR_ENTRY_WFE))

/**
 * @brief Programmable Voltage Detector (PVD) threshold level.
 */
typedef enum {
    PWR_PVD_LEVEL_0 = 0U, /*!< PVD threshold level 0 */
    PWR_PVD_LEVEL_1 = 1U, /*!< PVD threshold level 1 */
    PWR_PVD_LEVEL_2 = 2U, /*!< PVD threshold level 2 */
    PWR_PVD_LEVEL_3 = 3U, /*!< PVD threshold level 3 */
    PWR_PVD_LEVEL_4 = 4U, /*!< PVD threshold level 4 */
    PWR_PVD_LEVEL_5 = 5U, /*!< PVD threshold level 5 */
    PWR_PVD_LEVEL_6 = 6U, /*!< PVD threshold level 6 */
    PWR_PVD_LEVEL_7 = 7U  /*!< PVD threshold level 7 */
} pwr_pvd_level_t;

/**
 * @brief Voltage regulator state in Stop mode.
 */
typedef enum {
    PWR_REGULATOR_ON        = 0U, /*!< Main regulator on in Stop mode */
    PWR_REGULATOR_LOW_POWER = 1U  /*!< Low-power regulator on in Stop mode */
} pwr_regulator_t;

/**
 * @brief Low-power mode entry instruction selection.
 */
typedef enum {
    PWR_ENTRY_WFI = 0U, /*!< Enter low-power mode via WFI instruction */
    PWR_ENTRY_WFE = 1U  /*!< Enter low-power mode via WFE instruction */
} pwr_entry_t;

/* Wake-up pin bitmasks (combinable with '|') */
#define PWR_WAKEUP_PIN_1      PWR_CSR_EWUP1_MASK
#define PWR_WAKEUP_PIN_2      PWR_CSR_EWUP2_MASK
#define PWR_WAKEUP_PIN_4      PWR_CSR_EWUP4_MASK
#define PWR_WAKEUP_PIN_6      PWR_CSR_EWUP6_MASK
#define PWR_WAKEUP_PIN_7      PWR_CSR_EWUP7_MASK
typedef uint32_t pwr_wakeup_pin_mask_t;

/* PWR status flag bitmasks (combinable with '|') */
#define PWR_FLAG_WU           PWR_CSR_WUF_MASK
#define PWR_FLAG_SB           PWR_CSR_SBF_MASK
#define PWR_FLAG_PVDO         PWR_CSR_PVDO_MASK
#define PWR_FLAG_VREFINTRDY   PWR_CSR_VREFINTRDYF_MASK
typedef uint32_t pwr_flag_mask_t;

/**
 * @brief  Reset the PWR peripheral registers to their default values.
 */
void pwr_deinit(void);

/**
 * @brief  Enable write access to the RTC and backup domain registers.
 */
void pwr_backup_access_enable(void);

/**
 * @brief  Disable write access to the RTC and backup domain registers.
 */
void pwr_backup_access_disable(void);

/**
 * @brief  Configure the Programmable Voltage Detector (PVD) threshold level.
 * @param  level  PVD threshold selection (pwr_pvd_level_t).
 */
void pwr_pvd_level_set(pwr_pvd_level_t level);

/**
 * @brief  Enable the Programmable Voltage Detector (PVD).
 */
void pwr_pvd_enable(void);

/**
 * @brief  Disable the Programmable Voltage Detector (PVD).
 */
void pwr_pvd_disable(void);

/**
 * @brief  Enable selected Standby wake-up pin(s).
 * @param  pins  Bitmask of PWR_WAKEUP_PIN_* flags (pwr_wakeup_pin_mask_t).
 */
void pwr_wakeup_pin_enable(pwr_wakeup_pin_mask_t pins);

/**
 * @brief  Disable selected Standby wake-up pin(s).
 * @param  pins  Bitmask of PWR_WAKEUP_PIN_* flags (pwr_wakeup_pin_mask_t).
 */
void pwr_wakeup_pin_disable(pwr_wakeup_pin_mask_t pins);

/**
 * @brief  Enter Sleep mode.
 * @param  entry  Entry instruction selection (PWR_ENTRY_WFI or PWR_ENTRY_WFE).
 */
void pwr_sleep_mode_enter(pwr_entry_t entry);

/**
 * @brief  Enter Stop mode.
 * @param  regulator  Voltage regulator state in Stop mode (pwr_regulator_t).
 * @param  entry      Entry instruction selection (PWR_ENTRY_WFI or PWR_ENTRY_WFE).
 */
void pwr_stop_mode_enter(pwr_regulator_t regulator, pwr_entry_t entry);

/**
 * @brief  Enter Standby mode.
 */
void pwr_standby_mode_enter(void);

/**
 * @brief  Check whether the specified PWR status flag is set.
 * @param  flag  Flag bitmask (pwr_flag_mask_t: PWR_FLAG_*).
 * @retval true if set, false otherwise.
 */
bool pwr_flag_get(pwr_flag_mask_t flag);

/**
 * @brief  Clear the specified PWR status flag(s) (PWR_FLAG_WU / PWR_FLAG_SB).
 * @param  flag  Flag bitmask (pwr_flag_mask_t).
 */
void pwr_flag_clear(pwr_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_PWR_H */
