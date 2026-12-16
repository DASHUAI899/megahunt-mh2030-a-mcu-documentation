/**
 * @file    main.c
 * @brief   Hardware I2C OLED display demo for MH2030A.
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
#include "bmp.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"
#include "oled.h"

static usart_reg_t *const s_usart_test = USART1;

static void clk_config(void);
static void uart_config(uint32_t baudrate);

int main(void)
{
    rcc_clocks_t clocks;
    uint8_t t = ' ';

    clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("IIC Hardware OLED Test.\n");

    oled_init();

    while (1) {
        oled_show_picture(0U, 0U, 128U, 8U, BMP1);
        delay_ms(500U);

        oled_show_chinese(10U, 0U, 0U, 16U);
        oled_show_chinese(28U, 0U, 1U, 16U);
        oled_show_chinese(46U, 0U, 2U, 16U);
        oled_show_chinese(64U, 0U, 3U, 16U);
        oled_show_chinese(82U, 0U, 4U, 16U);
        oled_show_chinese(100U, 0U, 5U, 16U);

        oled_show_string(25U, 16U, "MEGAHUNT", 16U);
        oled_show_string(20U, 32U, "2023/10/01", 16U);
        oled_show_string(0U, 48U, "ASCII:", 16U);
        oled_show_string(63U, 48U, "CODE:", 16U);
        oled_show_char(48U, 48U, t, 16U);
        t++;
        if (t > '~') {
            t = ' ';
        }
        oled_show_num(103U, 48U, t, 3U, 16U);
        oled_refresh();
        delay_ms(2000U);
        oled_clear();

        oled_show_chinese(16U, 0U, 0U, 24U);
        oled_show_chinese(24U, 20U, 0U, 32U);
        oled_show_chinese(64U, 0U, 0U, 64U);
        oled_refresh();
        delay_ms(2000U);
        oled_clear();

        oled_show_string(0U, 0U, "ABC", 12U);
        oled_show_string(0U, 12U, "ABC", 16U);
        oled_show_string(0U, 28U, "ABC", 24U);
        oled_refresh();
        delay_ms(2000U);

        oled_scroll_display(12U, 4U);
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
