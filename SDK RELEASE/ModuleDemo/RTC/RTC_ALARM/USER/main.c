/**
 * @file    main.c
 * @brief   RTC Alarm A interrupt example (5-second alarm using HSE/32 clock).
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

static void clk_config(void);
static void uart_init(uint32_t baudrate);
static void rtc_config(void);
static void rtc_alarm_config(void);
static int  ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t clocks;

    clk_config();
    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("RTC Alarm 5s Test.\n");
    rtc_config();
    rtc_alarm_config();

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

static void rtc_config(void)
{
    rtc_cfg_t rtc_cfg;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rcc_backup_reset_enable();
    rcc_backup_reset_disable();

    pwr_backup_access_enable();

    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_HSE_DIV32);

    rcc_rtc_clock_enable();
    rtc_synchro_wait();

    rtc_cfg.asynch_prediv = 0x7CU;
    rtc_cfg.synch_prediv  = 0x7CFU;
    rtc_cfg.hour_format   = RTC_HOUR_FMT_24;
    rtc_init(&rtc_cfg);
}

static void rtc_alarm_config(void)
{
    rtc_alarm_cfg_t alarm_cfg;
    exti_cfg_t      exti_cfg;

    exti_it_flag_clear(EXTI_LINE_17);
    exti_cfg_default(&exti_cfg);
    exti_cfg.lines   = EXTI_LINE_17;
    exti_cfg.mode    = EXTI_MODE_INTERRUPT;
    exti_cfg.trigger = EXTI_TRIG_RISING;
    exti_cfg.enable  = true;
    exti_init(&exti_cfg);

    nvic_irq_enable(RTC_IRQn, 0U);

    rtc_alarm_disable();
    alarm_cfg.date_weekday = 7U;
    alarm_cfg.weekday_sel  = false;
    alarm_cfg.mask         = RTC_ALARM_MASK_DATEWEEK | RTC_ALARM_MASK_HOURS | RTC_ALARM_MASK_MINUTES;
    alarm_cfg.time.pm      = false;
    alarm_cfg.time.hours   = 0U;
    alarm_cfg.time.minutes = 0U;
    alarm_cfg.time.seconds = 5U;
    rtc_alarm_set(&alarm_cfg);

    rtc_it_enable(RTC_IT_ALRA);
    rtc_alarm_enable();
    rtc_flag_clear(RTC_FLAG_ALRAF);
    exti_it_flag_clear(EXTI_LINE_17);
}

void RTC_IRQHandler(void)
{
    if (rtc_flag_get(RTC_FLAG_ALRAF)) {
        rtc_flag_clear(RTC_FLAG_ALRAF);
        exti_it_flag_clear(EXTI_LINE_17);
        bsp_log_info("%s\n", __func__);
    }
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

    usart_it_enable(g_usart_test, USART_IT_RXNE);
    usart_init(g_usart_test, &usart_cfg);
    usart_enable(g_usart_test);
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
