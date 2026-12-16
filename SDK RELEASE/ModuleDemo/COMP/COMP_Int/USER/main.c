/**
 * @file    main.c
 * @brief   Analog comparator (COMP1) EXTI interrupt example for MH2030A.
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

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void comp_config(void);
static void nvic_config(void);
static int  ser_putchar(int ch);

int main(void)
{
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
    bsp_log_info("COMP Int Test.\n");
    bsp_log_info("COMP1 Inp -- PA3\n");
    bsp_log_info("COMP1 Inm -- PA5\n");
    bsp_log_info("COMP1 Out -- PB8\n");

    comp_config();
    nvic_config();

    while (1) {
    }
}

static void comp_config(void)
{
    gpio_cfg_t gpio_cfg;
    comp_cfg_t comp_cfg;
    exti_cfg_t exti_cfg;

    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA | RCC_AHB_GPIOB);

    /* Configure EXTI line 21 for COMP1 output rising and falling edges */
    exti_cfg_default(&exti_cfg);
    exti_cfg.lines   = EXTI_LINE_21;
    exti_cfg.mode    = EXTI_MODE_INTERRUPT;
    exti_cfg.trigger = EXTI_TRIG_RISING_FALLING;
    exti_cfg.enable  = true;
    exti_init(&exti_cfg);

    /* Configure PB8 (COMP1_OUT) and PB9 (COMP2_OUT) alternate function AF7 */
    gpio_af_set(GPIOB, GPIO_PIN_8 | GPIO_PIN_9, GPIO_AF_7);

    /* Configure PA3 (COMP1 INP) and PA5 (COMP1 INM) as analog inputs */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_3 | GPIO_PIN_5;
    gpio_cfg.mode  = GPIO_MODE_ANALOG;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    /* Configure PB8 (COMP1 OUT) as alternate function push-pull */
    gpio_cfg.pins  = GPIO_PIN_8;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);

    /* Configure and enable COMP1 */
    comp_cfg_default(&comp_cfg);
    comp_cfg.inverting_input = COMP_INM_IO_PA5_PA6;
    comp_cfg.inphase_input   = COMP_INP_PA3;
    comp_cfg.hysteresis      = COMP_HYST_LOW;
    comp_cfg.mode            = COMP_MODE_MEDIUM_SPEED;
    comp_cfg.output          = COMP_OUT_NONE;
    comp_cfg.polarity        = COMP_POL_NON_INVERTED;
    comp_init(COMP_ID_1, &comp_cfg);

    comp_window_disable();
    comp_enable(COMP_ID_1);
}

static void nvic_config(void)
{
    exti_flag_clear(EXTI_LINE_21);
    nvic_irq_enable(ADC1_COMP_IRQn, 0U);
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

void ADC1_COMP_IRQHandler(void)
{
    if (exti_flag_get(EXTI_LINE_21)) {
        bsp_log_info("%s\n", __func__);
        exti_flag_clear(EXTI_LINE_21);
    }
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
