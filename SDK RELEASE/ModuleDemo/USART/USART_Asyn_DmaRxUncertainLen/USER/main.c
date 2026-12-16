/**
 * @file    main.c
 * @brief   USART1 variable-length DMA reception with IDLE interrupt demo for MH2030A.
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

#define RX_BUFFER_SIZE           (256U)
#define DMA1_CH3_REMAP_USART1_RX (8U)

static usart_reg_t *const s_usart_test = USART1;
static uint8_t            s_rx_buf[RX_BUFFER_SIZE];
static volatile uint16_t  s_rx_len   = 0U;
static volatile uint8_t   s_recv_flg = 0U;

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void dma_config(void);
static void usart1_send_data(const uint8_t *data, uint16_t len);

int main(void)
{
    rcc_clocks_t clocks;

    clk_config();
    delay_init();
    uart_config(115200UL);
    dma_config();
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("USART Asyn Dma Rx Uncertain Len Test.\n");

    while (1) {
        if (s_recv_flg != 0U) {
            usart1_send_data((const uint8_t *)"Received: ", 10U);
            usart1_send_data(s_rx_buf, s_rx_len);
            usart1_send_data((const uint8_t *)"\r\n", 2U);

            s_recv_flg = 0U;
            s_rx_len   = 0U;
        }
    }
}

void USART1_IRQHandler(void)
{
    if (usart_it_flag_get(USART1, USART_IT_IDLE)) {
        (void)usart_data_recv(USART1);

        dma_disable(DMA1_CH3);
        s_rx_len   = (uint16_t)(RX_BUFFER_SIZE - dma_count_get(DMA1_CH3));
        s_recv_flg = 1U;

        dma_count_set(DMA1_CH3, RX_BUFFER_SIZE);
        dma_enable(DMA1_CH3);

        usart_it_flag_clear(USART1, USART_IT_IDLE);
    }
}

void DMA1_Channel2_3_IRQHandler(void)
{
    if (dma_flag_get(DMA1, DMA1_FLAG_TC3)) {
        dma_flag_clear(DMA1, DMA1_FLAG_TC3);

        dma_disable(DMA1_CH3);
        s_rx_len   = RX_BUFFER_SIZE;
        s_recv_flg = 1U;

        dma_count_set(DMA1_CH3, RX_BUFFER_SIZE);
        dma_enable(DMA1_CH3);
    }
}

static void usart1_send_data(const uint8_t *data, uint16_t len)
{
    uint16_t i;

    for (i = 0U; i < len; i++) {
        usart_data_send(USART1, data[i]);
        while (!usart_flag_get(USART1, USART_FLAG_TXE)) {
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

    usart_it_enable(USART1, USART_IT_IDLE);
    nvic_irq_enable(USART1_IRQn, 0U);
    usart_enable(s_usart_test);
}

static void dma_config(void)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    dma_deinit(DMA1_CH3);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&USART1->rdr;
    dma_cfg.mem_addr     = (uint32_t)s_rx_buf;
    dma_cfg.dir          = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.count        = RX_BUFFER_SIZE;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_8BIT;
    dma_cfg.mem_width    = DMA_WIDTH_8BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_HIGH;
    dma_init(DMA1_CH3, &dma_cfg);

    dma_remap_set(DMA1, 3U, DMA1_CH3_REMAP_USART1_RX);
    dma_it_enable(DMA1_CH3, DMA_IT_TC);
    nvic_irq_enable(DMA1_Channel2_3_IRQn, 1U);

    dma_enable(DMA1_CH3);
    usart_dma_enable(USART1, USART_DMA_RX);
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
