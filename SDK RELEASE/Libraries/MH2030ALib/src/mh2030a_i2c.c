/**
 * @file    mh2030a_i2c.c
 * @brief   Inter-Integrated Circuit (I2C) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_i2c.h"
#include "mh2030a_rcc.h"

#define I2C_DEFAULT_TIMING (0x00201D2BUL)

void i2c_deinit(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));

    if (i2c == I2C1) {
        rcc_apb1_reset_enable(RCC_APB1_I2C1);
        rcc_apb1_reset_disable(RCC_APB1_I2C1);
    } else if (i2c == I2C2) {
        rcc_apb1_reset_enable(RCC_APB1_I2C2);
        rcc_apb1_reset_disable(RCC_APB1_I2C2);
    }
}

void i2c_cfg_default(i2c_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->timing         = I2C_DEFAULT_TIMING;
    cfg->analog_filter  = true;
    cfg->digital_filter = 0U;
    cfg->mode           = I2C_MODE_I2C;
    cfg->own_addr1      = 0U;
    cfg->ack_enable     = true;
    cfg->addr_mode      = I2C_ADDR_MODE_7BIT;
}

void i2c_init(i2c_reg_t *i2c, const i2c_cfg_t *cfg)
{
    uint32_t cr1  = 0UL;
    uint32_t oar1 = 0UL;

    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(cfg != NULL);

    if ((i2c == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(I2C_DNF_VALID(cfg->digital_filter));
    MH_ASSERT(I2C_MODE_VALID(cfg->mode));
    MH_ASSERT(I2C_ADDR_MODE_VALID(cfg->addr_mode));

    i2c->cr1 &= ~I2C_CR1_PE_MASK;

    if (!cfg->analog_filter) {
        cr1 |= I2C_CR1_ANFOFF_MASK;
    }
    cr1 |= MH_FIELD_PREP(I2C_CR1_DNF_MASK, I2C_CR1_DNF_POS, cfg->digital_filter);
    if (cfg->mode == I2C_MODE_SMBUS_DEVICE) {
        cr1 |= I2C_CR1_SMBDEN_MASK;
    } else if (cfg->mode == I2C_MODE_SMBUS_HOST) {
        cr1 |= I2C_CR1_SMBHEN_MASK;
    }
    i2c->cr1     = cr1;
    i2c->timingr = cfg->timing & I2C_TIMINGR_VALID_MASK;

    i2c->oar1 = 0UL;
    if (cfg->own_addr1 != 0U) {
        oar1 = I2C_OAR1_OA1EN_MASK | ((uint32_t)cfg->own_addr1 & I2C_OAR1_OA1_MASK);
        if (cfg->addr_mode == I2C_ADDR_MODE_10BIT) {
            oar1 |= I2C_OAR1_OA1MODE_MASK;
        }
        i2c->oar1 = oar1;
    }

    i2c->cr2 = (cfg->ack_enable ? 0UL : I2C_CR2_NACK_MASK) |
               ((cfg->addr_mode == I2C_ADDR_MODE_10BIT) ? I2C_CR2_ADD10_MASK : 0UL);
}

void i2c_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_PE_MASK;
}

void i2c_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= ~I2C_CR1_PE_MASK;
}

void i2c_transfer_config(i2c_reg_t *i2c, uint16_t addr, uint8_t nbytes,
                         i2c_end_mode_t end_mode, i2c_req_t req)
{
    uint32_t cr2;

    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_END_MODE_VALID(end_mode));
    MH_ASSERT(I2C_REQ_VALID(req));

    cr2 = i2c->cr2;

    cr2 &= ~(I2C_CR2_SADD_MASK | I2C_CR2_NBYTES_MASK | I2C_CR2_RELOAD_MASK |
             I2C_CR2_AUTOEND_MASK | I2C_CR2_RD_WRN_MASK | I2C_CR2_START_MASK |
             I2C_CR2_STOP_MASK);

    cr2 |= ((uint32_t)addr & I2C_CR2_SADD_MASK);
    cr2 |= MH_FIELD_PREP(I2C_CR2_NBYTES_MASK, I2C_CR2_NBYTES_POS, nbytes);

    if (end_mode == I2C_END_AUTO) {
        cr2 |= I2C_CR2_AUTOEND_MASK;
    } else if (end_mode == I2C_END_RELOAD) {
        cr2 |= I2C_CR2_RELOAD_MASK;
    }

    if (req == I2C_REQ_START_WR) {
        cr2 |= I2C_CR2_START_MASK;
    } else if (req == I2C_REQ_START_RD) {
        cr2 |= (I2C_CR2_START_MASK | I2C_CR2_RD_WRN_MASK);
    } else if (req == I2C_REQ_STOP) {
        cr2 |= I2C_CR2_STOP_MASK;
    }

    i2c->cr2 = cr2;
}

void i2c_data_send(i2c_reg_t *i2c, uint8_t data)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->txdr = (uint32_t)data;
}

uint8_t i2c_data_recv(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return (uint8_t)(i2c->rxdr & I2C_RXDR_DATA_MASK);
}

void i2c_dma_enable(i2c_reg_t *i2c, i2c_dma_mask_t dma_req)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= dma_req;
}

void i2c_dma_disable(i2c_reg_t *i2c, i2c_dma_mask_t dma_req)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= ~dma_req;
}

void i2c_it_enable(i2c_reg_t *i2c, i2c_it_mask_t it_mask)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= it_mask;
}

void i2c_it_disable(i2c_reg_t *i2c, i2c_it_mask_t it_mask)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= ~it_mask;
}

bool i2c_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flag)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return ((i2c->isr & flag) != 0UL);
}

void i2c_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->icr = flags;
}

void i2c_clock_stretch_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT((i2c->cr1 & I2C_CR1_PE_MASK) == 0U);
    MH_REG_MOD(i2c->cr1, I2C_CR1_NOSTRETCH_MASK,
               !enable ? I2C_CR1_NOSTRETCH_MASK : 0U);
}

void i2c_stop_wakeup_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(i2c == I2C1);
    MH_ASSERT((i2c->cr1 & I2C_CR1_PE_MASK) == 0U);
    MH_REG_MOD(i2c->cr1, I2C_CR1_WUPEN_MASK,
               enable ? I2C_CR1_WUPEN_MASK : 0U);
}

void i2c_general_call_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr1, I2C_CR1_GCEN_MASK,
               enable ? I2C_CR1_GCEN_MASK : 0U);
}

void i2c_slave_byte_control_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr1, I2C_CR1_SBC_MASK,
               enable ? I2C_CR1_SBC_MASK : 0U);
}

void i2c_ten_bit_read_header_only_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr2, I2C_CR2_HEAD10R_MASK,
               enable ? I2C_CR2_HEAD10R_MASK : 0U);
}

void i2c_acknowledge_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr2, I2C_CR2_NACK_MASK,
               !enable ? I2C_CR2_NACK_MASK : 0U);
}

void i2c_smbus_alert_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr1, I2C_CR1_ALERTEN_MASK,
               enable ? I2C_CR1_ALERTEN_MASK : 0U);
}

void i2c_pec_calculation_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr1, I2C_CR1_PECEN_MASK,
               enable ? I2C_CR1_PECEN_MASK : 0U);
}

void i2c_pec_request_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr2, I2C_CR2_PECBYTE_MASK,
               enable ? I2C_CR2_PECBYTE_MASK : 0U);
}

void i2c_own_address2_enable_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->oar2, I2C_OAR2_OA2EN_MASK,
               enable ? I2C_OAR2_OA2EN_MASK : 0U);
}

void i2c_own_address2_config(i2c_reg_t *i2c, uint8_t addr, i2c_address2_mask_t mask)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_ADDRESS2_VALID(addr));
    MH_ASSERT(I2C_ADDRESS2_MASK_VALID(mask));
    MH_ASSERT((i2c->oar2 & I2C_OAR2_OA2EN_MASK) == 0U);
    MH_REG_MOD(i2c->oar2, I2C_OAR2_OA2_MASK | I2C_OAR2_OA2MSK_MASK,
               MH_FIELD_PREP(I2C_OAR2_OA2_MASK, I2C_OAR2_OA2_POS, addr) |
               MH_FIELD_PREP(I2C_OAR2_OA2MSK_MASK, I2C_OAR2_OA2MSK_POS, mask));
}

void i2c_addressing_mode_set(i2c_reg_t *i2c, i2c_addr_mode_t mode)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_ADDR_MODE_VALID(mode));
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    MH_REG_MOD(i2c->cr2, I2C_CR2_ADD10_MASK,
               mode == I2C_ADDR_MODE_10BIT ? I2C_CR2_ADD10_MASK : 0U);
}

uint8_t i2c_matched_address_get(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return (uint8_t)MH_FIELD_GET(I2C_ISR_ADDCODE_MASK, I2C_ISR_ADDCODE_POS, i2c->isr);
}

i2c_direction_t i2c_matched_direction_get(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return ((i2c->isr & I2C_ISR_DIR_MASK) != 0U) ? I2C_DIRECTION_READ : I2C_DIRECTION_WRITE;
}

bool i2c_it_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flags)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_IRQ_FLAGS_VALID(flags));
    const uint32_t enables = i2c->cr1;
    const uint32_t pending = i2c->isr & flags;

    return ((pending & enables & (I2C_FLAG_TXIS | I2C_FLAG_RXNE | I2C_FLAG_ADDR |
                                  I2C_FLAG_NACKF | I2C_FLAG_STOPF | I2C_FLAG_TC)) != 0U) ||
           (((pending & I2C_FLAG_TCR) != 0U) && ((enables & I2C_CR1_TCIE_MASK) != 0U)) ||
           (((pending & I2C_IRQ_ERROR_FLAGS) != 0U) && ((enables & I2C_CR1_ERRIE_MASK) != 0U));
}

void i2c_clock_timeout_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->timeoutr, I2C_TIMEOUTR_TIMOUTEN_MASK,
               enable ? I2C_TIMEOUTR_TIMOUTEN_MASK : 0U);
}

void i2c_idle_clock_timeout_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->timeoutr, I2C_TIMEOUTR_TIDLE_MASK,
               enable ? I2C_TIMEOUTR_TIDLE_MASK : 0U);
}

void i2c_extended_clock_timeout_set(i2c_reg_t *i2c, bool enable)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->timeoutr, I2C_TIMEOUTR_TEXTEN_MASK,
               enable ? I2C_TIMEOUTR_TEXTEN_MASK : 0U);
}

void i2c_timeout_a_set(i2c_reg_t *i2c, uint16_t value)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_TIMEOUT_VALUE_VALID(value));
    MH_ASSERT((i2c->timeoutr & I2C_TIMEOUTR_TIMOUTEN_MASK) == 0U);
    MH_REG_MOD(i2c->timeoutr, I2C_TIMEOUTR_TIMEOUTA_MASK,
               MH_FIELD_PREP(I2C_TIMEOUTR_TIMEOUTA_MASK, I2C_TIMEOUTR_TIMEOUTA_POS, value));
}

void i2c_timeout_b_set(i2c_reg_t *i2c, uint16_t value)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_TIMEOUT_VALUE_VALID(value));
    MH_ASSERT((i2c->timeoutr & I2C_TIMEOUTR_TEXTEN_MASK) == 0U);
    MH_REG_MOD(i2c->timeoutr, I2C_TIMEOUTR_TIMEOUTB_MASK,
               MH_FIELD_PREP(I2C_TIMEOUTR_TIMEOUTB_MASK, I2C_TIMEOUTR_TIMEOUTB_POS, value));
}

uint8_t i2c_pec_get(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return (uint8_t)(i2c->pecr & I2C_PECR_PEC_MASK);
}

void i2c_target_address_set(i2c_reg_t *i2c, uint16_t address)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(address <= I2C_CR2_SADD_MASK);
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    MH_REG_MOD(i2c->cr2, I2C_CR2_SADD_MASK, address & I2C_CR2_SADD_MASK);
}

void i2c_transfer_count_set(i2c_reg_t *i2c, uint8_t count)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    MH_REG_MOD(i2c->cr2, I2C_CR2_NBYTES_MASK,
               MH_FIELD_PREP(I2C_CR2_NBYTES_MASK, I2C_CR2_NBYTES_POS, count));
}

void i2c_transfer_end_set(i2c_reg_t *i2c, i2c_end_mode_t mode)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_END_MODE_VALID(mode));
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    uint32_t value = 0U;

    if (mode == I2C_END_AUTO) {
        value = I2C_CR2_AUTOEND_MASK;
    } else if (mode == I2C_END_RELOAD) {
        value = I2C_CR2_RELOAD_MASK;
    }
    MH_REG_MOD(i2c->cr2, I2C_CR2_AUTOEND_MASK | I2C_CR2_RELOAD_MASK, value);
}

void i2c_master_direction_set(i2c_reg_t *i2c, i2c_direction_t direction)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_DIRECTION_VALID(direction));
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    MH_REG_MOD(i2c->cr2, I2C_CR2_RD_WRN_MASK,
               direction == I2C_DIRECTION_READ ? I2C_CR2_RD_WRN_MASK : 0U);
}

void i2c_start_generate(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT((i2c->cr2 & I2C_CR2_START_MASK) == 0U);
    i2c->cr2 |= I2C_CR2_START_MASK;
}

void i2c_stop_generate(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr2 |= I2C_CR2_STOP_MASK;
}

void i2c_software_reset(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));

    i2c->cr1 &= ~I2C_CR1_PE_MASK;
    /* Dummy read to keep PE low for at least 3 APB clock cycles */
    (void)i2c->cr1;
    i2c->cr1 |= I2C_CR1_PE_MASK;
}

void i2c_it_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t it_flags)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->icr = it_flags;
}

uint32_t i2c_register_read(const i2c_reg_t *i2c, i2c_reg_offset_t reg)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_REG_OFFSET_VALID(reg));

    switch (reg) {
    case I2C_REG_CR1:
        return i2c->cr1;
    case I2C_REG_CR2:
        return i2c->cr2;
    case I2C_REG_OAR1:
        return i2c->oar1;
    case I2C_REG_OAR2:
        return i2c->oar2;
    case I2C_REG_TIMINGR:
        return i2c->timingr;
    case I2C_REG_TIMEOUTR:
        return i2c->timeoutr;
    case I2C_REG_ISR:
        return i2c->isr;
    case I2C_REG_ICR:
        return i2c->icr;
    case I2C_REG_PECR:
        return i2c->pecr;
    case I2C_REG_RXDR:
        return i2c->rxdr;
    case I2C_REG_TXDR:
        return i2c->txdr;
    default:
        return 0UL;
    }
}
