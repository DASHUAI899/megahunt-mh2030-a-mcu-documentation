/**
 * @file    main.c
 * @brief   TIM3 CH2 high-level pulse width input capture on PA7 example.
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

static usart_reg_t *const g_usart_test = USART1;
static volatile uint8_t   g_tim3_capture_sta;
static volatile uint16_t  g_tim3_capture_val;

static void clk_config(void);
static void uart_init(uint32_t baudrate);
static void tim_config(void);
static int  ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t clocks;
    uint32_t     temp;

    clk_config();
    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("TIM Input Capture Test,TIM3(PA7).\n");

    tim_config();

    while (1) {
        if ((g_tim3_capture_sta & 0x80U) != 0U) {
            temp = (uint32_t)(g_tim3_capture_sta & 0x3FU);
            temp *= 65536UL;
            temp += g_tim3_capture_val;
            bsp_log_info("HIGH:%lu us\n", (unsigned long)temp);
            g_tim3_capture_sta = 0U;
        }
    }
}

static void tim_config(void)
{
    gpio_cfg_t     gpio_cfg;
    tim_base_cfg_t base_cfg;
    tim_ic_cfg_t   ic_cfg;

    rcc_apb1_clock_enable(RCC_APB1_TIM3);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_7, GPIO_AF_1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_7;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_DOWN;
    gpio_init(GPIOA, &gpio_cfg);

    tim_base_cfg_default(&base_cfg);
    base_cfg.period     = 0xFFFFU;
    base_cfg.prescaler  = 72U - 1U;
    base_cfg.clock_div  = TIM_CKD_DIV1;
    base_cfg.count_mode = TIM_COUNT_UP;
    tim_base_init(TIM3, &base_cfg);

    tim_ic_cfg_default(&ic_cfg);
    ic_cfg.channel   = TIM_CH_2;
    ic_cfg.polarity  = TIM_IC_POL_RISING;
    ic_cfg.selection = TIM_IC_SEL_DIRECT;
    ic_cfg.prescaler = TIM_IC_PSC_DIV1;
    ic_cfg.filter    = 0x00U;
    tim_ic_init(TIM3, &ic_cfg);

    nvic_irq_enable(TIM3_IRQn, 1U);
    tim_it_enable(TIM3, TIM_IT_UPDATE | TIM_IT_CC2);
    tim_enable(TIM3);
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

void TIM3_IRQHandler(void)
{
    if ((g_tim3_capture_sta & 0x80U) == 0U) {
        if (tim_it_flag_get(TIM3, TIM_IT_UPDATE)) {
            if ((g_tim3_capture_sta & 0x40U) != 0U) {
                if ((g_tim3_capture_sta & 0x3FU) == 0x3FU) {
                    g_tim3_capture_sta |= 0x80U;
                    g_tim3_capture_val = 0xFFFFU;
                } else {
                    g_tim3_capture_sta++;
                }
            }
        }
        if (tim_it_flag_get(TIM3, TIM_IT_CC2)) {
            if ((g_tim3_capture_sta & 0x40U) != 0U) {
                g_tim3_capture_sta |= 0x80U;
                g_tim3_capture_val = (uint16_t)tim_ccr_get(TIM3, TIM_CH_2);
                tim_ic_polarity_set(TIM3, TIM_CH_2, TIM_IC_POL_RISING);
            } else {
                g_tim3_capture_sta = 0U;
                g_tim3_capture_val = 0U;
                tim_counter_set(TIM3, 0U);
                g_tim3_capture_sta |= 0x40U;
                tim_ic_polarity_set(TIM3, TIM_CH_2, TIM_IC_POL_FALLING);
            }
        }
    }
    tim_it_flag_clear(TIM3, TIM_IT_CC2 | TIM_IT_UPDATE);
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
