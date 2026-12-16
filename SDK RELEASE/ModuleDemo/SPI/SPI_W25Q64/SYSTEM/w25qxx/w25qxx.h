/**
 * @file    w25qxx.h
 * @brief   W25Qxx SPI NOR Flash driver interface for MH2030A.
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

#ifndef W25QXX_H
#define W25QXX_H

#include "mh2030a.h"

#define W25QXX_SPI                SPI2

#define W25QXX_CS_HIGH()          gpio_pin_set(GPIOB, GPIO_PIN_12)
#define W25QXX_CS_LOW()           gpio_pin_reset(GPIOB, GPIO_PIN_12)

/* W25Qxx device IDs */
#define W25Q80                    (0xEF13U)
#define W25Q16                    (0xEF14U)
#define W25Q32                    (0xEF15U)
#define W25Q64                    (0xEF16U)
#define W25Q128                   (0xEF17U)

/* W25Qxx command set */
#define W25X_WRITE_ENABLE         (0x06U)
#define W25X_WRITE_DISABLE        (0x04U)
#define W25X_READ_STATUS_REG      (0x05U)
#define W25X_WRITE_STATUS_REG     (0x01U)
#define W25X_READ_DATA            (0x03U)
#define W25X_FAST_READ_DATA       (0x0BU)
#define W25X_FAST_READ_DUAL       (0x3BU)
#define W25X_PAGE_PROGRAM         (0x02U)
#define W25X_BLOCK_ERASE          (0xD8U)
#define W25X_SECTOR_ERASE         (0x20U)
#define W25X_CHIP_ERASE           (0xC7U)
#define W25X_POWER_DOWN           (0xB9U)
#define W25X_RELEASE_POWER_DOWN   (0xABU)
#define W25X_DEVICE_ID            (0xABU)
#define W25X_MANUFACT_DEVICE_ID   (0x90U)
#define W25X_JEDEC_DEVICE_ID      (0x9FU)

extern uint16_t g_w25qxx_type;

void     w25qxx_init(void);
uint16_t w25qxx_read_id(void);
uint8_t  w25qxx_read_sr(void);
void     w25qxx_write_sr(uint8_t sr);
void     w25qxx_write_enable(void);
void     w25qxx_write_disable(void);
void     w25qxx_write_nocheck(const uint8_t *buf, uint32_t write_addr, uint16_t num_bytes);
void     w25qxx_read(uint8_t *buf, uint32_t read_addr, uint16_t num_bytes);
void     w25qxx_write(const uint8_t *buf, uint32_t write_addr, uint16_t num_bytes);
void     w25qxx_erase_chip(void);
void     w25qxx_erase_sector(uint32_t sector_addr);
void     w25qxx_wait_busy(void);
void     w25qxx_power_down(void);
void     w25qxx_wakeup(void);

#endif /* W25QXX_H */
