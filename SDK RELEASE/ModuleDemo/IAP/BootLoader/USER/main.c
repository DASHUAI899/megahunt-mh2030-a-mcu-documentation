/**
 * @file    main.c
 * @brief   IAP bootloader example for jumping to application image on MH2030A.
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

#define APP_ADDRESS   (0x08005000UL)
#define USART_CONSOLE USART1

typedef void (*iap_entry_fn)(void);

static void    clk_config(void);
static void    uart_config(uint32_t baudrate);
static uint8_t get_cmd(void);
static void    iap_load_app(uint32_t app_addr);
static int     ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t clocks;
    uint8_t      cmd;

    clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMHz, HCLK: %3.1fMHz, PCLK: %3.1fMHz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("IAP - BootLoader.\n");
    bsp_log_info("Input 'r' - Jump App.\n");

    while (1) {
        cmd = get_cmd();
        if (cmd == (uint8_t)'r') {
            iap_load_app(APP_ADDRESS);
        }
    }
}

static uint8_t get_cmd(void)
{
    if (usart_flag_get(USART_CONSOLE, USART_FLAG_RXNE)) {
        return (uint8_t)usart_data_recv(USART_CONSOLE);
    }
    return 0U;
}

static void iap_load_app(uint32_t app_addr)
{
    uint32_t     stack_top = *(const volatile uint32_t *)app_addr;
    iap_entry_fn jump_to_app;

    if ((stack_top & 0x2FFE0000UL) == 0x20000000UL) {
        jump_to_app = (iap_entry_fn)(*(const volatile uint32_t *)(app_addr + 4UL));
        __set_MSP(stack_top);
        jump_to_app();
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
