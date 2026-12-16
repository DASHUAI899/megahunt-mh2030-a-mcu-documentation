/**
 * @file    main.c
 * @brief   Internal Flash option byte write-protection (WRP) example for MH2030A.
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
#include <string.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

#define FLASH_TEST_ADDR           (0x08030000UL)
#define FLASH_TEST_SIZE           (512U)
#define FLASH_OB_WRP_PAGES_62_127 MH_BIT(31U)

static usart_reg_t *const g_log_usart = USART1;

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void flash_wrp_protection_test(void);
static void flash_erase_program_test(void);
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

    flash_wrp_protection_test();
    flash_erase_program_test();

    while (1) {
    }
}

static void flash_wrp_protection_test(void)
{
    mh_status_t status;
    uint32_t    current_wrp;
    uint32_t    verify_wrp;

    current_wrp = flash_ob_wrp_get();
    bsp_log_info("[INFO] Current WRP Register: 0x%08lX\n", (unsigned long)current_wrp);
    if ((current_wrp & FLASH_OB_WRP_PAGES_62_127) == 0UL) {
        bsp_log_info("[WARN] Sector 24 (0x08030000~0x08031FFF) is already protected.\n");
        return;
    }

    flash_unlock();
    flash_ob_unlock();

    status = flash_ob_erase();
    if (status != MH_OK) {
        flash_ob_lock();
        flash_lock();
        return;
    }

    status = flash_ob_wrp_enable(FLASH_OB_WRP_PAGES_62_127);
    if (status != MH_OK) {
        bsp_log_err("[ERROR] WRP Configuration Failed! Status: %d\n", (int)status);
        flash_ob_lock();
        flash_lock();
        return;
    }

    verify_wrp = flash_ob_wrp_get();
    bsp_log_info("[INFO] WRP after config: 0x%08lX\n", (unsigned long)verify_wrp);

    flash_ob_launch();
    flash_ob_lock();
}

static void flash_erase_program_test(void)
{
    uint8_t  buff[FLASH_TEST_SIZE];
    uint32_t i;

    flash_unlock();

    memset(buff, 0xFF, sizeof(buff));
    (void)flash_page_erase(FLASH_TEST_ADDR);

    if (memcmp((const void *)FLASH_TEST_ADDR, buff, FLASH_TEST_SIZE) == 0) {
        bsp_log_info("Erase Page Success\n");
    } else {
        bsp_log_err("Erase Page Fail\n");
        while (1) {
        }
    }

    for (i = 0U; i < (FLASH_TEST_SIZE / 2U); i++) {
        (void)flash_halfword_program(FLASH_TEST_ADDR + (2UL * i), 0x5A5AU);
    }

    memset(buff, 0x5A, sizeof(buff));
    if (memcmp((const void *)FLASH_TEST_ADDR, buff, FLASH_TEST_SIZE) == 0) {
        bsp_log_info("Program Half Word Success\n");
    } else {
        bsp_log_err("Program Half Word Fail\n");
        while (1) {
        }
    }

    flash_lock();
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
