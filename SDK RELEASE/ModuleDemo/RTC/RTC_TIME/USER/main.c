/**
 * @file    main.c
 * @brief   RTC calendar date/time read, runtime update, and backup reset example.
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

#define RTC_BKP_MAGIC (0xA5A5A5A5UL)

typedef struct {
    uint8_t year;    /*!< 0..99 */
    uint8_t month;   /*!< 1..12 */
    uint8_t day;     /*!< 1..31 */
    uint8_t hour;    /*!< 0..23 */
    uint8_t minute;  /*!< 0..59 */
    uint8_t second;  /*!< 0..59 */
    uint8_t weekday; /*!< 1..7 (1 = Monday) */
} rtc_datetime_t;

static const char *const g_weekdays[] = {
    "", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

static usart_reg_t *const g_usart_test = USART1;

static void clk_config(void);
static void uart_init(uint32_t baudrate);
static void rtc_config(void);
static void backup_domain_reset(void);
static void rtc_set_runtime_time(uint8_t hours, uint8_t minutes, uint8_t seconds);
static void rtc_get_datetime(rtc_datetime_t *datetime);
static int  ser_put_char(int ch);

int main(void)
{
    rcc_clocks_t   clocks;
    rtc_datetime_t current_dt;
    uint8_t        usart_cmd;

    clk_config();
    delay_init();
    uart_init(115200U);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("RTC_SET_GET_TIM\n");
    bsp_log_info("Send '0' to update time at runtime\n");
    bsp_log_info("Send '1' to reset backup domain\n");

    if (rtc_backup_read(0U) != RTC_BKP_MAGIC) {
        rtc_config();
    }

    while (1) {
        delay_ms(500U);
        delay_ms(500U);

        rtc_get_datetime(&current_dt);

        bsp_log_info("20%02u-%02u-%02u %02u:%02u:%02u %s\n",
                     (unsigned int)current_dt.year,
                     (unsigned int)current_dt.month,
                     (unsigned int)current_dt.day,
                     (unsigned int)current_dt.hour,
                     (unsigned int)current_dt.minute,
                     (unsigned int)current_dt.second,
                     (current_dt.weekday <= 7U) ? g_weekdays[current_dt.weekday] : "");

        if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
            usart_cmd = (uint8_t)usart_data_recv(USART1);
            if (usart_cmd == (uint8_t)'0') {
                bsp_log_info("Update RTC time to 12:15:07\n");
                rtc_set_runtime_time(12U, 15U, 7U);
            } else if (usart_cmd == (uint8_t)'1') {
                bsp_log_info("Backup domain reset, reconfiguring RTC to 03:04:05\n");
                backup_domain_reset();
                rtc_config();
            }
        }
    }
}

static void backup_domain_reset(void)
{
    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rcc_backup_reset_enable();
    rcc_backup_reset_disable();

    pwr_backup_access_enable();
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

static void rtc_set_runtime_time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    rtc_time_t rtc_time;
    rtc_date_t rtc_date;

    rcc_apb1_clock_enable(RCC_APB1_PWR);
    pwr_backup_access_enable();

    rtc_time.pm      = false;
    rtc_time.hours   = hours;
    rtc_time.minutes = minutes;
    rtc_time.seconds = seconds;
    rtc_time_set(&rtc_time);

    rtc_date.weekday = 2U;
    rtc_date.date    = 1U;
    rtc_date.month   = 10U;
    rtc_date.year    = 24U;
    rtc_date_set(&rtc_date);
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

    pwr_backup_access_enable();

    rcc_lse_enable();
    rcc_flag_wait(RCC_FLAG_LSERDY, true);
    rcc_rtc_clock_source_set(RCC_RTC_SRC_LSE);

    rcc_rtc_clock_enable();
    rtc_synchro_wait();

    rtc_time.pm      = false;
    rtc_time.hours   = 3U;
    rtc_time.minutes = 4U;
    rtc_time.seconds = 5U;
    rtc_time_set(&rtc_time);

    rtc_date.weekday = 6U;
    rtc_date.date    = 15U;
    rtc_date.month   = 1U;
    rtc_date.year    = 22U;
    rtc_date_set(&rtc_date);

    rtc_cfg.asynch_prediv = 127U;
    rtc_cfg.synch_prediv  = 255U;
    rtc_cfg.hour_format   = RTC_HOUR_FMT_24;
    rtc_init(&rtc_cfg);

    rtc_backup_write(0U, RTC_BKP_MAGIC);
}

static void rtc_get_datetime(rtc_datetime_t *datetime)
{
    rtc_time_t rtc_time;
    rtc_date_t rtc_date;

    rtc_time_get(&rtc_time);
    rtc_date_get(&rtc_date);

    datetime->year    = rtc_date.year;
    datetime->month   = rtc_date.month;
    datetime->day     = rtc_date.date;
    datetime->weekday = rtc_date.weekday;

    datetime->hour   = rtc_time.hours;
    datetime->minute = rtc_time.minutes;
    datetime->second = rtc_time.seconds;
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
