/**
 * @file    main.c
 * @brief   Hardware divider (DIVSQRT) unsigned and signed division example for MH2030A.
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

#include <stdint.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

static usart_reg_t *const g_log_usart = USART1;

static const uint32_t g_undividend[10] = {
    10U, 11U, 22U, 33U, 44U, 55U, 66U, 77U, 88U, 99U
};
static const uint32_t g_undivisor[10] = {
    65535U, 32768U, 16384U, 8192U, 4096U, 2048U, 1024U, 512U, 256U, 128U
};

static const int32_t g_dividend[10] = {
    -1, 11, -22, 33, -44, 55, -66, 77, -88, 99
};
static const int32_t g_divisor[10] = {
    -32767, 32767, -16384, 16384, -4096, 4096, 2048, -2048, 1024, -1024
};

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static int  ser_putchar(int ch);

int main(void)
{
    uint32_t     i;
    uint32_t     j;
    uint32_t     udivres[2];
    uint32_t     uremainder[2];
    int32_t      divres[2];
    int32_t      remainder[2];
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
    bsp_log_info("DIVSQRT Division Test.\n");

    rcc_ahb_clock_enable(RCC_AHB_DIVSQRT);
    rcc_ahb_reset_enable(RCC_AHB_DIVSQRT);
    rcc_ahb_reset_disable(RCC_AHB_DIVSQRT);

    /* Unsigned division test */
    divsqrt_mode_set(DIVSQRT_MODE_UNSIGNED);
    for (i = 0U; i < (uint32_t)(sizeof(g_undividend) / sizeof(g_undividend[0])); i++) {
        for (j = 0U; j < (uint32_t)(sizeof(g_undivisor) / sizeof(g_undivisor[0])); j++) {
            udivres[0]    = g_undividend[i] / g_undivisor[j];
            uremainder[0] = g_undividend[i] % g_undivisor[j];

            divsqrt_divisor_set((int32_t)g_undivisor[j]);
            divsqrt_dividend_set((int32_t)g_undividend[i]);
            while (divsqrt_flag_get(DIVSQRT_FLAG_OVERFLOW)) {
            }
            udivres[1]    = (uint32_t)divsqrt_quotient_get();
            uremainder[1] = (uint32_t)divsqrt_remainder_get();

            if ((udivres[0] != udivres[1]) || (uremainder[0] != uremainder[1])) {
                bsp_log_err("Error\n");
                bsp_log_err("SW: dividend=%lu, divisor=%lu, quotient=%lu, remainder=%lu\n",
                            (unsigned long)g_undividend[i],
                            (unsigned long)g_undivisor[j],
                            (unsigned long)udivres[0],
                            (unsigned long)uremainder[0]);
                bsp_log_err("HW: dividend=%lu, divisor=%lu, quotient=%lu, remainder=%lu\n",
                            (unsigned long)g_undividend[i],
                            (unsigned long)g_undivisor[j],
                            (unsigned long)udivres[1],
                            (unsigned long)uremainder[1]);
                while (1) {
                }
            }
        }
    }
    bsp_log_info("hardware unsigned division test success\n");

    /* Signed division test */
    divsqrt_mode_set(DIVSQRT_MODE_SIGNED);
    for (i = 0U; i < (uint32_t)(sizeof(g_dividend) / sizeof(g_dividend[0])); i++) {
        for (j = 0U; j < (uint32_t)(sizeof(g_divisor) / sizeof(g_divisor[0])); j++) {
            divres[0]    = g_dividend[i] / g_divisor[j];
            remainder[0] = g_dividend[i] % g_divisor[j];

            divsqrt_divisor_set(g_divisor[j]);
            divsqrt_dividend_set(g_dividend[i]);
            while (divsqrt_flag_get(DIVSQRT_FLAG_OVERFLOW)) {
            }
            divres[1]    = divsqrt_quotient_get();
            remainder[1] = divsqrt_remainder_get();

            if ((divres[0] != divres[1]) || (remainder[0] != remainder[1])) {
                bsp_log_err("Error\n");
                bsp_log_err("SW: dividend=%ld, divisor=%ld, quotient=%ld, remainder=%ld\n",
                            (long)g_dividend[i],
                            (long)g_divisor[j],
                            (long)divres[0],
                            (long)remainder[0]);
                bsp_log_err("HW: dividend=%ld, divisor=%ld, quotient=%ld, remainder=%ld\n",
                            (long)g_dividend[i],
                            (long)g_divisor[j],
                            (long)divres[1],
                            (long)remainder[1]);
                while (1) {
                }
            }
        }
    }
    bsp_log_info("hardware signed division test success\n");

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
