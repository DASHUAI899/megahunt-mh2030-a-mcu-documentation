/**
 * @file    at24cxx.c
 * @brief   AT24Cxx I2C EEPROM driver implementation for MH2030A.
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

#include "at24cxx.h"

static uint32_t s_at24cxx_timeout = 0UL;
static uint8_t  s_at24cxx_addr    = 0U;
static uint8_t  s_at24cxx_datanum = 0U;

static uint32_t at24cxx_timeout_callback(void)
{
    return AT24CXX_FAIL;
}

static void at24cxx_i2c_init(void)
{
    gpio_cfg_t gpio_cfg;
    i2c_cfg_t i2c_cfg;

    i2c_deinit(AT24CXX_I2C);

    rcc_ahb_clock_enable(RCC_AHB_GPIOB);
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_8 | GPIO_PIN_9;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_OD;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);
    gpio_af_set(GPIOB, GPIO_PIN_8 | GPIO_PIN_9, GPIO_AF_1);

    rcc_apb1_clock_enable(RCC_APB1_I2C1);
    i2c_cfg_default(&i2c_cfg);
    i2c_cfg.ack_enable     = true;
    i2c_cfg.addr_mode      = I2C_ADDR_MODE_7BIT;
    i2c_cfg.analog_filter  = true;
    i2c_cfg.digital_filter = 0U;
    i2c_cfg.mode           = I2C_MODE_I2C;
    i2c_cfg.own_addr1      = 0x00U;
    i2c_cfg.timing         = 0x30E32E44UL;
    i2c_init(AT24CXX_I2C, &i2c_cfg);

    rcc_i2c1_clock_source_set(RCC_I2C1_SRC_SYSCLK);
    i2c_enable(AT24CXX_I2C);
}

void at24cxx_init(void)
{
    at24cxx_i2c_init();
    s_at24cxx_addr = AT24CXX_HW_ADDRESS;
}

static uint32_t at24cxx_wait_standby(void)
{
    volatile uint32_t trials = 0UL;

    do {
        s_at24cxx_timeout = AT24CXX_FLAG_TIMEOUT;
        i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_NACKF | I2C_FLAG_STOPF);
        i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 0U, I2C_END_AUTO, I2C_REQ_START_WR);

        while (s_at24cxx_timeout-- != 0UL) {
        }

        if (trials++ == AT24CXX_MAX_TRIALS_NUMBER) {
            return at24cxx_timeout_callback();
        }
    } while (i2c_flag_get(AT24CXX_I2C, I2C_FLAG_NACKF));

    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}

static uint32_t at24cxx_write_page(const uint8_t *buf, uint16_t write_addr, const uint8_t *num_bytes)
{
    uint32_t data_num = 0UL;

#if defined(AT24C04) || defined(AT24C08) || defined(AT24C16) || defined(AT24C32) || defined(AT24C64)
    i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 2U, I2C_END_RELOAD, I2C_REQ_START_WR);
#else
    i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 1U, I2C_END_RELOAD, I2C_REQ_START_WR);
#endif

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TXIS)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

#if defined(AT24C04) || defined(AT24C08) || defined(AT24C16) || defined(AT24C32) || defined(AT24C64)
    i2c_data_send(AT24CXX_I2C, (uint8_t)((write_addr & 0xFF00U) >> 8U));

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TXIS)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }
#endif

    i2c_data_send(AT24CXX_I2C, (uint8_t)(write_addr & 0x00FFU));

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TCR)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

    i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, *num_bytes, I2C_END_AUTO, I2C_REQ_NONE);

    while (data_num != *num_bytes) {
        s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
        while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TXIS)) {
            if ((s_at24cxx_timeout--) == 0UL) {
                return at24cxx_timeout_callback();
            }
        }
        i2c_data_send(AT24CXX_I2C, buf[data_num]);
        data_num++;
    }

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_STOPF)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}

void at24cxx_write_buffer(const uint8_t *buf, uint16_t write_addr, uint16_t num_bytes)
{
    uint16_t addr        = write_addr % AT24CXX_PAGESIZE;
    uint16_t count       = AT24CXX_PAGESIZE - addr;
    uint16_t num_of_page = num_bytes / AT24CXX_PAGESIZE;
    uint16_t num_single  = num_bytes % AT24CXX_PAGESIZE;

    if (addr == 0U) {
        if (num_of_page == 0U) {
            s_at24cxx_datanum = (uint8_t)num_single;
            at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
            at24cxx_wait_standby();
        } else {
            while (num_of_page-- != 0U) {
                s_at24cxx_datanum = AT24CXX_PAGESIZE;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();
                write_addr += AT24CXX_PAGESIZE;
                buf += AT24CXX_PAGESIZE;
            }
            if (num_single != 0U) {
                s_at24cxx_datanum = (uint8_t)num_single;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();
            }
        }
    } else {
        if (num_of_page == 0U) {
            if (num_bytes > count) {
                s_at24cxx_datanum = (uint8_t)count;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();

                s_at24cxx_datanum = (uint8_t)(num_bytes - count);
                at24cxx_write_page(buf + count, (uint16_t)(write_addr + count), &s_at24cxx_datanum);
                at24cxx_wait_standby();
            } else {
                s_at24cxx_datanum = (uint8_t)num_single;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();
            }
        } else {
            num_bytes  -= count;
            num_of_page = num_bytes / AT24CXX_PAGESIZE;
            num_single  = num_bytes % AT24CXX_PAGESIZE;

            if (count != 0U) {
                s_at24cxx_datanum = (uint8_t)count;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();
                write_addr += count;
                buf += count;
            }

            while (num_of_page-- != 0U) {
                s_at24cxx_datanum = AT24CXX_PAGESIZE;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
                at24cxx_wait_standby();
                write_addr += AT24CXX_PAGESIZE;
                buf += AT24CXX_PAGESIZE;
            }

            if (num_single != 0U) {
                s_at24cxx_datanum = (uint8_t)num_single;
                at24cxx_write_page(buf, write_addr, &s_at24cxx_datanum);
                at24cxx_wait_standby();
            }
        }
    }
}

uint32_t at24cxx_read_buffer(uint8_t *buf, uint16_t read_addr, uint16_t *num_bytes)
{
    uint32_t count      = (*num_bytes) / 255U;
    uint32_t num_single = (*num_bytes) % 255U;
    uint32_t data_num   = 0UL;
    uint32_t start_com  = 0UL;

#if defined(AT24C04) || defined(AT24C08) || defined(AT24C16) || defined(AT24C32) || defined(AT24C64)
    i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 2U, I2C_END_SOFT, I2C_REQ_START_WR);
#else
    i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 1U, I2C_END_SOFT, I2C_REQ_START_WR);
#endif

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TXIS)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

#if defined(AT24C04) || defined(AT24C08) || defined(AT24C16) || defined(AT24C32) || defined(AT24C64)
    i2c_data_send(AT24CXX_I2C, (uint8_t)((read_addr & 0xFF00U) >> 8U));

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TXIS)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }
#endif

    i2c_data_send(AT24CXX_I2C, (uint8_t)(read_addr & 0x00FFU));

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TC)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

    if (count != 0UL) {
        start_com = 1UL;

        while (count != 0UL) {
            if (start_com == 0UL) {
                s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
                while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TCR)) {
                    if ((s_at24cxx_timeout--) == 0UL) {
                        return at24cxx_timeout_callback();
                    }
                }
            }

            if ((count == 1UL) && (num_single == 0UL)) {
                i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 255U, I2C_END_AUTO,
                                    (start_com != 0UL) ? I2C_REQ_START_RD : I2C_REQ_NONE);
            } else {
                i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, 255U, I2C_END_RELOAD,
                                    (start_com != 0UL) ? I2C_REQ_START_RD : I2C_REQ_NONE);
            }

            start_com = 0UL;
            data_num  = 0UL;

            while (data_num != 255UL) {
                s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
                while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_RXNE)) {
                    if ((s_at24cxx_timeout--) == 0UL) {
                        return at24cxx_timeout_callback();
                    }
                }
                buf[data_num] = i2c_data_recv(AT24CXX_I2C);
                data_num++;
                (*num_bytes)--;
            }

            buf += data_num;
            count--;
        }

        if (num_single != 0UL) {
            s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
            while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_TCR)) {
                if ((s_at24cxx_timeout--) == 0UL) {
                    return at24cxx_timeout_callback();
                }
            }

            i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, (uint8_t)num_single,
                                I2C_END_AUTO, I2C_REQ_NONE);

            data_num = 0UL;
            while (data_num != num_single) {
                s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
                while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_RXNE)) {
                    if ((s_at24cxx_timeout--) == 0UL) {
                        return at24cxx_timeout_callback();
                    }
                }
                buf[data_num] = i2c_data_recv(AT24CXX_I2C);
                data_num++;
                (*num_bytes)--;
            }
        }
    } else {
        i2c_transfer_config(AT24CXX_I2C, s_at24cxx_addr, (uint8_t)num_single,
                            I2C_END_AUTO, I2C_REQ_START_RD);

        data_num = 0UL;
        while (data_num != num_single) {
            s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
            while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_RXNE)) {
                if ((s_at24cxx_timeout--) == 0UL) {
                    return at24cxx_timeout_callback();
                }
            }
            buf[data_num] = i2c_data_recv(AT24CXX_I2C);
            data_num++;
            (*num_bytes)--;
        }
    }

    s_at24cxx_timeout = AT24CXX_LONG_TIMEOUT;
    while (!i2c_flag_get(AT24CXX_I2C, I2C_FLAG_STOPF)) {
        if ((s_at24cxx_timeout--) == 0UL) {
            return at24cxx_timeout_callback();
        }
    }

    i2c_flag_clear(AT24CXX_I2C, I2C_FLAG_STOPF);
    return AT24CXX_OK;
}
