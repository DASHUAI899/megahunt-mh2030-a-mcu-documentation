/**
 * @file    main.c
 * @brief   IAP application example with SRAM vector table remap for MH2030A.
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

#define APP_ADDRESS        (0x08005000UL)
#define VECTOR_TABLE_WORDS (0xC0U)
#define INPUT_GPIO_PORT    GPIOB
#define INPUT_GPIO_PIN     GPIO_PIN_0
#define USART_CONSOLE      USART1

volatile uint32_t g_nvic_table[VECTOR_TABLE_WORDS] __attribute__((section(".ARM.__at_0x20000000")));

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void gpio_config(void);
static int  ser_put_char(int ch);

int main(void)
{
    uint32_t     i;
    rcc_clocks_t clocks;

    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);
    for (i = 0U; i < VECTOR_TABLE_WORDS; i++) {
        g_nvic_table[i] = *(const volatile uint32_t *)(APP_ADDRESS + (i * 4U));
    }
    syscfg_memory_remap_set(SYSCFG_REMAP_SRAM);

    clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("APP SYSCLK: %3.1fMHz, HCLK: %3.1fMHz, PCLK: %3.1fMHz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("APP GPIO IOInput Test, Falling edge (PB0).\n");

    gpio_config();

    while (1) {
    }
}

static void gpio_config(void)
{
    gpio_cfg_t gpio_cfg;
    exti_cfg_t exti_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOB);
    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = INPUT_GPIO_PIN;
    gpio_cfg.mode  = GPIO_MODE_INPUT;
    gpio_cfg.speed = GPIO_SPEED_LOW;
    gpio_cfg.pull  = GPIO_PULL_UP;
    gpio_init(INPUT_GPIO_PORT, &gpio_cfg);

    syscfg_exti_line_config(SYSCFG_EXTI_PORT_B, 0U);

    nvic_irq_enable(EXTI0_1_IRQn, 0U);

    exti_cfg_default(&exti_cfg);
    exti_cfg.lines   = EXTI_LINE_0;
    exti_cfg.mode    = EXTI_MODE_INTERRUPT;
    exti_cfg.trigger = EXTI_TRIG_FALLING;
    exti_cfg.enable  = true;
    exti_init(&exti_cfg);
    exti_it_flag_clear(EXTI_LINE_0);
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

    rcc_hclk_prescaler_set(RCC_HCLK_DIV1);
    rcc_pclk_prescaler_set(RCC_PCLK_DIV1);
    rcc_sysclk_source_set(RCC_SYSCLK_SRC_PLL);
    SystemCoreClockUpdate();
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

    gpio_cfg.pins  = GPIO_PIN_10;
    gpio_cfg.pull  = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio_cfg);

    usart_cfg_default(&usart_cfg);
    usart_cfg.baudrate  = baudrate;
    usart_cfg.word_len  = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity    = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode      = USART_MODE_TX_RX;
    usart_init(USART_CONSOLE, &usart_cfg);
    usart_enable(USART_CONSOLE);
}

void EXTI0_1_IRQHandler(void)
{
    if (exti_it_flag_get(EXTI_LINE_0)) {
        delay_ms(10U);
        bsp_log_info("App Falling edge detected\n");
        exti_it_flag_clear(EXTI_LINE_0);
    }
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(USART_CONSOLE, USART_FLAG_TC)) {
    }
    usart_data_send(USART_CONSOLE, (uint8_t)ch);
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
