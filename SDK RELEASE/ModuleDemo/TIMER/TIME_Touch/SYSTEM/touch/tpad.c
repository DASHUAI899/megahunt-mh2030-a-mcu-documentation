/**
 * @file    tpad.c
 * @brief   Capacitive touch pad sensing driver implementation (TIM2 CH3 on PA2).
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

#include "tpad.h"
#include "bsp_delay.h"
#include "bsp_log.h"

#define TPAD_ARR_MAX_VAL (0xFFFFU)
#define TPAD_GATE_VAL    (100U)

volatile uint16_t g_tpad_default_val = 0U;

uint8_t tpad_init(uint8_t psc)
{
    uint16_t buf[10];
    uint16_t temp;
    uint32_t sum = 0UL;
    uint8_t  i;
    uint8_t  j;

    tpad_cap_init(TPAD_ARR_MAX_VAL, (uint16_t)(psc - 1U));

    for (i = 0U; i < 10U; i++) {
        buf[i] = tpad_get_val();
        delay_ms(10U);
    }

    for (i = 0U; i < 9U; i++) {
        for (j = (uint8_t)(i + 1U); j < 10U; j++) {
            if (buf[i] > buf[j]) {
                temp   = buf[i];
                buf[i] = buf[j];
                buf[j] = temp;
            }
        }
    }

    for (i = 2U; i < 8U; i++) {
        sum += buf[i];
    }
    g_tpad_default_val = (uint16_t)(sum / 6UL);
    bsp_log_info("tpad_default_val:%u\n", (unsigned int)g_tpad_default_val);

    if (g_tpad_default_val > (TPAD_ARR_MAX_VAL / 2U)) {
        return 1U;
    }
    return 0U;
}

void tpad_reset(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    /* Drive PA2 low to discharge the touch pad capacitor */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_2;
    gpio_cfg.mode  = GPIO_MODE_OUTPUT;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_init(GPIOA, &gpio_cfg);
    gpio_pin_reset(GPIOA, GPIO_PIN_2);

    delay_ms(5U);

    tim_counter_set(TIM2, 0U);
    tim_flag_clear(TIM2, TIM_FLAG_CC3 | TIM_FLAG_UPDATE);

    /* Switch PA2 back to TIM2 CH3 alternate function input */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_2;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);
}

uint16_t tpad_get_val(void)
{
    tpad_reset();
    while (!tim_flag_get(TIM2, TIM_FLAG_CC3)) {
        if (tim_counter_get(TIM2) > (uint32_t)(TPAD_ARR_MAX_VAL - 500U)) {
            return (uint16_t)tim_counter_get(TIM2);
        }
    }

    return (uint16_t)tim_ccr_get(TIM2, TIM_CH_3);
}

uint16_t tpad_get_max_val(uint8_t count)
{
    uint16_t temp;
    uint16_t res = 0U;

    while (count > 0U) {
        count--;
        temp = tpad_get_val();
        if (temp > res) {
            res = temp;
        }
    }
    return res;
}

uint8_t tpad_scan(uint8_t mode)
{
    static uint8_t keyen  = 0U;
    uint8_t        res    = 0U;
    uint8_t        sample = 3U;
    uint16_t       rval;

    if (mode != 0U) {
        sample = 6U;
        keyen  = 0U;
    }

    rval = tpad_get_max_val(sample);
    if (rval > (uint16_t)(g_tpad_default_val + TPAD_GATE_VAL)) {
        if (keyen == 0U) {
            res = 1U;
        }
        bsp_log_info("r:%u\n", (unsigned int)rval);
        keyen = 3U;
    }
    if (keyen > 0U) {
        keyen--;
    }

    return res;
}

void tpad_cap_init(uint16_t arr, uint16_t psc)
{
    gpio_cfg_t     gpio_cfg;
    tim_base_cfg_t base_cfg;
    tim_ic_cfg_t   ic_cfg;

    rcc_apb1_clock_enable(RCC_APB1_TIM2);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_2, GPIO_AF_2);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_2;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);

    tim_base_cfg_default(&base_cfg);
    base_cfg.period     = arr;
    base_cfg.prescaler  = psc;
    base_cfg.clock_div  = TIM_CKD_DIV1;
    base_cfg.count_mode = TIM_COUNT_UP;
    tim_base_init(TIM2, &base_cfg);

    tim_ic_cfg_default(&ic_cfg);
    ic_cfg.channel   = TIM_CH_3;
    ic_cfg.polarity  = TIM_IC_POL_RISING;
    ic_cfg.selection = TIM_IC_SEL_DIRECT;
    ic_cfg.prescaler = TIM_IC_PSC_DIV1;
    ic_cfg.filter    = 0x03U;
    tim_ic_init(TIM2, &ic_cfg);

    tim_enable(TIM2);
}
