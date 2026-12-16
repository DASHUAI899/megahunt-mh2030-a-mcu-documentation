/**
 * @file    mh2030a_dbgmcu.c
 * @brief   Debug MCU (DBGMCU) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_dbgmcu.h"

uint32_t dbgmcu_rev_id_get(void)
{
    return MH_FIELD_GET(DBGMCU_IDCODE_REV_MASK, DBGMCU_IDCODE_REV_POS, DBGMCU->idcode);
}

uint32_t dbgmcu_dev_id_get(void)
{
    return MH_FIELD_GET(DBGMCU_IDCODE_DEV_MASK, DBGMCU_IDCODE_DEV_POS, DBGMCU->idcode);
}

void dbgmcu_config(dbgmcu_lp_mask_t periph, bool enable)
{
    MH_ASSERT(DBGMCU_LP_MASK_VALID(periph));

    if (enable) {
        DBGMCU->cr |= periph;
    } else {
        DBGMCU->cr &= ~periph;
    }
}

void dbgmcu_apb1_freeze_config(dbgmcu_apb1_fz_mask_t periph, bool enable)
{
    MH_ASSERT(DBGMCU_APB1_FZ_MASK_VALID(periph));

    if (enable) {
        DBGMCU->apb1fz |= periph;
    } else {
        DBGMCU->apb1fz &= ~periph;
    }
}

void dbgmcu_apb2_freeze_config(dbgmcu_apb2_fz_mask_t periph, bool enable)
{
    MH_ASSERT(DBGMCU_APB2_FZ_MASK_VALID(periph));

    if (enable) {
        DBGMCU->apb2fz |= periph;
    } else {
        DBGMCU->apb2fz &= ~periph;
    }
}
