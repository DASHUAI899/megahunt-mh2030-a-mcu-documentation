/**
 * @file    at24cxx.h
 * @brief   AT24Cxx I2C EEPROM driver interface for MH2030A.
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

#ifndef AT24CXX_H
#define AT24CXX_H

#include "mh2030a.h"

#define AT24CXX_FLAG_TIMEOUT      (0x2000UL)
#define AT24CXX_LONG_TIMEOUT      (10UL * AT24CXX_FLAG_TIMEOUT)
#define AT24CXX_MAX_TRIALS_NUMBER (300UL)

#define AT24CXX_OK                (0UL)
#define AT24CXX_FAIL              (1UL)
#define AT24CXX_I2C               I2C1

/* Page size by device type:
 * AT24C01 / AT24C02:           8 bytes
 * AT24C04 / AT24C08 / AT24C16: 16 bytes
 * AT24C32 / AT24C64:           32 bytes
 */
#define AT24C02

#if defined(AT24C01) || defined(AT24C02)
#define AT24CXX_PAGESIZE          (8U)
#elif defined(AT24C04) || defined(AT24C08) || defined(AT24C16)
#define AT24CXX_PAGESIZE          (16U)
#else
#define AT24CXX_PAGESIZE          (32U)
#endif

#define AT24CXX_HW_ADDRESS        (0xA2U)

void     at24cxx_init(void);
void     at24cxx_write_buffer(const uint8_t *buf, uint16_t write_addr, uint16_t num_bytes);
uint32_t at24cxx_read_buffer(uint8_t *buf, uint16_t read_addr, uint16_t *num_bytes);

#endif /* AT24CXX_H */
