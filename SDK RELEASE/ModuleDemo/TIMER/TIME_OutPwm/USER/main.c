/**
 * @file    main.c
 * @brief   TIM3 CH2 PWM output on PA7 example.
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
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

static usart_reg_t *const g_usart_test = USART1;
static rcc_clocks_t       g_clocks;

static void clk_config(void);
static void uart_init(uint32_t baudrate);
static void tim_config(void);
static int  ser_put_char(int ch);

int main(void)
{
    clk_config();
    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&g_clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)g_clocks.sysclk / 1000000.0f,
                 (float)g_clocks.hclk / 1000000.0f,
                 (float)g_clocks.pclk / 1000000.0f);

    bsp_log_info("TIME OUT Test,TIM3(PA7).\n");

    tim_config();

    while (1) {
    }
}

static void tim_config(void)
{
    gpio_cfg_t     gpio_cfg;
    tim_base_cfg_t base_cfg;
    tim_oc_cfg_t   oc_cfg;

    rcc_apb1_clock_enable(RCC_APB1_TIM3);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_7, GPIO_AF_1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_7;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_DOWN;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_init(GPIOA, &gpio_cfg);

    tim_base_cfg_default(&base_cfg);
    base_cfg.period     = 99U;
    base_cfg.prescaler  = (uint16_t)(g_clocks.pclk / 1000000UL - 1UL);
    base_cfg.clock_div  = TIM_CKD_DIV1;
    base_cfg.count_mode = TIM_COUNT_UP;
    tim_base_init(TIM3, &base_cfg);

    tim_oc_cfg_default(&oc_cfg);
    oc_cfg.mode            = TIM_OC_MODE_PWM2;
    oc_cfg.output_enable   = true;
    oc_cfg.output_n_enable = true;
    oc_cfg.pulse           = 99U / 2U;
    oc_cfg.polarity        = TIM_POL_LOW;
    oc_cfg.n_polarity      = TIM_POL_LOW;
    oc_cfg.idle_high       = true;
    oc_cfg.n_idle_high     = false;
    tim_oc_init(TIM3, TIM_CH_2, &oc_cfg);

    tim_oc_preload_enable(TIM3, TIM_CH_2);
    tim_arr_preload_enable(TIM3);
    tim_enable(TIM3);
    tim_pwm_output_enable(TIM3);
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

static void uart_init(uint32_t baudrate)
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
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg_default(&gpio_cfg);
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

    usart_init(g_usart_test, &usart_cfg);
    usart_enable(g_usart_test);
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(g_usart_test, USART_FLAG_TC)) {
    }
    usart_data_send(g_usart_test, (uint16_t)(ch & 0xFF));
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
