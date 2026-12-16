/**
 * @file    mh2030a_comp.c
 * @brief   Analog Comparator (COMP) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_comp.h"

void comp_deinit(void)
{
    COMP->csr  = 0UL;
    COMP->ctrl = 0UL;
}

void comp_cfg_default(comp_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->inverting_input = COMP_INM_1_16_VREFINT;
    cfg->inphase_input   = COMP_INP_PA3;
    cfg->output          = COMP_OUT_NONE;
    cfg->polarity        = COMP_POL_NON_INVERTED;
    cfg->hysteresis      = COMP_HYST_NONE;
    cfg->mode            = COMP_MODE_ULTRA_LOW_POWER;
}

void comp_init(comp_id_t comp_id, const comp_cfg_t *cfg)
{
    uint32_t shift;
    uint32_t csr_val;

    MH_ASSERT(COMP_ID_VALID(comp_id));
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(COMP_INM_VALID(cfg->inverting_input));
    MH_ASSERT(COMP_INP_VALID(cfg->inphase_input));
    MH_ASSERT(COMP_OUT_VALID(cfg->output));
    MH_ASSERT(COMP_POL_VALID(cfg->polarity));
    MH_ASSERT(COMP_HYST_VALID(cfg->hysteresis));
    MH_ASSERT(COMP_MODE_VALID(cfg->mode));

    shift = (uint32_t)comp_id;

    if (comp_id == COMP_ID_1) {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_INM1_MASK,
                   MH_FIELD_PREP(COMP_CTRL_INM1_MASK, COMP_CTRL_INM1_POS, cfg->inverting_input));
    } else {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_INM2_MASK,
                   MH_FIELD_PREP(COMP_CTRL_INM2_MASK, COMP_CTRL_INM2_POS, cfg->inverting_input));
    }

    csr_val = MH_FIELD_PREP(COMP_CSR_MODE_MASK, COMP_CSR_MODE_POS, cfg->mode) |
              MH_FIELD_PREP(COMP_CSR_INP_MASK, COMP_CSR_INP_POS, cfg->inphase_input) |
              MH_FIELD_PREP(COMP_CSR_OUTSEL_MASK, COMP_CSR_OUTSEL_POS, cfg->output) |
              MH_FIELD_PREP(COMP_CSR_POL_MASK, COMP_CSR_POL_POS, cfg->polarity) |
              MH_FIELD_PREP(COMP_CSR_HYST_MASK, COMP_CSR_HYST_POS, cfg->hysteresis);

    MH_REG_MOD(COMP->csr, COMP_CSR_CFG_MASK << shift, csr_val << shift);
}

void comp_enable(comp_id_t comp_id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(comp_id));

    mask = (comp_id == COMP_ID_1) ? COMP_CSR_COMP1EN_MASK : COMP_CSR_COMP2EN_MASK;
    COMP->csr |= mask;
}

void comp_disable(comp_id_t comp_id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(comp_id));

    mask = (comp_id == COMP_ID_1) ? COMP_CSR_COMP1EN_MASK : COMP_CSR_COMP2EN_MASK;
    COMP->csr &= ~mask;
}

bool comp_output_get(comp_id_t comp_id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(comp_id));

    mask = (comp_id == COMP_ID_1) ? COMP_CSR_COMP1OUT_MASK : COMP_CSR_COMP2OUT_MASK;
    return ((COMP->csr & mask) != 0UL);
}

void comp_filter_config(comp_id_t comp_id, comp_filter_mode_t mode, comp_filter_clk_t clk)
{
    MH_ASSERT(COMP_ID_VALID(comp_id));
    MH_ASSERT(COMP_FILTER_MODE_VALID(mode));
    MH_ASSERT(COMP_FILTER_CLK_VALID(clk));

    if (comp_id == COMP_ID_1) {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_FLTM1_MASK | COMP_CTRL_FLTC1_MASK,
                   MH_FIELD_PREP(COMP_CTRL_FLTM1_MASK, COMP_CTRL_FLTM1_POS, mode) |
                       MH_FIELD_PREP(COMP_CTRL_FLTC1_MASK, COMP_CTRL_FLTC1_POS, clk));
    } else {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_FLTM2_MASK | COMP_CTRL_FLTC2_MASK,
                   MH_FIELD_PREP(COMP_CTRL_FLTM2_MASK, COMP_CTRL_FLTM2_POS, mode) |
                       MH_FIELD_PREP(COMP_CTRL_FLTC2_MASK, COMP_CTRL_FLTC2_POS, clk));
    }
}

void comp_vref_mode_set(bool mode1)
{
    if (mode1) {
        COMP->csr |= COMP_CSR_COMP1SW1_MASK;
    } else {
        COMP->csr &= ~COMP_CSR_COMP1SW1_MASK;
    }
}

void comp_window_enable(void)
{
    COMP->csr |= COMP_CSR_WNDWEN_MASK;
}

void comp_window_disable(void)
{
    COMP->csr &= ~COMP_CSR_WNDWEN_MASK;
}

void comp_lock(comp_id_t comp_id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(comp_id));

    mask = (comp_id == COMP_ID_1) ? COMP_CSR_COMP1LOCK_MASK : COMP_CSR_COMP2LOCK_MASK;
    COMP->csr |= mask;
}
