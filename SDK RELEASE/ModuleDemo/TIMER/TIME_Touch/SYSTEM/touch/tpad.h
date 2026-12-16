/**
 * @file    tpad.h
 * @brief   Capacitive touch pad sensing driver interface (TIM2 CH3 on PA2).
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

#ifndef TPAD_H
#define TPAD_H

#include "mh2030a.h"

extern volatile uint16_t g_tpad_default_val;

void     tpad_reset(void);
uint16_t tpad_get_val(void);
uint16_t tpad_get_max_val(uint8_t count);
uint8_t  tpad_init(uint8_t psc);
uint8_t  tpad_scan(uint8_t mode);
void     tpad_cap_init(uint16_t arr, uint16_t psc);

#endif /* TPAD_H */
