/**
 * @file    mh2030a_spi.h
 * @brief   SPI and I2S peripheral driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_SPI_H
#define MH2030A_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* SPI status flags */
#define SPI_FLAG_RXNE        SPI_SR_RXNE_MASK
#define SPI_FLAG_TXE         SPI_SR_TXE_MASK
#define SPI_FLAG_CHSIDE      SPI_SR_CHSIDE_MASK
#define SPI_FLAG_UDR         SPI_SR_UDR_MASK
#define SPI_FLAG_CRCERR      SPI_SR_CRCERR_MASK
#define SPI_FLAG_MODF        SPI_SR_MODF_MASK
#define SPI_FLAG_OVR         SPI_SR_OVR_MASK
#define SPI_FLAG_BSY         SPI_SR_BSY_MASK
#define SPI_FLAG_FRE         SPI_SR_FRE_MASK
typedef uint32_t spi_flag_mask_t;

/* SPI interrupt enable bitmasks */
#define SPI_IT_ERR           SPI_CR2_ERRIE_MASK
#define SPI_IT_RXNE          SPI_CR2_RXNEIE_MASK
#define SPI_IT_TXE           SPI_CR2_TXEIE_MASK
typedef uint32_t spi_it_mask_t;

/* SPI DMA request bitmasks */
#define SPI_DMA_RX           SPI_CR2_RXDMAEN_MASK
#define SPI_DMA_TX           SPI_CR2_TXDMAEN_MASK
typedef uint32_t spi_dma_mask_t;

typedef enum {
    SPI_DIR_2LINES_FULL_DUPLEX = 0U,
    SPI_DIR_2LINES_RX_ONLY     = 1U,
    SPI_DIR_1LINE_RX           = 2U,
    SPI_DIR_1LINE_TX           = 3U
} spi_dir_t;

typedef enum {
    SPI_ROLE_SLAVE  = 0U,
    SPI_ROLE_MASTER = 1U
} spi_role_t;

typedef enum {
    SPI_CPOL_LOW  = 0U,
    SPI_CPOL_HIGH = 1U
} spi_cpol_t;

typedef enum {
    SPI_CPHA_1EDGE = 0U,
    SPI_CPHA_2EDGE = 1U
} spi_cpha_t;

typedef enum {
    SPI_NSS_HARD = 0U,
    SPI_NSS_SOFT = 1U
} spi_nss_t;

typedef enum {
    SPI_BAUD_DIV2   = 0U,
    SPI_BAUD_DIV4   = 1U,
    SPI_BAUD_DIV8   = 2U,
    SPI_BAUD_DIV16  = 3U,
    SPI_BAUD_DIV32  = 4U,
    SPI_BAUD_DIV64  = 5U,
    SPI_BAUD_DIV128 = 6U,
    SPI_BAUD_DIV256 = 7U
} spi_baud_div_t;

typedef enum {
    SPI_BIT_ORDER_MSB = 0U,
    SPI_BIT_ORDER_LSB = 1U
} spi_bit_order_t;

typedef enum {
    SPI_RX_FIFO_HALF    = 0U, /*!< RXNE event at 16-bit */
    SPI_RX_FIFO_QUARTER = 1U  /*!< RXNE event at 8-bit */
} spi_rx_fifo_th_t;

typedef struct {
    spi_dir_t       dir;
    spi_role_t      role;
    uint8_t         data_bits; /*!< 4..16 bits */
    spi_cpol_t      cpol;
    spi_cpha_t      cpha;
    spi_nss_t       nss;
    spi_baud_div_t  baud_div;
    spi_bit_order_t bit_order;
    uint16_t        crc_poly;
} spi_cfg_t;

/* I2S enums and configuration */
typedef enum {
    I2S_MODE_SLAVE_TX  = 0U,
    I2S_MODE_SLAVE_RX  = 1U,
    I2S_MODE_MASTER_TX = 2U,
    I2S_MODE_MASTER_RX = 3U
} i2s_mode_t;

typedef enum {
    I2S_STD_PHILIPS   = 0U,
    I2S_STD_MSB       = 1U,
    I2S_STD_LSB       = 2U,
    I2S_STD_PCM_SHORT = 3U,
    I2S_STD_PCM_LONG  = 4U
} i2s_std_t;

typedef enum {
    I2S_DATA_16B          = 0U,
    I2S_DATA_16B_EXTENDED = 1U,
    I2S_DATA_24B          = 2U,
    I2S_DATA_32B          = 3U
} i2s_data_fmt_t;

typedef struct {
    i2s_mode_t     mode;
    i2s_std_t      standard;
    i2s_data_fmt_t data_format;
    bool           mclk_output;
    uint32_t       audio_freq;
    spi_cpol_t     cpol;
} i2s_cfg_t;

/* Parameter validation macros */
#define SPI_INSTANCE_VALID(x) (((x) == SPI1) || ((x) == SPI2))
#define SPI_DIR_VALID(x) \
    (((x) == SPI_DIR_2LINES_FULL_DUPLEX) || ((x) == SPI_DIR_2LINES_RX_ONLY) || \
     ((x) == SPI_DIR_1LINE_RX) || ((x) == SPI_DIR_1LINE_TX))
#define SPI_ROLE_VALID(x) (((x) == SPI_ROLE_SLAVE) || ((x) == SPI_ROLE_MASTER))
#define SPI_DATA_BITS_VALID(x) (((x) >= 4U) && ((x) <= 16U))
#define SPI_CPOL_VALID(x) (((x) == SPI_CPOL_LOW) || ((x) == SPI_CPOL_HIGH))
#define SPI_CPHA_VALID(x) (((x) == SPI_CPHA_1EDGE) || ((x) == SPI_CPHA_2EDGE))
#define SPI_NSS_VALID(x) (((x) == SPI_NSS_HARD) || ((x) == SPI_NSS_SOFT))
#define SPI_BAUD_DIV_VALID(x) \
    (((x) == SPI_BAUD_DIV2) || ((x) == SPI_BAUD_DIV4) || ((x) == SPI_BAUD_DIV8) || \
     ((x) == SPI_BAUD_DIV16) || ((x) == SPI_BAUD_DIV32) || ((x) == SPI_BAUD_DIV64) || \
     ((x) == SPI_BAUD_DIV128) || ((x) == SPI_BAUD_DIV256))
#define SPI_BIT_ORDER_VALID(x) (((x) == SPI_BIT_ORDER_MSB) || ((x) == SPI_BIT_ORDER_LSB))
#define SPI_RX_FIFO_TH_VALID(x) \
    (((x) == SPI_RX_FIFO_HALF) || ((x) == SPI_RX_FIFO_QUARTER))
#define I2S_MODE_VALID(x) \
    (((x) == I2S_MODE_SLAVE_TX) || ((x) == I2S_MODE_SLAVE_RX) || \
     ((x) == I2S_MODE_MASTER_TX) || ((x) == I2S_MODE_MASTER_RX))
#define I2S_STD_VALID(x) \
    (((x) == I2S_STD_PHILIPS) || ((x) == I2S_STD_MSB) || ((x) == I2S_STD_LSB) || \
     ((x) == I2S_STD_PCM_SHORT) || ((x) == I2S_STD_PCM_LONG))
#define I2S_DATA_FMT_VALID(x) \
    (((x) == I2S_DATA_16B) || ((x) == I2S_DATA_16B_EXTENDED) || \
     ((x) == I2S_DATA_24B) || ((x) == I2S_DATA_32B))

/* SPI API */

/**
 * @brief Reset the specified SPI/I2S peripheral to its default state.
 * @param spi Pointer to SPI peripheral instance (SPI1 or SPI2).
 */
void     spi_deinit(spi_reg_t *spi);

/**
 * @brief Fill an SPI configuration structure with default values.
 * @param cfg Pointer to configuration structure to initialize.
 */
void     spi_cfg_default(spi_cfg_t *cfg);

/**
 * @brief Initialize the specified SPI peripheral according to the configuration.
 * @param spi Pointer to SPI peripheral instance.
 * @param cfg Pointer to SPI configuration structure.
 */
void     spi_init(spi_reg_t *spi, const spi_cfg_t *cfg);

/**
 * @brief Enable the specified SPI peripheral.
 * @param spi Pointer to SPI peripheral instance.
 */
void     spi_enable(spi_reg_t *spi);

/**
 * @brief Disable the specified SPI peripheral.
 * @param spi Pointer to SPI peripheral instance.
 */
void     spi_disable(spi_reg_t *spi);

/**
 * @brief Set the RX FIFO threshold level for generating RXNE events.
 * @param spi       Pointer to SPI peripheral instance.
 * @param threshold RX FIFO threshold selection (half or quarter).
 */
void     spi_rx_fifo_threshold_set(spi_reg_t *spi, spi_rx_fifo_th_t threshold);

/**
 * @brief Set the internal NSS (SSI) signal level when software NSS is enabled.
 * @param spi  Pointer to SPI peripheral instance.
 * @param high true to drive internal NSS high, false to drive low.
 */
void     spi_nss_internal_set(spi_reg_t *spi, bool high);

/**
 * @brief Enable hardware NSS output (SSOE) in master mode.
 * @param spi Pointer to SPI peripheral instance.
 */
void     spi_ssoe_enable(spi_reg_t *spi);

/**
 * @brief Disable hardware NSS output (SSOE).
 * @param spi Pointer to SPI peripheral instance.
 */
void     spi_ssoe_disable(spi_reg_t *spi);

/**
 * @brief Write an 8-bit data byte to the SPI data register.
 * @param spi  Pointer to SPI peripheral instance.
 * @param data Byte to transmit.
 */
void     spi_data_send8(spi_reg_t *spi, uint8_t data);

/**
 * @brief Read an 8-bit data byte from the SPI data register.
 * @param spi Pointer to SPI peripheral instance.
 * @retval Received 8-bit data byte.
 */
uint8_t  spi_data_recv8(const spi_reg_t *spi);

/**
 * @brief Write a 16-bit data halfword to the SPI data register.
 * @param spi  Pointer to SPI peripheral instance.
 * @param data Halfword to transmit.
 */
void     spi_data_send16(spi_reg_t *spi, uint16_t data);

/**
 * @brief Read a 16-bit data halfword from the SPI data register.
 * @param spi Pointer to SPI peripheral instance.
 * @retval Received 16-bit data halfword.
 */
uint16_t spi_data_recv16(const spi_reg_t *spi);

/**
 * @brief Enable DMA request(s) for the specified SPI peripheral.
 * @param spi     Pointer to SPI peripheral instance.
 * @param dma_req Bitmask of SPI_DMA_* requests to enable.
 */
void     spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_req);

/**
 * @brief Disable DMA request(s) for the specified SPI peripheral.
 * @param spi     Pointer to SPI peripheral instance.
 * @param dma_req Bitmask of SPI_DMA_* requests to disable.
 */
void     spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_req);

/**
 * @brief Enable one or more SPI interrupt sources.
 * @param spi     Pointer to SPI peripheral instance.
 * @param it_mask Bitmask of SPI_IT_* interrupts to enable.
 */
void     spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief Disable one or more SPI interrupt sources.
 * @param spi     Pointer to SPI peripheral instance.
 * @param it_mask Bitmask of SPI_IT_* interrupts to disable.
 */
void     spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified SPI status flags are set.
 * @param spi  Pointer to SPI peripheral instance.
 * @param flag Bitmask of SPI_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool     spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag);

/**
 * @brief Check whether any of the specified SPI interrupts are pending and enabled.
 * @param spi     Pointer to SPI peripheral instance.
 * @param it_flag Bitmask of SPI_IT_* interrupts to test.
 * @retval true  At least one specified interrupt is enabled and pending.
 * @retval false No specified interrupt is both enabled and pending.
 */
bool     spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t it_flag);

/* I2S API */

/**
 * @brief Fill an I2S configuration structure with default values.
 * @param cfg Pointer to I2S configuration structure to initialize.
 */
void     i2s_cfg_default(i2s_cfg_t *cfg);

/**
 * @brief Initialize the specified SPI peripheral in I2S mode.
 * @param spi Pointer to SPI peripheral instance.
 * @param cfg Pointer to I2S configuration structure.
 */
void     i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg);

/**
 * @brief Enable the specified peripheral in I2S mode.
 * @param spi Pointer to SPI peripheral instance.
 */
void     i2s_enable(spi_reg_t *spi);

/**
 * @brief Disable the specified peripheral in I2S mode.
 * @param spi Pointer to SPI peripheral instance.
 */
void     i2s_disable(spi_reg_t *spi);

typedef enum {
    SPI_SINGLE_WIRE_RX = 0U,
    SPI_SINGLE_WIRE_TX = 1U
} spi_single_wire_dir_t;

typedef enum {
    SPI_FIFO_EMPTY = 0U,
    SPI_FIFO_QUARTER = 1U,
    SPI_FIFO_HALF = 2U,
    SPI_FIFO_FULL = 3U
} spi_fifo_level_t;

typedef enum {
    SPI_CRC_8BIT = 0U,
    SPI_CRC_16BIT = 1U
} spi_crc_length_t;

typedef uint16_t spi_dma_odd_mask_t;
#define SPI_DMA_ODD_RX SPI_CR2_LDMA_RX_MASK
#define SPI_DMA_ODD_TX SPI_CR2_LDMA_TX_MASK

#define SPI_SINGLE_WIRE_DIR_VALID(x) (((x) == SPI_SINGLE_WIRE_RX) || ((x) == SPI_SINGLE_WIRE_TX))
#define SPI_CRC_LENGTH_VALID(x) (((x) == SPI_CRC_8BIT) || ((x) == SPI_CRC_16BIT))
#define SPI_DMA_ODD_MASK_VALID(x) (((x) & ~(SPI_DMA_ODD_RX | SPI_DMA_ODD_TX)) == 0U)

/** @brief Set the frame width from 4 to 16 bits while SPI is disabled. */
void spi_data_bits_set(spi_reg_t *spi, uint8_t bits);

/** @brief Select receive or transmit in bidirectional single-wire mode. */
void spi_single_wire_direction_set(spi_reg_t *spi, spi_single_wire_dir_t direction);

/** @brief Select odd frame counts for packed DMA transfers while SPI is disabled. */
void spi_dma_last_transfer_set(spi_reg_t *spi, spi_dma_odd_mask_t odd_mask);

/** @brief Read the receive FIFO level. */
spi_fifo_level_t spi_rx_fifo_level_get(const spi_reg_t *spi);

/** @brief Read the transmit FIFO level. */
spi_fifo_level_t spi_tx_fifo_level_get(const spi_reg_t *spi);

/** @brief Select TI framing while SPI is disabled. */
void spi_ti_mode_set(spi_reg_t *spi, bool enable);

/** @brief Enable or disable NSS pulse generation while SPI is disabled. */
void spi_nss_pulse_set(spi_reg_t *spi, bool enable);

/** @brief Enable or disable hardware CRC while SPI is disabled. */
void spi_crc_enable_set(spi_reg_t *spi, bool enable);

/** @brief Set the CRC width while SPI is disabled. */
void spi_crc_length_set(spi_reg_t *spi, spi_crc_length_t length);

/** @brief Request transmission of the CRC after the current data frame. */
void spi_crc_transmit(spi_reg_t *spi);

/** @brief Clear the SPI CRC error flag. */
void spi_crc_error_clear(spi_reg_t *spi);

/** @brief Read the receive CRC. */
uint16_t spi_crc_rx_get(const spi_reg_t *spi);

/** @brief Read the transmit CRC. */
uint16_t spi_crc_tx_get(const spi_reg_t *spi);

/** @brief Read the CRC polynomial. */
uint16_t spi_crc_polynomial_get(const spi_reg_t *spi);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_SPI_H */
