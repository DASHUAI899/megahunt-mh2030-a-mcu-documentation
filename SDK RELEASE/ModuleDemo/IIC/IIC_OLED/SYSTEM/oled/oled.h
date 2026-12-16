/**
 * @file    oled.h
 * @brief   SSD1306 I2C OLED display driver interface for MH2030A.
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

#ifndef OLED_H
#define OLED_H

#include "mh2030a.h"

#define OLED_CMD  (0U)
#define OLED_DATA (1U)

void oled_color_turn(uint8_t mode);
void oled_display_turn(uint8_t mode);
void oled_wr_byte(uint8_t dat, uint8_t mode);
void oled_display_on(void);
void oled_display_off(void);
void oled_refresh(void);
void oled_clear(void);
void oled_draw_point(uint8_t x, uint8_t y);
void oled_clear_point(uint8_t x, uint8_t y);
void oled_draw_line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void oled_draw_circle(uint8_t x, uint8_t y, uint8_t r);
void oled_show_char(uint8_t x, uint8_t y, uint8_t chr, uint8_t size);
void oled_show_string(uint8_t x, uint8_t y, const char *str, uint8_t size);
void oled_show_num(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size);
void oled_show_chinese(uint8_t x, uint8_t y, uint8_t num, uint8_t size);
void oled_scroll_display(uint8_t num, uint8_t space);
void oled_wr_bp(uint8_t x, uint8_t y);
void oled_show_picture(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, const uint8_t *bmp);
void oled_init(void);

#endif /* OLED_H */
