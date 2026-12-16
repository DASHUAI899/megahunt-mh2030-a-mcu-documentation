/**
 * @file    mh2030a_comp.h
 * @brief   Analog Comparator (COMP) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_COMP_H
#define MH2030A_COMP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    COMP_ID_1 = 0U,
    COMP_ID_2 = 16U
} comp_id_t;

/* Inverting input codes (0..15) */
typedef enum {
    COMP_INM_1_16_VREFINT  = 0U,
    COMP_INM_2_16_VREFINT  = 1U,
    COMP_INM_3_16_VREFINT  = 2U,
    COMP_INM_4_16_VREFINT  = 3U,
    COMP_INM_5_16_VREFINT  = 4U,
    COMP_INM_6_16_VREFINT  = 5U,
    COMP_INM_7_16_VREFINT  = 6U,
    COMP_INM_8_16_VREFINT  = 7U,
    COMP_INM_9_16_VREFINT  = 8U,
    COMP_INM_10_16_VREFINT = 9U,
    COMP_INM_11_16_VREFINT = 10U,
    COMP_INM_12_16_VREFINT = 11U,
    COMP_INM_IO_PB1_PA2    = 12U, /*!< COMP1: PB1, COMP2: PA2 */
    COMP_INM_VREFINT       = 13U,
    COMP_INM_IO_PA5_PA6    = 14U, /*!< COMP1: PA5, COMP2: PA6 */
    COMP_INM_IO_PB12       = 15U
} comp_inm_t;

/* Non-inverting (inphase) input codes (0..7) */
typedef enum {
    COMP_INP_PA3     = 0U,
    COMP_INP_PA5     = 1U,
    COMP_INP_PA6     = 2U,
    COMP_INP_PB0     = 3U,
    COMP_INP_PB1     = 4U,
    COMP_INP_PA2     = 5U,
    COMP_INP_PB11    = 6U,
    COMP_INP_PA7_PA4 = 7U /*!< COMP1: PA7, COMP2: PA4 */
} comp_inp_t;

typedef enum {
    COMP_OUT_NONE       = 0U,
    COMP_OUT_TIM1_BKIN  = 1U,
    COMP_OUT_TIM1_IC1   = 2U,
    COMP_OUT_TIM1_OCREF = 3U,
    COMP_OUT_TIM2_IC4   = 4U,
    COMP_OUT_TIM2_OCREF = 5U,
    COMP_OUT_TIM3_IC1   = 6U,
    COMP_OUT_TIM3_OCREF = 7U
} comp_out_t;

typedef enum {
    COMP_POL_NON_INVERTED = 0U,
    COMP_POL_INVERTED     = 1U
} comp_pol_t;

typedef enum {
    COMP_HYST_NONE   = 0U,
    COMP_HYST_LOW    = 1U,
    COMP_HYST_MEDIUM = 2U,
    COMP_HYST_HIGH   = 3U
} comp_hyst_t;

typedef enum {
    COMP_MODE_HIGH_SPEED      = 0U,
    COMP_MODE_MEDIUM_SPEED    = 1U,
    COMP_MODE_LOW_POWER       = 2U,
    COMP_MODE_ULTRA_LOW_POWER = 3U
} comp_mode_t;

typedef enum {
    COMP_FILTER_OFF  = 0U,
    COMP_FILTER_LOW  = 1U,
    COMP_FILTER_HIGH = 2U,
    COMP_FILTER_BOTH = 3U
} comp_filter_mode_t;

typedef enum {
    COMP_FILTER_CLK_0   = 0U,
    COMP_FILTER_CLK_2   = 1U,
    COMP_FILTER_CLK_4   = 2U,
    COMP_FILTER_CLK_8   = 3U,
    COMP_FILTER_CLK_16  = 4U,
    COMP_FILTER_CLK_32  = 5U,
    COMP_FILTER_CLK_64  = 6U,
    COMP_FILTER_CLK_128 = 7U
} comp_filter_clk_t;

/* Parameter validation macros */
#define COMP_ID_VALID(x)  (((x) == COMP_ID_1) || ((x) == COMP_ID_2))
#define COMP_INM_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_INM_IO_PB12)
#define COMP_INP_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_INP_PA7_PA4)
#define COMP_OUT_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_OUT_TIM3_OCREF)
#define COMP_POL_VALID(x) (((x) == COMP_POL_NON_INVERTED) || ((x) == COMP_POL_INVERTED))
#define COMP_HYST_VALID(x) \
    (((x) == COMP_HYST_NONE) || ((x) == COMP_HYST_LOW) || ((x) == COMP_HYST_MEDIUM) || \
     ((x) == COMP_HYST_HIGH))
#define COMP_MODE_VALID(x) \
    (((x) == COMP_MODE_HIGH_SPEED) || ((x) == COMP_MODE_MEDIUM_SPEED) || \
     ((x) == COMP_MODE_LOW_POWER) || ((x) == COMP_MODE_ULTRA_LOW_POWER))
#define COMP_FILTER_MODE_VALID(x) \
    (((x) == COMP_FILTER_OFF) || ((x) == COMP_FILTER_LOW) || ((x) == COMP_FILTER_HIGH) || \
     ((x) == COMP_FILTER_BOTH))
#define COMP_FILTER_CLK_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_FILTER_CLK_128)

typedef struct {
    comp_inm_t  inverting_input;
    comp_inp_t  inphase_input;
    comp_out_t  output;
    comp_pol_t  polarity;
    comp_hyst_t hysteresis;
    comp_mode_t mode;
} comp_cfg_t;

/**
 * @brief Reset both analog comparators to their default register state.
 */
void comp_deinit(void);

/**
 * @brief Fill a comparator configuration structure with default values.
 * @param cfg Pointer to configuration structure to initialize.
 */
void comp_cfg_default(comp_cfg_t *cfg);

/**
 * @brief Initialize the specified comparator channel according to the configuration.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 * @param cfg     Pointer to comparator configuration structure.
 */
void comp_init(comp_id_t comp_id, const comp_cfg_t *cfg);

/**
 * @brief Enable the specified comparator channel.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_enable(comp_id_t comp_id);

/**
 * @brief Disable the specified comparator channel.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_disable(comp_id_t comp_id);

/**
 * @brief Read the current logic output level of the specified comparator.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 * @retval true  Comparator output is high.
 * @retval false Comparator output is low.
 */
bool comp_output_get(comp_id_t comp_id);

/**
 * @brief Configure the digital output glitch filter for the specified comparator.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 * @param mode    Filter edge/level mode selection.
 * @param clk     Filter sampling clock count selection.
 */
void comp_filter_config(comp_id_t comp_id, comp_filter_mode_t mode, comp_filter_clk_t clk);

/**
 * @brief Select the COMP1 internal VREF switch mode (COMP1SW1).
 * @param mode1 true to close COMP1SW1 switch, false to open it.
 */
void comp_vref_mode_set(bool mode1);

/**
 * @brief Enable window comparator mode linking COMP1 and COMP2 non-inverting inputs.
 */
void comp_window_enable(void);

/**
 * @brief Disable window comparator mode.
 */
void comp_window_disable(void);

/**
 * @brief Lock the configuration bits of the specified comparator until next system reset.
 * @param comp_id Comparator instance identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_lock(comp_id_t comp_id);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_COMP_H */
