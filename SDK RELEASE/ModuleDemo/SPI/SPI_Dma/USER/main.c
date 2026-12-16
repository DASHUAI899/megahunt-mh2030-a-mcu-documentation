/**
 * @file    main.c
 * @brief   SPI1 full-duplex loopback DMA transfer demo for MH2030A.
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

#define SPI_BUFF_SIZE (256U)

static usart_reg_t *const s_usart_test = USART1;
static uint8_t            s_spi_tx_buf[SPI_BUFF_SIZE];
static uint8_t            s_spi_rx_buf[SPI_BUFF_SIZE];

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void spi_config(void);
static void dma_config(void);

int main(void)
{
    rcc_clocks_t clocks;
    uint16_t i;

    clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("SPI DMA Test.\n");
    bsp_log_info("please connect mo(PA7) and mi(PA6)\n");

    for (i = 0U; i < SPI_BUFF_SIZE; i++) {
        s_spi_tx_buf[i] = (uint8_t)(i + 1U);
    }
    memset(s_spi_rx_buf, 0, sizeof(s_spi_rx_buf));

    spi_config();
    dma_config();

    dma_enable(DMA1_CH2);
    dma_enable(DMA1_CH3);

    while (!dma_flag_get(DMA1, DMA1_FLAG_TC3)) {
    }
    dma_flag_clear(DMA1, DMA1_FLAG_TC3);
    dma_disable(DMA1_CH3);

    delay_ms(100U);
    if (memcmp(s_spi_rx_buf, s_spi_tx_buf, SPI_BUFF_SIZE) == 0) {
        bsp_log_info("SUCCESS\n");
    } else {
        bsp_log_info("FAIL\n");
    }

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

static void dma_config(void)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    /* DMA1 Channel 2: SPI1 RX */
    dma_deinit(DMA1_CH2);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&SPI1->dr;
    dma_cfg.mem_addr     = (uint32_t)s_spi_rx_buf;
    dma_cfg.dir          = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.count        = SPI_BUFF_SIZE;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_8BIT;
    dma_cfg.mem_width    = DMA_WIDTH_8BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH2, &dma_cfg);

    spi_dma_enable(SPI1, SPI_DMA_RX);
    dma_disable(DMA1_CH2);

    /* DMA1 Channel 3: SPI1 TX */
    dma_deinit(DMA1_CH3);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&SPI1->dr;
    dma_cfg.mem_addr     = (uint32_t)s_spi_tx_buf;
    dma_cfg.dir          = DMA_DIR_MEM_TO_PERIPH;
    dma_cfg.count        = SPI_BUFF_SIZE;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_8BIT;
    dma_cfg.mem_width    = DMA_WIDTH_8BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH3, &dma_cfg);

    spi_dma_enable(SPI1, SPI_DMA_TX);
    dma_disable(DMA1_CH3);
}

static void spi_config(void)
{
    gpio_cfg_t gpio_cfg;
    spi_cfg_t spi_cfg;

    rcc_apb2_clock_enable(RCC_APB2_SPI1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF_0);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    spi_cfg_default(&spi_cfg);
    spi_cfg.dir       = SPI_DIR_2LINES_FULL_DUPLEX;
    spi_cfg.role      = SPI_ROLE_MASTER;
    spi_cfg.data_bits = 8U;
    spi_cfg.cpol      = SPI_CPOL_LOW;
    spi_cfg.cpha      = SPI_CPHA_2EDGE;
    spi_cfg.nss       = SPI_NSS_SOFT;
    spi_cfg.baud_div  = SPI_BAUD_DIV256;
    spi_cfg.bit_order = SPI_BIT_ORDER_MSB;
    spi_cfg.crc_poly  = 7U;
    spi_init(SPI1, &spi_cfg);

    spi_rx_fifo_threshold_set(SPI1, SPI_RX_FIFO_QUARTER);
    spi_enable(SPI1);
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
    usart_enable(s_usart_test);
}

void USART1_IRQHandler(void)
{
    uint16_t cmd;

    if (usart_it_flag_get(s_usart_test, USART_IT_RXNE)) {
        cmd = usart_data_recv(s_usart_test);
        bsp_log_info("accept char :%c\n", (char)cmd);
    }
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
