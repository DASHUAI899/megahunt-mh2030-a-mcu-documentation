/**
 * @file    main.c
 * @brief   I2C interrupt-driven master/slave communication demo for MH2030A.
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

#define BUFF_SIZE       (255U)
#define I2C_SLAVE_ADDR  (0xC0U)

static usart_reg_t *const s_usart_test = USART1;

static uint8_t          s_send_buf[BUFF_SIZE];
static uint8_t          s_recv_buf[BUFF_SIZE];
static volatile uint8_t s_xfer_idx = 0U;

static void    clk_config(void);
static void    i2c_config(void);
static void    uart_config(uint32_t baudrate);
static uint8_t get_cmd(void);

int main(void)
{
    rcc_clocks_t clocks;
    uint16_t i;

    clk_config();
    i2c_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("IIC Int Test.\n");

    for (i = 0U; i < BUFF_SIZE; i++) {
        s_send_buf[i] = (uint8_t)i;
    }
    memset(s_recv_buf, 0, sizeof(s_recv_buf));

    bsp_log_info("'1':Master Send\n");
    bsp_log_info("'2':Slave Receive\n");

    while (1) {
        uint8_t cmd = get_cmd();
        if (cmd == '1') {
            bsp_log_info("'1':Master Send\n");
            s_xfer_idx = 0U;
            i2c_it_enable(I2C1, I2C_IT_TXI);
            i2c_transfer_config(I2C1, I2C_SLAVE_ADDR, BUFF_SIZE, I2C_END_AUTO, I2C_REQ_START_WR);
        } else if (cmd == '2') {
            bsp_log_info("'2':Slave Receive\n");
            s_xfer_idx = 0U;
            i2c_it_enable(I2C1, I2C_IT_ADDRI | I2C_IT_RXI);

            delay_ms(1000U);

            if (memcmp(s_send_buf, s_recv_buf, BUFF_SIZE) == 0) {
                bsp_log_info("IIC Receive Success\n");
            } else {
                bsp_log_info("IIC Receive Fail\n");
            }
        }
    }
}

static void clk_config(void)
{
    rcc_deinit();

    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);

    rcc_pll_disable();

    flash_unlock();
    flash_latency_set(FLASH_LATENCY_2WS);
    flash_lock();

    rcc_pll_config(RCC_PLL_SRC_HSE_PREDIV, 9U, 1U);

    rcc_pll_enable();
    rcc_flag_wait(RCC_FLAG_PLLRDY, true);

    rcc_sysclk_source_set(RCC_SYSCLK_SRC_PLL);
    rcc_hclk_prescaler_set(RCC_HCLK_DIV1);
    rcc_pclk_prescaler_set(RCC_PCLK_DIV1);
}

static void i2c_config(void)
{
    gpio_cfg_t gpio_cfg;
    i2c_cfg_t i2c_cfg;

    rcc_apb1_clock_enable(RCC_APB1_I2C1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOB);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_6 | GPIO_PIN_7;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_OD;
    gpio_cfg.pull  = GPIO_PULL_UP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_init(GPIOB, &gpio_cfg);
    gpio_af_set(GPIOB, GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF_1);

    i2c_cfg_default(&i2c_cfg);
    i2c_cfg.mode           = I2C_MODE_I2C;
    i2c_cfg.own_addr1      = I2C_SLAVE_ADDR;
    i2c_cfg.addr_mode      = I2C_ADDR_MODE_7BIT;
    i2c_cfg.timing         = 0x10420F13UL;
    i2c_cfg.analog_filter  = true;
    i2c_cfg.digital_filter = 0U;
    i2c_cfg.ack_enable     = true;
    i2c_init(I2C1, &i2c_cfg);
    i2c_enable(I2C1);

    nvic_irq_enable(I2C1_IRQn, 0U);
}

static void uart_config(uint32_t baudrate)
{
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_9 | GPIO_PIN_10, GPIO_AF_1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_9;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_10;
    gpio_cfg.mode = GPIO_MODE_AF;
    gpio_cfg.pull = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio_cfg);

    usart_cfg_default(&usart_cfg);
    usart_cfg.baudrate  = baudrate;
    usart_cfg.word_len  = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity    = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode      = USART_MODE_TX_RX;

    usart_init(s_usart_test, &usart_cfg);
    usart_it_enable(s_usart_test, USART_IT_RXNE);
    usart_enable(s_usart_test);
}

void I2C1_IRQHandler(void)
{
    if (i2c_flag_get(I2C1, I2C_FLAG_ADDR)) {
        i2c_flag_clear(I2C1, I2C_FLAG_ADDR);
    }

    if (i2c_flag_get(I2C1, I2C_FLAG_TXIS)) {
        i2c_data_send(I2C1, s_send_buf[s_xfer_idx++]);
    }

    if (i2c_flag_get(I2C1, I2C_FLAG_RXNE)) {
        s_recv_buf[s_xfer_idx++] = i2c_data_recv(I2C1);
    }
}

static uint8_t get_cmd(void)
{
    uint8_t tmp = 0U;

    if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
        tmp = (uint8_t)usart_data_recv(USART1);
    }
    return tmp;
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(s_usart_test, USART_FLAG_TC)) {
    }
    usart_data_send(s_usart_test, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n') {
        ser_put_char('\r');
    }
    return ser_put_char(c);
}
