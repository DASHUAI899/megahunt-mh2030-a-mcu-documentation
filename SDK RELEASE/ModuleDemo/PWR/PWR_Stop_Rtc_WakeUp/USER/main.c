/**
 * @file    main.c
 * @brief   PWR Stop mode with periodic RTC alarm and PA0 EXTI wakeup example.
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

typedef struct user_time {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint8_t waittime;
    void (*add)(struct user_time *time);
} user_time_t;

static usart_reg_t *const g_usart_test = USART1;
static user_time_t        g_user_time;

static void    clk_config(void);
static void    uart_init(uint32_t baudrate);
static uint8_t get_cmd(void);
static void    wakeup_config(void);
static void    rtc_config(void);
static void    rtc_alarm_config(void);
static void    user_time_add(user_time_t *time);
static int     ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t clocks;
    rtc_time_t   rtc_time;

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
    bsp_log_info("PWR Stop Test.\n");
    bsp_log_info("Enable WakeUp Pin - PA0\n");
    bsp_log_info("Please Input 's', Come Stop Mode\n");

    g_user_time.waittime = 2U;
    g_user_time.add      = user_time_add;

    rtc_config();

    rtc_time_get(&rtc_time);
    g_user_time.hours   = rtc_time.hours;
    g_user_time.minutes = rtc_time.minutes;
    g_user_time.seconds = rtc_time.seconds;

    rtc_alarm_config();
    wakeup_config();

    while (get_cmd() != (uint8_t)'s') {
    }
    while (1) {
        pwr_stop_mode_enter(PWR_REGULATOR_LOW_POWER, PWR_ENTRY_WFI);
        SystemInit();
        clk_config();
        uart_init(115200U);
        bsp_log_info("WakeUp Success\n");
    }
}

static void user_time_add(user_time_t *time)
{
    time->seconds += time->waittime;

    while (time->seconds > 59U) {
        time->seconds -= 60U;
        time->minutes++;
    }
    while (time->minutes > 59U) {
        time->minutes -= 60U;
        time->hours++;
    }
    while (time->hours > 23U) {
        time->hours -= 24U;
    }
}

static void wakeup_config(void)
{
    gpio_cfg_t gpio_cfg;
    exti_cfg_t exti_cfg;

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_0;
    gpio_cfg.mode  = GPIO_MODE_INPUT;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_DOWN;
    gpio_init(GPIOA, &gpio_cfg);

    syscfg_exti_line_config(SYSCFG_EXTI_PORT_A, 0U);

    exti_cfg_default(&exti_cfg);
    exti_cfg.lines   = EXTI_LINE_0;
    exti_cfg.mode    = EXTI_MODE_INTERRUPT;
    exti_cfg.trigger = EXTI_TRIG_RISING;
    exti_cfg.enable  = true;
    exti_init(&exti_cfg);

    nvic_irq_enable(EXTI0_1_IRQn, 1U);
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

    rcc_pll_config(RCC_PLL_SRC_HSE_PREDIV, 6U, 1U);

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

static void rtc_config(void)
{
    rtc_cfg_t  rtc_cfg;
    rtc_time_t rtc_time;
    rtc_date_t rtc_date;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rcc_backup_reset_enable();
    rcc_backup_reset_disable();

    rcc_lsi_enable();
    rcc_flag_wait(RCC_FLAG_LSIRDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_LSI);

    rcc_rtc_clock_enable();
    rtc_synchro_wait();

    rtc_cfg.asynch_prediv = 39U;
    rtc_cfg.synch_prediv  = 999U;
    rtc_cfg.hour_format   = RTC_HOUR_FMT_24;

    rtc_time.pm      = false;
    rtc_time.hours   = 0U;
    rtc_time.minutes = 0U;
    rtc_time.seconds = 0U;

    rtc_date.date    = 0U;
    rtc_date.month   = 1U;
    rtc_date.weekday = 1U;
    rtc_date.year    = 0U;

    rtc_date_set(&rtc_date);
    rtc_time_set(&rtc_time);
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

    g_user_time.add(&g_user_time);

    rtc_alarm_disable();
    alarm_cfg.date_weekday = 1U;
    alarm_cfg.weekday_sel  = false;
    alarm_cfg.mask         = RTC_ALARM_MASK_DATEWEEK | RTC_ALARM_MASK_HOURS | RTC_ALARM_MASK_MINUTES;
    alarm_cfg.time.pm      = false;
    alarm_cfg.time.hours   = g_user_time.hours;
    alarm_cfg.time.minutes = g_user_time.minutes;
    alarm_cfg.time.seconds = g_user_time.seconds;

    rtc_alarm_set(&alarm_cfg);

    rtc_flag_clear(RTC_FLAG_ALRAF);
    exti_it_flag_clear(EXTI_LINE_17);
    rtc_it_enable(RTC_IT_ALRA);
    rtc_alarm_enable();
}

void RTC_IRQHandler(void)
{
    rtc_alarm_cfg_t alarm_cfg;

    if (rtc_flag_get(RTC_FLAG_ALRAF)) {
        rtc_flag_clear(RTC_FLAG_ALRAF);

        g_user_time.add(&g_user_time);

        rtc_alarm_disable();
        rtc_synchro_wait();

        alarm_cfg.date_weekday = 1U;
        alarm_cfg.weekday_sel  = false;
        alarm_cfg.mask         = RTC_ALARM_MASK_DATEWEEK | RTC_ALARM_MASK_HOURS | RTC_ALARM_MASK_MINUTES;
        alarm_cfg.time.pm      = false;
        alarm_cfg.time.hours   = g_user_time.hours;
        alarm_cfg.time.minutes = g_user_time.minutes;
        alarm_cfg.time.seconds = g_user_time.seconds;

        rtc_alarm_set(&alarm_cfg);

        rtc_alarm_enable();
        rtc_flag_clear(RTC_FLAG_ALRAF);
        exti_it_flag_clear(EXTI_LINE_17);
    }
}
