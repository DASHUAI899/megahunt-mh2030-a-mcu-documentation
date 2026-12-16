/**
 * @file    main.c
 * @brief   TIM14 input capture on internal RTCCLK remap example.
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
static rcc_clocks_t       g_clocks;
static volatile uint32_t  g_test_cnt;

static void clk_config(void);
static void uart_init(uint32_t baudrate);
static void rtcclk_config(void);
static void tim_config(void);
static int  ser_put_char(int ch);

int main(void)
{
    clk_config();
    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&g_clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)g_clocks.sysclk / 1000000.0f,
                 (float)g_clocks.hclk / 1000000.0f,
                 (float)g_clocks.pclk / 1000000.0f);

    bsp_log_info("TIME14 IN RTCCLK Test.\n");

    rtcclk_config();
    tim_config();

    while (1) {
        delay_ms(1000U);
        bsp_log_info("testcnt = %lu\n", (unsigned long)g_test_cnt);
    }
}

static void tim_config(void)
{
    tim_base_cfg_t base_cfg;
    tim_ic_cfg_t   ic_cfg;

    rcc_apb1_clock_enable(RCC_APB1_TIM14);

    tim_base_cfg_default(&base_cfg);
    base_cfg.period     = 99U;
    base_cfg.prescaler  = (uint16_t)(g_clocks.pclk / 1000000UL - 1UL);
    base_cfg.clock_div  = TIM_CKD_DIV1;
    base_cfg.count_mode = TIM_COUNT_UP;
    tim_base_init(TIM14, &base_cfg);

    tim_ic_cfg_default(&ic_cfg);
    ic_cfg.channel   = TIM_CH_1;
    ic_cfg.polarity  = TIM_IC_POL_RISING;
    ic_cfg.selection = TIM_IC_SEL_DIRECT;
    ic_cfg.prescaler = TIM_IC_PSC_DIV1;
    ic_cfg.filter    = 0x00U;
    tim_ic_init(TIM14, &ic_cfg);

    tim_remap_set(TIM14, TIM14_REMAP_RTCCLK);

    nvic_irq_enable(TIM14_IRQn, 0U);
    tim_it_enable(TIM14, TIM_IT_CC1);
    tim_enable(TIM14);
}

static void clk_config(void)
{
    rcc_deinit();

    rcc_hsi_enable();
    rcc_flag_wait(RCC_FLAG_HSIRDY, true);

    rcc_pll_disable();

    flash_unlock();
    flash_latency_set(FLASH_LATENCY_2WS);
    flash_lock();

    rcc_pll_config(RCC_PLL_SRC_HSI_PREDIV, 9U, 1U);

    rcc_pll_enable();
    rcc_flag_wait(RCC_FLAG_PLLRDY, true);

    rcc_sysclk_source_set(RCC_SYSCLK_SRC_PLL);
    rcc_hclk_prescaler_set(RCC_HCLK_DIV1);
    rcc_pclk_prescaler_set(RCC_PCLK_DIV1);
}

static void rtcclk_config(void)
{
    rtc_cfg_t  rtc_cfg;
    rtc_time_t rtc_time;
    rtc_date_t rtc_date;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rcc_backup_reset_enable();
    rcc_backup_reset_disable();

    rcc_lse_enable();
    rcc_flag_wait(RCC_FLAG_LSERDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_LSE);

    rcc_rtc_clock_enable();
    rtc_synchro_wait();

    rtc_cfg.asynch_prediv = 0x7FU;
    rtc_cfg.synch_prediv  = 0xFFU;
    rtc_cfg.hour_format   = RTC_HOUR_FMT_24;
    rtc_init(&rtc_cfg);

    rtc_date.year    = 24U;
    rtc_date.month   = 1U;
    rtc_date.date    = 1U;
    rtc_date.weekday = 1U;
    rtc_date_set(&rtc_date);

    rtc_time.pm      = false;
    rtc_time.hours   = 12U;
    rtc_time.minutes = 0U;
    rtc_time.seconds = 0U;
    rtc_time_set(&rtc_time);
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

void TIM14_IRQHandler(void)
{
    if (tim_it_flag_get(TIM14, TIM_IT_CC1)) {
        g_test_cnt = tim_ccr_get(TIM14, TIM_CH_1);
        tim_counter_set(TIM14, 0U);
        tim_it_flag_clear(TIM14, TIM_IT_CC1);
    }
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
