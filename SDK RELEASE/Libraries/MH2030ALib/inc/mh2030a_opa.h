/**
 * @file    mh2030a_opa.h
 * @brief   Operational Amplifier (OPA) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_OPA_H
#define MH2030A_OPA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    OPA_MODE_NORMAL = 0U,
    OPA_MODE_HIGH   = 1U
} opa_mode_t;

/* Parameter validation macros */
#define OPA_INSTANCE_VALID(x) (((x) == OPA1) || ((x) == OPA2) || ((x) == OPA3))
#define OPA_MODE_VALID(x)     (((x) == OPA_MODE_NORMAL) || ((x) == OPA_MODE_HIGH))

/**
 * @brief Reset the specified operational amplifier to its default state.
 * @param opa Pointer to OPA peripheral instance (OPA1, OPA2, or OPA3).
 */
void opa_deinit(opa_reg_t *opa);

/**
 * @brief Select the operating speed/power mode of the specified operational amplifier.
 * @param opa  Pointer to OPA peripheral instance.
 * @param mode Operating mode (normal or high-speed mode).
 */
void opa_mode_set(opa_reg_t *opa, opa_mode_t mode);

/**
 * @brief Enable the specified operational amplifier.
 * @param opa Pointer to OPA peripheral instance.
 */
void opa_enable(opa_reg_t *opa);

/**
 * @brief Disable the specified operational amplifier.
 * @param opa Pointer to OPA peripheral instance.
 */
void opa_disable(opa_reg_t *opa);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_OPA_H */
