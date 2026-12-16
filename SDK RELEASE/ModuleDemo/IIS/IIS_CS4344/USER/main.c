/**
 * @file    main.c
 * @brief   I2S (SPI2) CS4344 audio DAC DMA playback demo for MH2030A.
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
#include "audio.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030a.h"

#define DMA1_CH5_REMAP_SPI2_TX (3U)

static usart_reg_t *const s_usart_test = USART1;
static volatile uint8_t   s_dma_done   = 0U;

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void iis_config(void);
static void dma_config(void);
static void nvic_config(void);
static void gpio_config(void);

int main(void)
{
    rcc_clocks_t clocks;

    clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);
    bsp_log_info("IIS CS4344 Test.\n");

    iis_config();
    gpio_config();
    dma_config();
    nvic_config();

    dma_enable(DMA1_CH5);

    while (1) {
        if (s_dma_done == 1U) {
            bsp_log_info("IIS DMA Data Send Success\n");
            s_dma_done = 0U;

            dma_config();
            dma_enable(DMA1_CH5);
        }
    }
}

static void gpio_config(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_8;
    gpio_cfg.mode  = GPIO_MODE_OUTPUT;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_pin_set(GPIOA, GPIO_PIN_8);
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

static void nvic_config(void)
{
    nvic_irq_enable(DMA1_Channel4_5_IRQn, 0U);
}

static void iis_config(void)
{
    gpio_cfg_t gpio_cfg;
    i2s_cfg_t i2s_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOB);
    rcc_apb1_clock_enable(RCC_APB1_SPI2);

    gpio_af_set(GPIOB, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_AF_0);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);

    spi_deinit(SPI2);
    i2s_cfg_default(&i2s_cfg);
    i2s_cfg.mode        = I2S_MODE_MASTER_TX;
    i2s_cfg.standard    = I2S_STD_PHILIPS;
    i2s_cfg.data_format = I2S_DATA_16B;
    i2s_cfg.audio_freq  = 4000UL;
    i2s_cfg.cpol        = SPI_CPOL_LOW;
    i2s_cfg.mclk_output = true;
    i2s_init(SPI2, &i2s_cfg);

    spi_dma_enable(SPI2, SPI_DMA_TX);
    i2s_enable(SPI2);
}

static void dma_config(void)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);

    dma_deinit(DMA1_CH5);

    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)&SPI2->dr;
    dma_cfg.mem_addr     = (uint32_t)DATA;
    dma_cfg.dir          = DMA_DIR_MEM_TO_PERIPH;
    dma_cfg.count        = DATA_LEN;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.periph_width = DMA_WIDTH_16BIT;
    dma_cfg.mem_width    = DMA_WIDTH_16BIT;
    dma_cfg.circular     = false;
    dma_cfg.priority     = DMA_PRIO_VERY_HIGH;
    dma_init(DMA1_CH5, &dma_cfg);

    dma_it_enable(DMA1_CH5, DMA_IT_TC);
    dma_remap_set(DMA1, 5U, DMA1_CH5_REMAP_SPI2_TX);
    dma_disable(DMA1_CH5);
}

void DMA1_Channel4_5_IRQHandler(void)
{
    if (dma_flag_get(DMA1, DMA1_FLAG_TC5)) {
        dma_flag_clear(DMA1, DMA1_FLAG_TC5);
        dma_disable(DMA1_CH5);
        s_dma_done = 1U;
    }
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
