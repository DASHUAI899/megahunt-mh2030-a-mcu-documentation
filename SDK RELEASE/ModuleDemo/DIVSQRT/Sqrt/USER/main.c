/**
 * @file    main.c
 * @brief   Hardware square-root (DIVSQRT) calculation example for MH2030A.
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

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

static usart_reg_t *const g_log_usart = USART1;

static const uint32_t g_unradicand[10] = {
    121U, 484U, 1089U, 1936U, 3025U, 4356U, 5929U, 7744U, 9801U, 14641U
};

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static int  ser_putchar(int ch);

int main(void)
{
    uint32_t     i;
    uint32_t     usqrt[2];
    rcc_clocks_t clocks;

    clk_config();
    delay_init();
    uart_config(115200U);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMHz, HCLK: %3.1fMHz, PCLK: %3.1fMHz\n",
                 (double)clocks.sysclk / 1000000.0,
                 (double)clocks.hclk / 1000000.0,
                 (double)clocks.pclk / 1000000.0);
    bsp_log_info("DIVSQRT Sqrt Test.\n");

    rcc_ahb_clock_enable(RCC_AHB_DIVSQRT);
    rcc_ahb_reset_enable(RCC_AHB_DIVSQRT);
    rcc_ahb_reset_disable(RCC_AHB_DIVSQRT);

    for (i = 0U; i < (uint32_t)(sizeof(g_unradicand) / sizeof(g_unradicand[0])); i++) {
        usqrt[0] = (uint32_t)sqrt((double)g_unradicand[i]);

        divsqrt_radicand_set(g_unradicand[i]);
        usqrt[1] = divsqrt_sqrt_get();

        if (usqrt[0] != usqrt[1]) {
            bsp_log_err("SW: radicand=%lu, sqrt=%lu\n",
                        (unsigned long)g_unradicand[i], (unsigned long)usqrt[0]);
            bsp_log_err("HW: radicand=%lu, sqrt=%lu\n",
                        (unsigned long)g_unradicand[i], (unsigned long)usqrt[1]);
        }
    }
    bsp_log_info("hardware sqrt test success\n");

    while (1) {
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
    gpio_cfg_t  gpio_cfg;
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
    gpio_cfg.pull = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio_cfg);

    usart_cfg_default(&usart_cfg);
    usart_cfg.baudrate  = baudrate;
    usart_cfg.word_len  = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity    = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode      = USART_MODE_TX_RX;

    usart_it_enable(g_log_usart, USART_IT_RXNE);
    usart_init(g_log_usart, &usart_cfg);
    usart_enable(g_log_usart);
}

static int ser_putchar(int ch)
{
    while (!usart_flag_get(g_log_usart, USART_FLAG_TC)) {
    }
    usart_data_send(g_log_usart, (uint8_t)ch);
    return ch;
}

int fputc(int ch, FILE *f)
{
    (void)f;
    if (ch == '\n') {
        (void)ser_putchar('\r');
    }
    return ser_putchar(ch);
}
