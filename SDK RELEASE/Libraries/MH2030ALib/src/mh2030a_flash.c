/**
 * @file    mh2030a_flash.c
 * @brief   Embedded Flash memory controller driver implementation for MH2030A series MCUs.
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

#include "mh2030a_flash.h"

#define FLASH_KEY1              (0x45670123UL)
#define FLASH_KEY2              (0xCDEF89ABUL)
#define FLASH_OP_TIMEOUT        (0x000B0000UL)
#define FLASH_HALFWORD_MASK     (0xFFFFUL)
#define FLASH_HALFWORD_SHIFT    (16U)
#define FLASH_HALFWORD_SIZE     (2UL)
#define FLASH_OB_BYTE_MASK      (0xFFUL)
#define FLASH_OB_BYTE_SHIFT     (8U)
#define FLASH_OB_BYTE_EMPTY     (0xFFU)
#define FLASH_OB_WRP1_SHIFT     (8U)
#define FLASH_OB_WRP2_SHIFT     (16U)
#define FLASH_OB_WRP3_SHIFT     (24U)
#define FLASH_OB_RDP_LOCKED_VAL (0x00U)

void flash_latency_set(flash_latency_t latency)
{
    MH_ASSERT(FLASH_LATENCY_VALID(latency));

    MH_REG_MOD(FLASH->acr, FLASH_ACR_LATENCY_MASK,
               MH_FIELD_PREP(FLASH_ACR_LATENCY_MASK, FLASH_ACR_LATENCY_POS, latency));
}

void flash_prefetch_enable(void)
{
    FLASH->acr |= FLASH_ACR_PRFTBE_MASK;
}

void flash_prefetch_disable(void)
{
    FLASH->acr &= ~FLASH_ACR_PRFTBE_MASK;
}

bool flash_prefetch_status_get(void)
{
    return ((FLASH->acr & FLASH_ACR_PRFTBS_MASK) != 0UL);
}

void flash_unlock(void)
{
    if ((FLASH->cr & FLASH_CR_LOCK_MASK) != 0UL) {
        FLASH->keyr = FLASH_KEY1;
        FLASH->keyr = FLASH_KEY2;
    }
}

void flash_lock(void)
{
    FLASH->cr |= FLASH_CR_LOCK_MASK;
}

void flash_ob_unlock(void)
{
    if ((FLASH->cr & FLASH_CR_OPTWRE_MASK) == 0UL) {
        FLASH->optkeyr = FLASH_KEY1;
        FLASH->optkeyr = FLASH_KEY2;
    }
}

void flash_ob_lock(void)
{
    FLASH->cr &= ~FLASH_CR_OPTWRE_MASK;
}

void flash_ob_launch(void)
{
    FLASH->cr |= FLASH_CR_OBL_LAUNCH_MASK;
}

mh_status_t flash_wait_last_op(uint32_t timeout)
{
    while ((FLASH->sr & FLASH_SR_BSY_MASK) != 0UL) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }

    if ((FLASH->sr & (FLASH_SR_PGERR_MASK | FLASH_SR_WRPERR_MASK)) != 0UL) {
        return MH_ERR_HW;
    }

    return MH_OK;
}

mh_status_t flash_page_erase(uint32_t page_addr)
{
    mh_status_t status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_PER_MASK;
        FLASH->ar = page_addr;
        FLASH->cr |= FLASH_CR_STRT_MASK;
        status = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_PER_MASK;
    }

    return status;
}

mh_status_t flash_mass_erase(void)
{
    mh_status_t status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_MER_MASK;
        FLASH->cr |= FLASH_CR_STRT_MASK;
        status = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_MER_MASK;
    }

    return status;
}

mh_status_t flash_halfword_program(uint32_t addr, uint16_t data)
{
    mh_status_t status;

    MH_ASSERT((addr & 1UL) == 0UL);

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_PG_MASK;
        *(__IO uint16_t *)addr = data;
        status                 = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_PG_MASK;
    }

    return status;
}

mh_status_t flash_word_program(uint32_t addr, uint32_t data)
{
    mh_status_t status;

    MH_ASSERT((addr & 1UL) == 0UL);

    status = flash_halfword_program(addr, (uint16_t)(data & FLASH_HALFWORD_MASK));

    if (status == MH_OK) {
        status = flash_halfword_program(addr + FLASH_HALFWORD_SIZE,
                                        (uint16_t)(data >> FLASH_HALFWORD_SHIFT));
    }

    return status;
}

mh_status_t flash_ob_erase(void)
{
    uint16_t    rdp    = FLASH_OB_RDP_LEVEL_0;
    mh_status_t status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (flash_ob_rdp_get()) {
        rdp = FLASH_OB_RDP_LOCKED_VAL;
    }

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTER_MASK;
        FLASH->cr |= FLASH_CR_STRT_MASK;
        status = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTER_MASK;

        if ((status == MH_OK) && (rdp == FLASH_OB_RDP_LEVEL_0)) {
            FLASH->cr |= FLASH_CR_OPTPG_MASK;
            OB->rdp = rdp;
            status  = flash_wait_last_op(FLASH_OP_TIMEOUT);
            FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
        }
    }

    return status;
}

mh_status_t flash_ob_wrp_enable(flash_ob_wrp_mask_t wrp_pages)
{
    uint32_t    inv    = ~wrp_pages;
    uint16_t    wrp0   = (uint16_t)(inv & FLASH_OB_BYTE_MASK);
    uint16_t    wrp1   = (uint16_t)((inv >> FLASH_OB_WRP1_SHIFT) & FLASH_OB_BYTE_MASK);
    uint16_t    wrp2   = (uint16_t)((inv >> FLASH_OB_WRP2_SHIFT) & FLASH_OB_BYTE_MASK);
    uint16_t    wrp3   = (uint16_t)((inv >> FLASH_OB_WRP3_SHIFT) & FLASH_OB_BYTE_MASK);
    mh_status_t status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status != MH_OK) {
        return status;
    }

    FLASH->cr |= FLASH_CR_OPTPG_MASK;
    if ((status == MH_OK) && (wrp0 != FLASH_OB_BYTE_EMPTY)) {
        OB->wrp0 = wrp0;
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
    }
    if ((status == MH_OK) && (wrp1 != FLASH_OB_BYTE_EMPTY)) {
        OB->wrp1 = wrp1;
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
    }
    if ((status == MH_OK) && (wrp2 != FLASH_OB_BYTE_EMPTY)) {
        OB->wrp2 = wrp2;
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
    }
    if ((status == MH_OK) && (wrp3 != FLASH_OB_BYTE_EMPTY)) {
        OB->wrp3 = wrp3;
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
    }
    FLASH->cr &= ~FLASH_CR_OPTPG_MASK;

    return status;
}

mh_status_t flash_ob_rdp_config(uint8_t rdp_level)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_RDP_VALID(rdp_level));

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTER_MASK;
        FLASH->cr |= FLASH_CR_STRT_MASK;
        status = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTER_MASK;

        if (status == MH_OK) {
            FLASH->cr |= FLASH_CR_OPTPG_MASK;
            OB->rdp = (uint16_t)rdp_level;
            status  = flash_wait_last_op(FLASH_OP_TIMEOUT);
            FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
        }
    }

    return status;
}

mh_status_t flash_ob_data_program(uint32_t addr, uint8_t data)
{
    mh_status_t status;

    MH_ASSERT((addr & 1UL) == 0UL);

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);

    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        *(__IO uint16_t *)addr = (uint16_t)data;
        status                 = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }

    return status;
}

uint32_t flash_ob_wrp_get(void)
{
    return FLASH->wrpr;
}

uint8_t flash_ob_user_get(void)
{
    return (uint8_t)MH_FIELD_GET(FLASH_OBR_USER_MASK, FLASH_OBR_USER_POS, FLASH->obr);
}

bool flash_ob_rdp_get(void)
{
    return ((FLASH->obr & (FLASH_OBR_RDPRT1_MASK | FLASH_OBR_RDPRT2_MASK)) != 0UL);
}

void flash_it_enable(flash_it_mask_t it_mask)
{
    FLASH->cr |= it_mask;
}

void flash_it_disable(flash_it_mask_t it_mask)
{
    FLASH->cr &= ~it_mask;
}

bool flash_flag_get(flash_flag_mask_t flag)
{
    return ((FLASH->sr & flag) != 0UL);
}

void flash_flag_clear(flash_flag_mask_t flags)
{
    FLASH->sr = flags;
}

flash_op_status_t flash_status_get(void)
{
    uint32_t status = FLASH->sr;

    if ((status & FLASH_SR_BSY_MASK) != 0U) {
        return FLASH_OP_BUSY;
    }
    if ((status & FLASH_SR_WRPERR_MASK) != 0U) {
        return FLASH_OP_WRITE_PROTECTED;
    }
    return ((status & FLASH_SR_PGERR_MASK) != 0U) ? FLASH_OP_PROGRAM_ERROR : FLASH_OP_READY;
}

mh_status_t flash_ob_user_write(flash_ob_user_mask_t flags)
{
    MH_ASSERT(FLASH_OB_USER_VALID(flags));
    uint16_t value;
    uint16_t current;
    uint16_t expected;
    mh_status_t status;

    if (!FLASH_OB_USER_VALID(flags)) {
        return MH_ERR_PARAM;
    }
    if ((FLASH->sr & FLASH_SR_BSY_MASK) != 0U) {
        return MH_ERR_BUSY;
    }

    value = (uint16_t)(flags | (FLASH_OB_BYTE_MASK & ~FLASH_OB_USER_VALID_MASK));
    expected = (uint16_t)(value | ((value ^ FLASH_OB_BYTE_MASK) << FLASH_OB_BYTE_SHIFT));
    current = OB->user;
    if (current == expected) {
        return MH_OK;
    }
    if ((current != FLASH_HALFWORD_MASK) || ((FLASH->cr & FLASH_CR_OPTWRE_MASK) == 0U)) {
        return MH_ERR_HW;
    }

    status = flash_ob_data_program((uint32_t)(uintptr_t)&OB->user, (uint8_t)value);
    if (status != MH_OK) {
        return status;
    }
    return (OB->user == expected) ? MH_OK : MH_ERR_HW;
}

#define FLASH_OB_USER_BASE_MASK        (0xF8U)
#define FLASH_OB_BOOT1_BASE_MASK       (0xEFU)
#define FLASH_OB_VDDA_BASE_MASK        (0xDFU)
#define FLASH_OB_SRAM_PARITY_BASE_MASK (0xBFU)

mh_status_t flash_ob_user_config(flash_ob_iwdg_t iwdg, flash_ob_stop_t stop, flash_ob_stdby_t stdby)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_IWDG_VALID(iwdg));
    MH_ASSERT(FLASH_OB_STOP_VALID(stop));
    MH_ASSERT(FLASH_OB_STDBY_VALID(stdby));

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user = (uint16_t)((uint16_t)iwdg | (uint16_t)stop | (uint16_t)stdby |
                              FLASH_OB_USER_BASE_MASK);
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }

    return status;
}

mh_status_t flash_ob_boot_config(flash_ob_boot1_t boot1)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_BOOT1_VALID(boot1));

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user = (uint16_t)((uint16_t)boot1 | FLASH_OB_BOOT1_BASE_MASK);
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }

    return status;
}

mh_status_t flash_ob_vdda_config(flash_ob_vdda_t vdda)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_VDDA_VALID(vdda));

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user = (uint16_t)((uint16_t)vdda | FLASH_OB_VDDA_BASE_MASK);
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }

    return status;
}

mh_status_t flash_ob_sram_parity_config(flash_ob_sram_parity_t sram_parity)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_SRAM_PARITY_VALID(sram_parity));

    status = flash_wait_last_op(FLASH_OP_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user = (uint16_t)((uint16_t)sram_parity | FLASH_OB_SRAM_PARITY_BASE_MASK);
        status   = flash_wait_last_op(FLASH_OP_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }

    return status;
}
