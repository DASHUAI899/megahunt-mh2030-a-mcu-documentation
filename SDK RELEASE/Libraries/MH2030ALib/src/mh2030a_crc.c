/**
 * @file    mh2030a_crc.c
 * @brief   Cyclic Redundancy Check (CRC) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_crc.h"

void crc_deinit(void)
{
    CRC->idr  = 0U;
    CRC->init = CRC_INIT_RESET_VAL;
    CRC->cr   = CRC_CR_RESET_MASK;
}

void crc_reset(void)
{
    CRC->cr |= CRC_CR_RESET_MASK;
}

void crc_poly_size_set(crc_poly_size_t size)
{
    MH_ASSERT(CRC_POLY_SIZE_VALID(size));
    MH_REG_MOD(CRC->cr, CRC_CR_POLYSIZE_MASK,
               MH_FIELD_PREP(CRC_CR_POLYSIZE_MASK, CRC_CR_POLYSIZE_POS, size));
}

void crc_poly_set(uint32_t poly)
{
    CRC->pol = poly;
}

void crc_init_value_set(uint32_t init_val)
{
    CRC->init = init_val;
}

void crc_reverse_input_set(crc_rev_in_t mode)
{
    MH_ASSERT(CRC_REV_IN_VALID(mode));
    MH_REG_MOD(CRC->cr, CRC_CR_REV_IN_MASK,
               MH_FIELD_PREP(CRC_CR_REV_IN_MASK, CRC_CR_REV_IN_POS, mode));
}

void crc_reverse_output_enable(void)
{
    CRC->cr |= CRC_CR_REV_OUT_MASK;
}

void crc_reverse_output_disable(void)
{
    CRC->cr &= ~CRC_CR_REV_OUT_MASK;
}

uint32_t crc_calc_word(uint32_t data)
{
    CRC->dr = data;
    return CRC->dr;
}

uint32_t crc_calc_halfword(uint16_t data)
{
    *(__IO uint16_t *)&CRC->dr = data;
    return CRC->dr;
}

uint32_t crc_calc_byte(uint8_t data)
{
    *(__IO uint8_t *)&CRC->dr = data;
    return CRC->dr;
}

uint32_t crc_calc_block(const uint32_t *buf, uint32_t len)
{
    uint32_t i;

    MH_ASSERT((buf != NULL) || (len == 0UL));

    for (i = 0UL; i < len; i++) {
        CRC->dr = buf[i];
    }

    return CRC->dr;
}

uint32_t crc_value_get(void)
{
    return CRC->dr;
}

void crc_idr_set(uint8_t value)
{
    CRC->idr = value;
}

uint8_t crc_idr_get(void)
{
    return CRC->idr;
}
