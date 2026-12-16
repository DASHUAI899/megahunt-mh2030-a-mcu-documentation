/**
 * @file    mh2030a_opa.c
 * @brief   Operational Amplifier (OPA) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_opa.h"

void opa_deinit(opa_reg_t *opa)
{
    MH_ASSERT(OPA_INSTANCE_VALID(opa));

    if (opa != NULL) {
        opa->ctrl = 0UL;
    }
}

void opa_mode_set(opa_reg_t *opa, opa_mode_t mode)
{
    MH_ASSERT(OPA_INSTANCE_VALID(opa));
    MH_ASSERT(OPA_MODE_VALID(mode));

    if (opa == NULL) {
        return;
    }

    if (mode == OPA_MODE_HIGH) {
        opa->ctrl |= OPA_CTRL_HIGH_MODE_MASK;
    } else {
        opa->ctrl &= ~OPA_CTRL_HIGH_MODE_MASK;
    }
}

void opa_enable(opa_reg_t *opa)
{
    MH_ASSERT(OPA_INSTANCE_VALID(opa));

    if (opa != NULL) {
        opa->ctrl |= OPA_CTRL_EN_MASK;
    }
}

void opa_disable(opa_reg_t *opa)
{
    MH_ASSERT(OPA_INSTANCE_VALID(opa));

    if (opa != NULL) {
        opa->ctrl &= ~OPA_CTRL_EN_MASK;
    }
}
