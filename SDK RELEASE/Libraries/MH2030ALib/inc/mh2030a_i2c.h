/**
 * @file    mh2030a_i2c.h
 * @brief   Inter-Integrated Circuit (I2C) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_I2C_H
#define MH2030A_I2C_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* I2C status flags (I2C_ISR) */
#define I2C_FLAG_TXE          I2C_ISR_TXE_MASK
#define I2C_FLAG_TXIS         I2C_ISR_TXIS_MASK
#define I2C_FLAG_RXNE         I2C_ISR_RXNE_MASK
#define I2C_FLAG_ADDR         I2C_ISR_ADDR_MASK
#define I2C_FLAG_NACKF        I2C_ISR_NACKF_MASK
#define I2C_FLAG_STOPF        I2C_ISR_STOPF_MASK
#define I2C_FLAG_TC           I2C_ISR_TC_MASK
#define I2C_FLAG_TCR          I2C_ISR_TCR_MASK
#define I2C_FLAG_BERR         I2C_ISR_BERR_MASK
#define I2C_FLAG_ARLO         I2C_ISR_ARLO_MASK
#define I2C_FLAG_OVR          I2C_ISR_OVR_MASK
#define I2C_FLAG_PECERR       I2C_ISR_PECERR_MASK
#define I2C_FLAG_TIMEOUT      I2C_ISR_TIMEOUT_MASK
#define I2C_FLAG_ALERT        I2C_ISR_ALERT_MASK
#define I2C_FLAG_BUSY         I2C_ISR_BUSY_MASK
typedef uint32_t i2c_flag_mask_t;

/* I2C interrupt enable bitmasks (I2C_CR1) */
#define I2C_IT_TXI            I2C_CR1_TXIE_MASK
#define I2C_IT_RXI            I2C_CR1_RXIE_MASK
#define I2C_IT_ADDRI          I2C_CR1_ADDRIE_MASK
#define I2C_IT_NACKI          I2C_CR1_NACKIE_MASK
#define I2C_IT_STOPI          I2C_CR1_STOPIE_MASK
#define I2C_IT_TCI            I2C_CR1_TCIE_MASK
#define I2C_IT_ERRI           I2C_CR1_ERRIE_MASK
typedef uint32_t i2c_it_mask_t;

/* I2C DMA request bitmasks */
#define I2C_DMA_TX            I2C_CR1_TXDMAEN_MASK
#define I2C_DMA_RX            I2C_CR1_RXDMAEN_MASK
typedef uint32_t i2c_dma_mask_t;

typedef enum {
    I2C_MODE_I2C          = 0U,
    I2C_MODE_SMBUS_DEVICE = 1U,
    I2C_MODE_SMBUS_HOST   = 2U
} i2c_mode_t;

typedef enum {
    I2C_ADDR_MODE_7BIT  = 0U,
    I2C_ADDR_MODE_10BIT = 1U
} i2c_addr_mode_t;

typedef enum {
    I2C_END_SOFT   = 0U,
    I2C_END_AUTO   = 1U,
    I2C_END_RELOAD = 2U
} i2c_end_mode_t;

typedef enum {
    I2C_REQ_NONE     = 0U,
    I2C_REQ_START_WR = 1U,
    I2C_REQ_START_RD = 2U,
    I2C_REQ_STOP     = 3U
} i2c_req_t;

/* Parameter validation macros */
#define I2C_INSTANCE_VALID(x) (((x) == I2C1) || ((x) == I2C2))
#define I2C_MODE_VALID(x) \
    (((x) == I2C_MODE_I2C) || ((x) == I2C_MODE_SMBUS_DEVICE) || ((x) == I2C_MODE_SMBUS_HOST))
#define I2C_ADDR_MODE_VALID(x) \
    (((x) == I2C_ADDR_MODE_7BIT) || ((x) == I2C_ADDR_MODE_10BIT))
#define I2C_END_MODE_VALID(x) \
    (((x) == I2C_END_SOFT) || ((x) == I2C_END_AUTO) || ((x) == I2C_END_RELOAD))
#define I2C_REQ_VALID(x) \
    (((x) == I2C_REQ_NONE) || ((x) == I2C_REQ_START_WR) || ((x) == I2C_REQ_START_RD) || \
     ((x) == I2C_REQ_STOP))
#define I2C_DNF_VALID(x) ((x) <= 15U)

typedef struct {
    uint32_t        timing;
    bool            analog_filter;
    uint8_t         digital_filter;
    i2c_mode_t      mode;
    uint16_t        own_addr1;
    bool            ack_enable;
    i2c_addr_mode_t addr_mode;
} i2c_cfg_t;

/**
 * @brief Reset the specified I2C peripheral to its default state.
 * @param i2c Pointer to I2C peripheral instance (I2C1 or I2C2).
 */
void    i2c_deinit(i2c_reg_t *i2c);

/**
 * @brief Fill an I2C configuration structure with default values.
 * @param cfg Pointer to configuration structure to initialize.
 */
void    i2c_cfg_default(i2c_cfg_t *cfg);

/**
 * @brief Initialize the specified I2C peripheral according to the configuration.
 * @param i2c Pointer to I2C peripheral instance.
 * @param cfg Pointer to I2C configuration structure.
 */
void    i2c_init(i2c_reg_t *i2c, const i2c_cfg_t *cfg);

/**
 * @brief Enable the specified I2C peripheral.
 * @param i2c Pointer to I2C peripheral instance.
 */
void    i2c_enable(i2c_reg_t *i2c);

/**
 * @brief Disable the specified I2C peripheral.
 * @param i2c Pointer to I2C peripheral instance.
 */
void    i2c_disable(i2c_reg_t *i2c);

/**
 * @brief Configure master transfer parameters (slave address, byte count, end mode, request).
 * @param i2c      Pointer to I2C peripheral instance.
 * @param addr     Target slave address (7-bit or 10-bit).
 * @param nbytes   Number of bytes to transfer (0..255).
 * @param end_mode Transfer end mode (soft, auto-stop, or reload).
 * @param req      Bus request to issue (none, start write, start read, or stop).
 */
void    i2c_transfer_config(i2c_reg_t *i2c, uint16_t addr, uint8_t nbytes,
                            i2c_end_mode_t end_mode, i2c_req_t req);

/**
 * @brief Write a byte to the I2C transmit data register.
 * @param i2c  Pointer to I2C peripheral instance.
 * @param data Byte to transmit.
 */
void    i2c_data_send(i2c_reg_t *i2c, uint8_t data);

/**
 * @brief Read a byte from the I2C receive data register.
 * @param i2c Pointer to I2C peripheral instance.
 * @retval Received 8-bit data byte.
 */
uint8_t i2c_data_recv(const i2c_reg_t *i2c);

/**
 * @brief Enable DMA request(s) for the specified I2C peripheral.
 * @param i2c     Pointer to I2C peripheral instance.
 * @param dma_req Bitmask of I2C_DMA_* requests to enable.
 */
void    i2c_dma_enable(i2c_reg_t *i2c, i2c_dma_mask_t dma_req);

/**
 * @brief Disable DMA request(s) for the specified I2C peripheral.
 * @param i2c     Pointer to I2C peripheral instance.
 * @param dma_req Bitmask of I2C_DMA_* requests to disable.
 */
void    i2c_dma_disable(i2c_reg_t *i2c, i2c_dma_mask_t dma_req);

/**
 * @brief Enable one or more I2C interrupt sources.
 * @param i2c     Pointer to I2C peripheral instance.
 * @param it_mask Bitmask of I2C_IT_* interrupts to enable.
 */
void    i2c_it_enable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief Disable one or more I2C interrupt sources.
 * @param i2c     Pointer to I2C peripheral instance.
 * @param it_mask Bitmask of I2C_IT_* interrupts to disable.
 */
void    i2c_it_disable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified I2C status flags are set.
 * @param i2c  Pointer to I2C peripheral instance.
 * @param flag Bitmask of I2C_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool    i2c_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flag);

/**
 * @brief Clear one or more I2C status flags via the ICR register.
 * @param i2c   Pointer to I2C peripheral instance.
 * @param flags Bitmask of I2C_FLAG_* flags to clear.
 */
void    i2c_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags);

typedef enum {
    I2C_DIRECTION_WRITE = 0U,
    I2C_DIRECTION_READ = 1U
} i2c_direction_t;

typedef enum {
    I2C_ADDRESS2_COMPARE_ALL = 0U,
    I2C_ADDRESS2_IGNORE_1 = 1U,
    I2C_ADDRESS2_IGNORE_2 = 2U,
    I2C_ADDRESS2_IGNORE_3 = 3U,
    I2C_ADDRESS2_IGNORE_4 = 4U,
    I2C_ADDRESS2_IGNORE_5 = 5U,
    I2C_ADDRESS2_IGNORE_6 = 6U,
    I2C_ADDRESS2_IGNORE_7 = 7U
} i2c_address2_mask_t;

#define I2C_DIRECTION_VALID(x) (((x) == I2C_DIRECTION_WRITE) || ((x) == I2C_DIRECTION_READ))
#define I2C_ADDRESS2_VALID(x) ((x) <= 0x7FU)
#define I2C_ADDRESS2_MASK_VALID(x) ((uint32_t)(x) <= I2C_ADDRESS2_IGNORE_7)
#define I2C_TIMEOUT_VALUE_VALID(x) ((x) <= I2C_TIMEOUTR_TIMEOUTA_MASK)

#define I2C_IRQ_ERROR_FLAGS (I2C_FLAG_BERR | I2C_FLAG_ARLO | I2C_FLAG_OVR | I2C_FLAG_PECERR | \
                             I2C_FLAG_TIMEOUT | I2C_FLAG_ALERT)
#define I2C_IRQ_FLAGS (I2C_FLAG_TXIS | I2C_FLAG_RXNE | I2C_FLAG_ADDR | I2C_FLAG_NACKF | \
                       I2C_FLAG_STOPF | I2C_FLAG_TC | I2C_FLAG_TCR | I2C_IRQ_ERROR_FLAGS)
#define I2C_IRQ_FLAGS_VALID(x) (((x) != 0U) && (((x) & ~I2C_IRQ_FLAGS) == 0U))

/** @brief Enable or disable slave clock stretching while PE is clear. */
void i2c_clock_stretch_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable Stop wake-up on I2C1 with the HSI kernel clock. */
void i2c_stop_wakeup_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable acknowledgement of the general call address. */
void i2c_general_call_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable slave byte-count control. */
void i2c_slave_byte_control_set(i2c_reg_t *i2c, bool enable);

/** @brief Select the short header for a 10-bit repeated-start read. */
void i2c_ten_bit_read_header_only_set(i2c_reg_t *i2c, bool enable);

/** @brief Select whether the next slave acknowledgement is ACK. */
void i2c_acknowledge_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable the SMBus alert function. */
void i2c_smbus_alert_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable SMBus PEC calculation. */
void i2c_pec_calculation_set(i2c_reg_t *i2c, bool enable);

/** @brief Request or cancel SMBus PEC in the current transfer configuration. */
void i2c_pec_request_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable comparison against the second own address. */
void i2c_own_address2_enable_set(i2c_reg_t *i2c, bool enable);

/**
 * @brief Set the second own address and the number of low address bits to ignore.
 * @param addr Unshifted 7-bit address. Disable the second own address before modifying it.
 */
void i2c_own_address2_config(i2c_reg_t *i2c, uint8_t addr, i2c_address2_mask_t mask);

/** @brief Set the master addressing mode when no START request is pending. */
void i2c_addressing_mode_set(i2c_reg_t *i2c, i2c_addr_mode_t mode);

/** @brief Read the matched 7-bit slave address code. */
uint8_t i2c_matched_address_get(const i2c_reg_t *i2c);

/** @brief Read the transfer direction reported at a slave address match. */
i2c_direction_t i2c_matched_direction_get(const i2c_reg_t *i2c);

/** @brief Check whether any selected I2C event is pending with its interrupt enabled. */
bool i2c_it_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flags);

/** @brief Enable or disable the timeout A counter. */
void i2c_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Select idle-bus detection instead of SCL-low timeout for timeout A. */
void i2c_idle_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Enable or disable the cumulative clock extension timeout. */
void i2c_extended_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Set the SMBus timeout A reload value with that timeout disabled. */
void i2c_timeout_a_set(i2c_reg_t *i2c, uint16_t value);

/** @brief Set the SMBus timeout B reload value with that timeout disabled. */
void i2c_timeout_b_set(i2c_reg_t *i2c, uint16_t value);

/** @brief Read the calculated SMBus byte error code. */
uint8_t i2c_pec_get(const i2c_reg_t *i2c);

/** @brief Set the master target address in CR2 format. Shift a 7-bit address left by one bit. */
void i2c_target_address_set(i2c_reg_t *i2c, uint16_t address);

/** @brief Set the number of bytes in the current or next transfer segment. */
void i2c_transfer_count_set(i2c_reg_t *i2c, uint8_t count);

/** @brief Set the transfer completion mode without changing the target or length. */
void i2c_transfer_end_set(i2c_reg_t *i2c, i2c_end_mode_t mode);

/** @brief Set the direction before issuing a START request. */
void i2c_master_direction_set(i2c_reg_t *i2c, i2c_direction_t direction);

/** @brief Generate START or repeated START using the current transfer settings. */
void i2c_start_generate(i2c_reg_t *i2c);

/** @brief Generate STOP in a master transfer without replacing the transfer settings. */
void i2c_stop_generate(i2c_reg_t *i2c);

/**
 * @brief I2C register offset identifiers for i2c_register_read().
 */
typedef enum {
    I2C_REG_CR1      = 0x00U, /*!< Control register 1 */
    I2C_REG_CR2      = 0x04U, /*!< Control register 2 */
    I2C_REG_OAR1     = 0x08U, /*!< Own address 1 register */
    I2C_REG_OAR2     = 0x0CU, /*!< Own address 2 register */
    I2C_REG_TIMINGR  = 0x10U, /*!< Timing register */
    I2C_REG_TIMEOUTR = 0x14U, /*!< Timeout register */
    I2C_REG_ISR      = 0x18U, /*!< Interrupt and status register */
    I2C_REG_ICR      = 0x1CU, /*!< Interrupt clear register */
    I2C_REG_PECR     = 0x20U, /*!< PEC register */
    I2C_REG_RXDR     = 0x24U, /*!< Receive data register */
    I2C_REG_TXDR     = 0x28U  /*!< Transmit data register */
} i2c_reg_offset_t;

#define I2C_REG_OFFSET_VALID(x)                                                                    \
    (((x) == I2C_REG_CR1) || ((x) == I2C_REG_CR2) || ((x) == I2C_REG_OAR1) ||                      \
     ((x) == I2C_REG_OAR2) || ((x) == I2C_REG_TIMINGR) || ((x) == I2C_REG_TIMEOUTR) ||             \
     ((x) == I2C_REG_ISR) || ((x) == I2C_REG_ICR) || ((x) == I2C_REG_PECR) ||                      \
     ((x) == I2C_REG_RXDR) || ((x) == I2C_REG_TXDR))

/**
 * @brief  Perform an I2C software reset by toggling CR1.PE with a bus-delay read.
 * @param  i2c  Pointer to I2C peripheral instance (I2C1 or I2C2).
 */
void i2c_software_reset(i2c_reg_t *i2c);

/**
 * @brief  Clear pending interrupt flags in I2C_ICR.
 * @param  i2c       Pointer to I2C peripheral instance (I2C1 or I2C2).
 * @param  it_flags  Bitmask of clearable I2C_FLAG_* flags.
 */
void i2c_it_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t it_flags);

/**
 * @brief  Read the specified I2C peripheral register by offset.
 * @param  i2c  Pointer to I2C peripheral instance (I2C1 or I2C2).
 * @param  reg  Register offset identifier (i2c_reg_offset_t).
 * @retval 32-bit register value.
 */
uint32_t i2c_register_read(const i2c_reg_t *i2c, i2c_reg_offset_t reg);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_I2C_H */
