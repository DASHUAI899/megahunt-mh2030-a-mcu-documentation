/**
 * @file    main.c
 * @brief   PWR Standby mode entry and selectable WKUP pin wakeup example.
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

#define WAKEUP_PIN_4 MH_BIT(11U)
#define WAKEUP_PIN_6 MH_BIT(13U)
#define WAKEUP_PIN_7 MH_BIT(14U)

static usart_reg_t *const g_usart_test = USART1;

static void    clk_config(void);
static void    uart_init(uint32_t baudrate);
static uint8_t get_cmd(void);
static void    wakeup_config(void);
static int     ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t clocks;

    clk_config();
    rcc_apb1_clock_enable(RCC_APB1_PWR);
    rcc_apb2_clock_enable(RCC_APB2_SYSCFG);

    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("PWR Standby Test.\n");

    bsp_log_info("1:Enable WakeUp1 Pin - PA0\n");
    bsp_log_info("2:Enable WakeUp2 Pin - PC13\n");
    bsp_log_info("4:Enable WakeUp4 Pin - PA2\n");
    bsp_log_info("6:Enable WakeUp6 Pin - PB5\n");
    bsp_log_info("7:Enable WakeUp7 Pin - PB15\n");

    wakeup_config();

    bsp_log_info("PWR->csr = 0x%x\n", (unsigned int)PWR->csr);
    bsp_log_info("Please Input 's', Come Standby Mode\n");
    while (get_cmd() != (uint8_t)'s') {
    }
    pwr_standby_mode_enter();

    while (1) {
    }
}

static void wakeup_config(void)
{
    uint8_t cmd;

    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_1 | PWR_WAKEUP_PIN_2 |
                           WAKEUP_PIN_4 | WAKEUP_PIN_6 | WAKEUP_PIN_7);
    while (1) {
        cmd = get_cmd();

        switch (cmd) {
        case '1':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_1);
            bsp_log_info("Enable WakeUp1 Success\n");
            return;

        case '2':
            pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_2);
            bsp_log_info("Enable WakeUp2 Success\n");
            return;

        case '4':
            pwr_wakeup_pin_enable(WAKEUP_PIN_4);
            bsp_log_info("Enable WakeUp4 Success\n");
            return;

        case '6':
            pwr_wakeup_pin_enable(WAKEUP_PIN_6);
            bsp_log_info("Enable WakeUp6 Success\n");
            return;

        case '7':
            pwr_wakeup_pin_enable(WAKEUP_PIN_7);
            bsp_log_info("Enable WakeUp7 Success\n");
            return;

        default:
            break;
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

void EXTI0_1_IRQHandler(void)
{
    exti_flag_clear(EXTI_LINE_0);
}
