/**
 * @file    main.c
 * @brief   USART1 asynchronous receive interrupt demo for MH2030A.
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

static usart_reg_t *const s_usart_test = USART1;

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void nvic_config(void);

int main(void)
{
    rcc_clocks_t clocks;

    clk_config();
    delay_init();
    uart_config(115200UL);
    nvic_config();
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("USART Asyn Test.\n");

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

static void nvic_config(void)
{
    nvic_irq_enable(USART1_IRQn, 0U);
}

void USART1_IRQHandler(void)
{
    uint16_t cmd;

    if (usart_it_flag_get(s_usart_test, USART_IT_RXNE)) {
        cmd = usart_data_recv(s_usart_test);
        bsp_log_info("accept char :%c\n", (char)cmd);
    }
}

static void bsp_usart_putc(uint8_t ch)
{
    if (ch == '\n') {
        while (!usart_flag_get(s_usart_test, USART_FLAG_TC)) {
        }
        usart_data_send(s_usart_test, '\r');
    }
    while (!usart_flag_get(s_usart_test, USART_FLAG_TC)) {
    }
    usart_data_send(s_usart_test, ch);
}

/* Cross-compiler printf retargeting (Keil AC5/AC6, IAR EWARM, GNU GCC newlib) */
#if defined(__GNUC__) && !defined(__ARMCC_VERSION)
int _write(int fd, char *ptr, int len)
{
    int i;
    (void)fd;
    for (i = 0; i < len; i++) {
        bsp_usart_putc((uint8_t)ptr[i]);
    }
    return len;
}
#elif defined(__ICCARM__)
#include <LowLevelIOInterface.h>
size_t __write(int handle, const unsigned char *buffer, size_t size)
{
    size_t i;
    if (buffer == NULL) {
        return 0;
    }
    if ((handle != _LLIO_STDOUT) && (handle != _LLIO_STDERR)) {
        return _LLIO_ERROR;
    }
    for (i = 0; i < size; i++) {
        bsp_usart_putc(buffer[i]);
    }
    return size;
}
#else
/* Keil MDK (Arm Compiler 5 / Arm Compiler 6 with MicroLIB) */
int fputc(int c, FILE *f)
{
    (void)f;
    bsp_usart_putc((uint8_t)c);
    return c;
}
#endif
