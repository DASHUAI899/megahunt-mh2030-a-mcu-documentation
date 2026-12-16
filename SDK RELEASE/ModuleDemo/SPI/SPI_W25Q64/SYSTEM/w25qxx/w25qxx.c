/**
 * @file    w25qxx.c
 * @brief   W25Qxx SPI NOR Flash driver implementation for MH2030A.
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

#include "w25qxx.h"
#include "bsp_delay.h"

uint16_t g_w25qxx_type = W25Q64;

static uint8_t s_w25qxx_sector_buf[4096];

static uint8_t w25qxx_spi_xfer(uint8_t tx_data)
{
    while (!spi_flag_get(W25QXX_SPI, SPI_FLAG_TXE)) {
    }
    spi_data_send8(W25QXX_SPI, tx_data);

    while (!spi_flag_get(W25QXX_SPI, SPI_FLAG_RXNE)) {
    }
    return spi_data_recv8(W25QXX_SPI);
}

static void w25qxx_spi_init(void)
{
    gpio_cfg_t gpio_cfg;
    spi_cfg_t spi_cfg;

    rcc_apb1_clock_enable(RCC_APB1_SPI2);
    rcc_ahb_clock_enable(RCC_AHB_GPIOB);

    gpio_af_set(GPIOB, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_AF_0);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    gpio_cfg.mode  = GPIO_MODE_AF;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);

    spi_cfg_default(&spi_cfg);
    spi_cfg.dir       = SPI_DIR_2LINES_FULL_DUPLEX;
    spi_cfg.role      = SPI_ROLE_MASTER;
    spi_cfg.data_bits = 8U;
    spi_cfg.cpol      = SPI_CPOL_HIGH;
    spi_cfg.cpha      = SPI_CPHA_2EDGE;
    spi_cfg.nss       = SPI_NSS_SOFT;
    spi_cfg.baud_div  = SPI_BAUD_DIV256;
    spi_cfg.bit_order = SPI_BIT_ORDER_MSB;
    spi_cfg.crc_poly  = 7U;
    spi_init(W25QXX_SPI, &spi_cfg);

    spi_rx_fifo_threshold_set(W25QXX_SPI, SPI_RX_FIFO_QUARTER);
    spi_enable(W25QXX_SPI);
}

static void w25qxx_spi_set_speed(spi_baud_div_t baud_div)
{
    W25QXX_SPI->cr1 = (uint16_t)((W25QXX_SPI->cr1 & (uint16_t)~SPI_CR1_BR_MASK) |
                                 (uint16_t)(((uint16_t)baud_div) << SPI_CR1_BR_POS));
    spi_enable(W25QXX_SPI);
}

void w25qxx_init(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_ahb_clock_enable(RCC_AHB_GPIOB);

    /* CS on PB12 */
    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_12;
    gpio_cfg.mode  = GPIO_MODE_OUTPUT;
    gpio_cfg.otype = GPIO_OTYPE_PP;
    gpio_cfg.speed = GPIO_SPEED_HIGH;
    gpio_cfg.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOB, &gpio_cfg);

    W25QXX_CS_HIGH();
    w25qxx_spi_init();
    w25qxx_spi_set_speed(SPI_BAUD_DIV128);

    g_w25qxx_type = w25qxx_read_id();
}

uint8_t w25qxx_read_sr(void)
{
    uint8_t sr;

    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_READ_STATUS_REG);
    sr = w25qxx_spi_xfer(0xFFU);
    W25QXX_CS_HIGH();

    return sr;
}

void w25qxx_write_sr(uint8_t sr)
{
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_WRITE_STATUS_REG);
    (void)w25qxx_spi_xfer(sr);
    W25QXX_CS_HIGH();
}

void w25qxx_write_enable(void)
{
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_WRITE_ENABLE);
    W25QXX_CS_HIGH();
}

void w25qxx_write_disable(void)
{
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_WRITE_DISABLE);
    W25QXX_CS_HIGH();
}

uint16_t w25qxx_read_id(void)
{
    uint16_t id = 0U;

    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_MANUFACT_DEVICE_ID);
    (void)w25qxx_spi_xfer(0x00U);
    (void)w25qxx_spi_xfer(0x00U);
    (void)w25qxx_spi_xfer(0x00U);
    id |= (uint16_t)((uint16_t)w25qxx_spi_xfer(0xFFU) << 8U);
    id |= (uint16_t)w25qxx_spi_xfer(0xFFU);
    W25QXX_CS_HIGH();

    return id;
}

void w25qxx_read(uint8_t *buf, uint32_t read_addr, uint16_t num_bytes)
{
    uint16_t i;

    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_READ_DATA);
    (void)w25qxx_spi_xfer((uint8_t)(read_addr >> 16U));
    (void)w25qxx_spi_xfer((uint8_t)(read_addr >> 8U));
    (void)w25qxx_spi_xfer((uint8_t)read_addr);
    for (i = 0U; i < num_bytes; i++) {
        buf[i] = w25qxx_spi_xfer(0xFFU);
    }
    W25QXX_CS_HIGH();
}

static void w25qxx_write_page(const uint8_t *buf, uint32_t write_addr, uint16_t num_bytes)
{
    uint16_t i;

    w25qxx_write_enable();
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_PAGE_PROGRAM);
    (void)w25qxx_spi_xfer((uint8_t)(write_addr >> 16U));
    (void)w25qxx_spi_xfer((uint8_t)(write_addr >> 8U));
    (void)w25qxx_spi_xfer((uint8_t)write_addr);
    for (i = 0U; i < num_bytes; i++) {
        (void)w25qxx_spi_xfer(buf[i]);
    }
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
}

void w25qxx_write_nocheck(const uint8_t *buf, uint32_t write_addr, uint16_t num_bytes)
{
    uint16_t page_remain = (uint16_t)(256U - (write_addr % 256UL));

    if (num_bytes <= page_remain) {
        page_remain = num_bytes;
    }

    while (1) {
        w25qxx_write_page(buf, write_addr, page_remain);
        if (num_bytes == page_remain) {
            break;
        }
        buf        += page_remain;
        write_addr += page_remain;
        num_bytes  -= page_remain;
        page_remain = (num_bytes > 256U) ? 256U : num_bytes;
    }
}

void w25qxx_write(const uint8_t *buf, uint32_t write_addr, uint16_t num_bytes)
{
    uint32_t sec_pos    = write_addr / 4096UL;
    uint16_t sec_off    = (uint16_t)(write_addr % 4096UL);
    uint16_t sec_remain = (uint16_t)(4096U - sec_off);
    uint16_t i;

    if (num_bytes <= sec_remain) {
        sec_remain = num_bytes;
    }

    while (1) {
        w25qxx_read(s_w25qxx_sector_buf, sec_pos * 4096UL, 4096U);
        for (i = 0U; i < sec_remain; i++) {
            if (s_w25qxx_sector_buf[sec_off + i] != 0xFFU) {
                break;
            }
        }
        if (i < sec_remain) {
            w25qxx_erase_sector(sec_pos);
            for (i = 0U; i < sec_remain; i++) {
                s_w25qxx_sector_buf[sec_off + i] = buf[i];
            }
            w25qxx_write_nocheck(s_w25qxx_sector_buf, sec_pos * 4096UL, 4096U);
        } else {
            w25qxx_write_nocheck(buf, write_addr, sec_remain);
        }

        if (num_bytes == sec_remain) {
            break;
        }
        sec_pos++;
        sec_off     = 0U;
        buf        += sec_remain;
        write_addr += sec_remain;
        num_bytes  -= sec_remain;
        sec_remain  = (num_bytes > 4096U) ? 4096U : num_bytes;
    }
}

void w25qxx_erase_chip(void)
{
    w25qxx_write_enable();
    w25qxx_wait_busy();
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_CHIP_ERASE);
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
}

void w25qxx_erase_sector(uint32_t sector_addr)
{
    uint32_t addr = sector_addr * 4096UL;

    w25qxx_write_enable();
    w25qxx_wait_busy();
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_SECTOR_ERASE);
    (void)w25qxx_spi_xfer((uint8_t)(addr >> 16U));
    (void)w25qxx_spi_xfer((uint8_t)(addr >> 8U));
    (void)w25qxx_spi_xfer((uint8_t)addr);
    W25QXX_CS_HIGH();
    w25qxx_wait_busy();
}

void w25qxx_wait_busy(void)
{
    while ((w25qxx_read_sr() & 0x01U) == 0x01U) {
    }
}

void w25qxx_power_down(void)
{
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_POWER_DOWN);
    W25QXX_CS_HIGH();
    delay_us(3UL);
}

void w25qxx_wakeup(void)
{
    W25QXX_CS_LOW();
    (void)w25qxx_spi_xfer(W25X_RELEASE_POWER_DOWN);
    W25QXX_CS_HIGH();
    delay_us(3UL);
}
