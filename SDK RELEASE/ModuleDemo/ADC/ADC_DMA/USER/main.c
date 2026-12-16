/**
 * @file    main.c
 * @brief   ADC multi-channel DMA circular sampling example for MH2030A.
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
static uint16_t g_adc_buffer[2];

static void clk_config(void);
static void uart_config(uint32_t baudrate);
static void adc_config(void);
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
    bsp_log_info("ADC DMA Test\n");

    adc_config();

    while (1) {
        delay_ms(1000U);
        bsp_log_info("Conv Channel 5 = %u\n", (unsigned int)g_adc_buffer[0]);
        bsp_log_info("Conv Channel 6 = %u\n", (unsigned int)g_adc_buffer[1]);
        bsp_log_info("\n");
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

static void adc_config(void)
{
    gpio_cfg_t gpio_cfg;
    dma_cfg_t  dma_cfg;
    adc_cfg_t  adc_cfg;

    adc_deinit(ADC1);

    rcc_ahb_clock_enable(RCC_AHB_GPIOA | RCC_AHB_DMA1);
    rcc_apb2_clock_enable(RCC_APB2_ADC1);

    /* Configure PA5 (ADC_IN5) and PA6 (ADC_IN6) as analog inputs */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins = GPIO_PIN_5 | GPIO_PIN_6;
    gpio_cfg.mode = GPIO_MODE_ANALOG;
    gpio_cfg.pull = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    /* Configure DMA1 Channel 1 in circular mode for 2 ADC channels */
    dma_deinit(DMA1_CH1);
    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr  = (uint32_t)(&ADC1->dr);
    dma_cfg.mem_addr     = (uint32_t)g_adc_buffer;
    dma_cfg.count        = 2U;
    dma_cfg.dir          = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.periph_width = DMA_WIDTH_16BIT;
    dma_cfg.mem_width    = DMA_WIDTH_16BIT;
    dma_cfg.periph_inc   = false;
    dma_cfg.mem_inc      = true;
    dma_cfg.circular     = true;
    dma_cfg.priority     = DMA_PRIO_MEDIUM;
    dma_init(DMA1_CH1, &dma_cfg);
    dma_enable(DMA1_CH1);

    /* Configure ADC1 in continuous 12-bit upward scan mode */
    adc_cfg_default(&adc_cfg);
    adc_cfg.resolution = ADC_RES_12BIT;
    adc_cfg.continuous = true;
    adc_cfg.trig_edge  = ADC_TRIG_EDGE_NONE;
    adc_cfg.align      = ADC_ALIGN_RIGHT;
    adc_cfg.scan_dir   = ADC_SCAN_UPWARD;
    adc_init(ADC1, &adc_cfg);

    adc_channel_config(ADC1, ADC_CH_5 | ADC_CH_6, ADC_SAMPLE_55_5);
    (void)adc_calibrate(ADC1);

    adc_dma_enable(ADC1, true);
    adc_enable(ADC1);
    while (!adc_flag_get(ADC1, ADC_FLAG_ADRDY)) {
    }

    adc_start(ADC1);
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
