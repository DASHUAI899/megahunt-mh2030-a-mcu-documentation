/**
 * @file    main.c
 * @brief   USART1 asynchronous DMA transmit and receive demo for MH2030A.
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
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

#define DMA_BUF_SIZE (100U)
#define DMA_RX_SIZE  (10U)

static usart_reg_t *const s_usart_test = USART1;
static uint8_t            s_rx_buf[DMA_BUF_SIZE];
static uint8_t            s_tx_buf[DMA_BUF_SIZE];

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void dma_rx_config(uint16_t rx_size);
static void dma_tx_config(uint16_t tx_size);
static void send_buffer_init(void);

int main(void)
{
    rcc_clocks_t clocks;
    uint32_t i;

    clk_config();
    delay_init();
    send_buffer_init();
    uart_config(115200UL);
    dma_rx_config(DMA_RX_SIZE);
    dma_tx_config(DMA_BUF_SIZE);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("USART Asyn Test.\n");

    dma_enable(DMA1_CH3);
    dma_enable(DMA1_CH2);

    while (1) {
        if (dma_flag_get(DMA1, DMA1_FLAG_TC3)) {
            dma_flag_clear(DMA1, DMA1_FLAG_TC3);

            bsp_log_info("USART Recive Sucess.\n");
            for (i = 0UL; i < DMA_RX_SIZE; i++) {
                bsp_log_info("Rx_Data=%x\n", (unsigned int)s_rx_buf[i]);
            }
        }
        if (dma_flag_get(DMA1, DMA1_FLAG_TC2)) {
            dma_flag_clear(DMA1, DMA1_FLAG_TC2);
            bsp_log_info("USART Send Sucess.\n");
        }
    }
}

static void send_buffer_init(void)
{
    uint32_t i;

    for (i = 0UL; i < DMA_BUF_SIZE; i++) {
        s_tx_buf[i] = (uint8_t)i;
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
    usart_dma_enable(s_usart_test, USART_DMA_TX | USART_DMA_RX);
    usart_enable(s_usart_test);
}

static void dma_tx_config(uint16_t tx_size)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&USART1->tdr;
    dma_cfg.mem_addr     = (uint32_t)s_tx_buf;
    dma_cfg.dir          = DMA_DIR_MEM_TO_PERIPH;
    dma_cfg.count        = tx_size;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_8BIT;
    dma_cfg.mem_width    = DMA_WIDTH_8BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_HIGH;
    dma_init(DMA1_CH2, &dma_cfg);
}

static void dma_rx_config(uint16_t rx_size)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&USART1->rdr;
    dma_cfg.mem_addr     = (uint32_t)s_rx_buf;
    dma_cfg.dir          = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.count        = rx_size;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_8BIT;
    dma_cfg.mem_width    = DMA_WIDTH_8BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH3, &dma_cfg);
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
