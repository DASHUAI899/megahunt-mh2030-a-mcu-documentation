/**
 * @file    oled.c
 * @brief   SSD1306 I2C OLED display driver implementation for MH2030A.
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

#include "oled.h"
#include "bsp_delay.h"
#include "oledfont.h"

#define OLED_I2C_ADDR (0x78U)

static uint8_t s_oled_gram[144][8];

void oled_color_turn(uint8_t mode)
{
    if (mode == 0U) {
        oled_wr_byte(0xA6U, OLED_CMD); /* Normal display */
    } else if (mode == 1U) {
        oled_wr_byte(0xA7U, OLED_CMD); /* Inverted display */
    }
}

void oled_display_turn(uint8_t mode)
{
    if (mode == 0U) {
        oled_wr_byte(0xC8U, OLED_CMD); /* Normal orientation */
        oled_wr_byte(0xA1U, OLED_CMD);
    } else if (mode == 1U) {
        oled_wr_byte(0xC0U, OLED_CMD); /* 180-degree rotated */
        oled_wr_byte(0xA0U, OLED_CMD);
    }
}

void oled_wr_byte(uint8_t dat, uint8_t mode)
{
    uint8_t send_buf[2];

    send_buf[0] = (mode != 0U) ? 0x40U : 0x00U;
    send_buf[1] = dat;

    i2c_transfer_config(I2C1, OLED_I2C_ADDR, 2U, I2C_END_AUTO, I2C_REQ_START_WR);

    while (!i2c_flag_get(I2C1, I2C_FLAG_TXIS)) {
    }
    i2c_data_send(I2C1, send_buf[0]);

    while (!i2c_flag_get(I2C1, I2C_FLAG_TXIS)) {
    }
    i2c_data_send(I2C1, send_buf[1]);
}

void oled_display_on(void)
{
    oled_wr_byte(0x8DU, OLED_CMD); /* Charge pump setting */
    oled_wr_byte(0x14U, OLED_CMD); /* Enable charge pump */
    oled_wr_byte(0xAFU, OLED_CMD); /* Display ON */
}

void oled_display_off(void)
{
    oled_wr_byte(0x8DU, OLED_CMD); /* Charge pump setting */
    oled_wr_byte(0x10U, OLED_CMD); /* Disable charge pump */
    oled_wr_byte(0xAEU, OLED_CMD); /* Display OFF */
}

void oled_refresh(void)
{
    uint8_t i;
    uint8_t n;

    for (i = 0U; i < 8U; i++) {
        oled_wr_byte((uint8_t)(0xB0U + i), OLED_CMD);
        oled_wr_byte(0x00U, OLED_CMD);
        oled_wr_byte(0x10U, OLED_CMD);
        for (n = 0U; n < 128U; n++) {
            oled_wr_byte(s_oled_gram[n][i], OLED_DATA);
        }
    }
}

void oled_clear(void)
{
    uint8_t i;
    uint8_t n;

    for (i = 0U; i < 8U; i++) {
        for (n = 0U; n < 128U; n++) {
            s_oled_gram[n][i] = 0U;
        }
    }
    oled_refresh();
}

void oled_draw_point(uint8_t x, uint8_t y)
{
    uint8_t page = (uint8_t)(y / 8U);
    uint8_t bit  = (uint8_t)(y % 8U);

    s_oled_gram[x][page] |= (uint8_t)(1U << bit);
}

void oled_clear_point(uint8_t x, uint8_t y)
{
    uint8_t page = (uint8_t)(y / 8U);
    uint8_t bit  = (uint8_t)(y % 8U);

    s_oled_gram[x][page] &= (uint8_t)(~(1U << bit));
}

void oled_draw_line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
    uint8_t i;
    uint8_t k;
    uint8_t k1;
    uint8_t k2;

    if ((x2 > 128U) || (y2 > 64U) || (x1 > x2) || (y1 > y2)) {
        return;
    }

    if (x1 == x2) {
        for (i = 0U; i < (uint8_t)(y2 - y1); i++) {
            oled_draw_point(x1, (uint8_t)(y1 + i));
        }
    } else if (y1 == y2) {
        for (i = 0U; i < (uint8_t)(x2 - x1); i++) {
            oled_draw_point((uint8_t)(x1 + i), y1);
        }
    } else {
        k1 = (uint8_t)(y2 - y1);
        k2 = (uint8_t)(x2 - x1);
        k  = (uint8_t)((uint16_t)k1 * 10U / k2);
        for (i = 0U; i < (uint8_t)(x2 - x1); i++) {
            oled_draw_point((uint8_t)(x1 + i), (uint8_t)(y1 + ((uint16_t)i * k / 10U)));
        }
    }
}

void oled_draw_circle(uint8_t x, uint8_t y, uint8_t r)
{
    int a = 0;
    int b = (int)r;
    int num;

    while ((2 * b * b) >= ((int)r * (int)r)) {
        oled_draw_point((uint8_t)(x + a), (uint8_t)(y - b));
        oled_draw_point((uint8_t)(x - a), (uint8_t)(y - b));
        oled_draw_point((uint8_t)(x - a), (uint8_t)(y + b));
        oled_draw_point((uint8_t)(x + a), (uint8_t)(y + b));

        oled_draw_point((uint8_t)(x + b), (uint8_t)(y + a));
        oled_draw_point((uint8_t)(x + b), (uint8_t)(y - a));
        oled_draw_point((uint8_t)(x - b), (uint8_t)(y - a));
        oled_draw_point((uint8_t)(x - b), (uint8_t)(y + a));

        a++;
        num = (a * a + b * b) - ((int)r * (int)r);
        if (num > 0) {
            b--;
            a--;
        }
    }
}

void oled_show_char(uint8_t x, uint8_t y, uint8_t chr, uint8_t size)
{
    uint8_t i;
    uint8_t m;
    uint8_t temp;
    uint8_t y0    = y;
    uint8_t size2 = (uint8_t)(((size / 8U) + (((size % 8U) != 0U) ? 1U : 0U)) * (size / 2U));
    uint8_t chr1  = (uint8_t)(chr - ' ');

    for (i = 0U; i < size2; i++) {
        if (size == 12U) {
            temp = asc2_1206[chr1][i];
        } else if (size == 16U) {
            temp = asc2_1608[chr1][i];
        } else if (size == 24U) {
            temp = asc2_2412[chr1][i];
        } else {
            return;
        }

        for (m = 0U; m < 8U; m++) {
            if ((temp & 0x80U) != 0U) {
                oled_draw_point(x, y);
            } else {
                oled_clear_point(x, y);
            }
            temp <<= 1U;
            y++;
            if ((uint8_t)(y - y0) == size) {
                y = y0;
                x++;
                break;
            }
        }
    }
}

void oled_show_string(uint8_t x, uint8_t y, const char *str, uint8_t size)
{
    while ((*str >= ' ') && (*str <= '~')) {
        oled_show_char(x, y, (uint8_t)(*str), size);
        x = (uint8_t)(x + (size / 2U));
        if (x > (uint8_t)(128U - size)) {
            x = 0U;
            y = (uint8_t)(y + 2U);
        }
        str++;
    }
}

static uint32_t oled_pow(uint8_t m, uint8_t n)
{
    uint32_t result = 1UL;

    while (n-- != 0U) {
        result *= m;
    }
    return result;
}

void oled_show_num(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size)
{
    uint8_t t;
    uint8_t temp;

    for (t = 0U; t < len; t++) {
        temp = (uint8_t)((num / oled_pow(10U, (uint8_t)(len - t - 1U))) % 10UL);
        oled_show_char((uint8_t)(x + ((size / 2U) * t)), y, (uint8_t)(temp + '0'), size);
    }
}

void oled_show_chinese(uint8_t x, uint8_t y, uint8_t num, uint8_t size)
{
    uint8_t i;
    uint8_t m;
    uint8_t n     = 0U;
    uint8_t temp;
    uint8_t chr1;
    uint8_t x0    = x;
    uint8_t y0    = y;
    uint8_t size3 = (uint8_t)(size / 8U);

    while (size3-- != 0U) {
        chr1 = (uint8_t)((num * size / 8U) + n);
        n++;
        for (i = 0U; i < size; i++) {
            if (size == 16U) {
                temp = Hzk1[chr1][i];
            } else if (size == 24U) {
                temp = Hzk2[chr1][i];
            } else if (size == 32U) {
                temp = Hzk3[chr1][i];
            } else if (size == 64U) {
                temp = Hzk4[chr1][i];
            } else {
                return;
            }

            for (m = 0U; m < 8U; m++) {
                if ((temp & 0x01U) != 0U) {
                    oled_draw_point(x, y);
                } else {
                    oled_clear_point(x, y);
                }
                temp >>= 1U;
                y++;
            }
            x++;
            if ((uint8_t)(x - x0) == size) {
                x  = x0;
                y0 = (uint8_t)(y0 + 8U);
            }
            y = y0;
        }
    }
}

void oled_scroll_display(uint8_t num, uint8_t space)
{
    uint8_t i;
    uint8_t n;
    uint8_t t = 0U;
    uint8_t m = 0U;
    uint8_t r;

    while (1) {
        if (m == 0U) {
            oled_show_chinese(128U, 24U, t, 16U);
            t++;
        }
        if (t == num) {
            for (r = 0U; r < (uint8_t)(16U * space); r++) {
                for (i = 1U; i < 144U; i++) {
                    for (n = 0U; n < 8U; n++) {
                        s_oled_gram[i - 1U][n] = s_oled_gram[i][n];
                    }
                }
                oled_refresh();
            }
            t = 0U;
        }
        m++;
        if (m == 16U) {
            m = 0U;
        }
        for (i = 1U; i < 144U; i++) {
            for (n = 0U; n < 8U; n++) {
                s_oled_gram[i - 1U][n] = s_oled_gram[i][n];
            }
        }
        oled_refresh();
    }
}

void oled_wr_bp(uint8_t x, uint8_t y)
{
    oled_wr_byte((uint8_t)(0xB0U + y), OLED_CMD);
    oled_wr_byte((uint8_t)(((x & 0xF0U) >> 4U) | 0x10U), OLED_CMD);
    oled_wr_byte((uint8_t)(x & 0x0FU), OLED_CMD);
}

void oled_show_picture(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, const uint8_t *bmp)
{
    uint8_t x;
    uint8_t y;

    for (y = y0; y < y1; y++) {
        oled_wr_bp(x0, y);
        for (x = x0; x < x1; x++) {
            oled_wr_byte(*bmp, OLED_DATA);
        }
    }
}

void oled_init(void)
{
    gpio_cfg_t gpio_cfg;
    i2c_cfg_t i2c_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOA);
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_15;
    gpio_cfg.mode  = GPIO_MODE_OUTPUT;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_MEDIUM;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio_cfg);
    gpio_pin_set(GPIOA, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_15);

    i2c_deinit(I2C1);

    rcc_ahb_clock_enable(RCC_AHB_GPIOB);
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_8 | GPIO_PIN_9;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_OD;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);
    gpio_af_set(GPIOB, GPIO_PIN_8 | GPIO_PIN_9, GPIO_AF_1);

    rcc_apb1_clock_enable(RCC_APB1_I2C1);
    i2c_cfg_default(&i2c_cfg);
    i2c_cfg.ack_enable     = true;
    i2c_cfg.addr_mode      = I2C_ADDR_MODE_7BIT;
    i2c_cfg.analog_filter  = true;
    i2c_cfg.digital_filter = 0U;
    i2c_cfg.mode           = I2C_MODE_I2C;
    i2c_cfg.own_addr1      = 0x00U;
    i2c_cfg.timing         = 0x00700818UL;
    i2c_init(I2C1, &i2c_cfg);

    rcc_i2c1_clock_source_set(RCC_I2C1_SRC_SYSCLK);
    i2c_enable(I2C1);

    delay_ms(200U);

    oled_wr_byte(0xAEU, OLED_CMD); /* Display OFF */
    oled_wr_byte(0x00U, OLED_CMD); /* Set low column address */
    oled_wr_byte(0x10U, OLED_CMD); /* Set high column address */
    oled_wr_byte(0x40U, OLED_CMD); /* Set start line address */
    oled_wr_byte(0x81U, OLED_CMD); /* Set contrast control */
    oled_wr_byte(0xFFU, OLED_CMD);
    oled_wr_byte(0xA1U, OLED_CMD); /* Set SEG/column mapping */
    oled_wr_byte(0xC8U, OLED_CMD); /* Set COM/row scan direction */
    oled_wr_byte(0xA6U, OLED_CMD); /* Set normal display */
    oled_wr_byte(0xA8U, OLED_CMD); /* Set multiplex ratio (1 to 64) */
    oled_wr_byte(0x3FU, OLED_CMD); /* 1/64 duty */
    oled_wr_byte(0xD3U, OLED_CMD); /* Set display offset */
    oled_wr_byte(0x00U, OLED_CMD);
    oled_wr_byte(0xD5U, OLED_CMD); /* Set display clock divide ratio/oscillator frequency */
    oled_wr_byte(0x80U, OLED_CMD);
    oled_wr_byte(0xD9U, OLED_CMD); /* Set pre-charge period */
    oled_wr_byte(0xF1U, OLED_CMD);
    oled_wr_byte(0xDAU, OLED_CMD); /* Set COM pins hardware configuration */
    oled_wr_byte(0x12U, OLED_CMD);
    oled_wr_byte(0xDBU, OLED_CMD); /* Set VCOMH deselect level */
    oled_wr_byte(0x40U, OLED_CMD);
    oled_wr_byte(0x20U, OLED_CMD); /* Set page addressing mode */
    oled_wr_byte(0x02U, OLED_CMD);
    oled_wr_byte(0x8DU, OLED_CMD); /* Enable charge pump */
    oled_wr_byte(0x14U, OLED_CMD);
    oled_wr_byte(0xA4U, OLED_CMD); /* Disable entire display ON */
    oled_wr_byte(0xA6U, OLED_CMD); /* Disable inverse display */
    oled_clear();
    oled_wr_byte(0xAFU, OLED_CMD); /* Display ON */
}
