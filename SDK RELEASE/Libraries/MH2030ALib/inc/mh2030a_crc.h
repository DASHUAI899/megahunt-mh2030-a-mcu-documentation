/**
 * @file    mh2030a_crc.h
 * @brief   Cyclic Redundancy Check (CRC) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_CRC_H
#define MH2030A_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    CRC_POLY_SIZE_32 = 0U,
    CRC_POLY_SIZE_16 = 1U,
    CRC_POLY_SIZE_8  = 2U,
    CRC_POLY_SIZE_7  = 3U
} crc_poly_size_t;

typedef enum {
    CRC_REV_IN_NONE     = 0U,
    CRC_REV_IN_BYTE     = 1U,
    CRC_REV_IN_HALFWORD = 2U,
    CRC_REV_IN_WORD     = 3U
} crc_rev_in_t;

/* Parameter validation macros */
#define CRC_POLY_SIZE_VALID(x)                                                                     \
    (((x) == CRC_POLY_SIZE_32) || ((x) == CRC_POLY_SIZE_16) || ((x) == CRC_POLY_SIZE_8) ||         \
     ((x) == CRC_POLY_SIZE_7))
#define CRC_REV_IN_VALID(x)                                                                        \
    (((x) == CRC_REV_IN_NONE) || ((x) == CRC_REV_IN_BYTE) || ((x) == CRC_REV_IN_HALFWORD) ||       \
     ((x) == CRC_REV_IN_WORD))

/**
 * @brief  Reset CRC unit registers to their default values.
 */
void crc_deinit(void);

/**
 * @brief  Reset the CRC data register (DR) to the programmed initial value.
 */
void crc_reset(void);

/**
 * @brief  Configure the CRC polynomial bit width.
 * @param  size  Polynomial size selection (32/16/8/7-bit).
 */
void crc_poly_size_set(crc_poly_size_t size);

/**
 * @brief  Program the CRC generator polynomial.
 * @param  poly  Polynomial value.
 */
void crc_poly_set(uint32_t poly);

/**
 * @brief  Program the initial CRC value register.
 * @param  init_val  Initial CRC seed value.
 */
void crc_init_value_set(uint32_t init_val);

/**
 * @brief  Configure bit-reversal mode for CRC input data.
 * @param  mode  Input bit-reversal granularity.
 */
void crc_reverse_input_set(crc_rev_in_t mode);

/**
 * @brief  Enable bit-reversal on the CRC output data.
 */
void crc_reverse_output_enable(void);

/**
 * @brief  Disable bit-reversal on the CRC output data.
 */
void crc_reverse_output_disable(void);

/**
 * @brief  Feed a 32-bit word into the CRC engine and return the updated result.
 * @param  data  32-bit input word.
 * @retval Updated 32-bit CRC value.
 */
uint32_t crc_calc_word(uint32_t data);

/**
 * @brief  Feed a 16-bit half-word into the CRC engine and return the updated result.
 * @param  data  16-bit input half-word.
 * @retval Updated 32-bit CRC value.
 */
uint32_t crc_calc_halfword(uint16_t data);

/**
 * @brief  Feed an 8-bit byte into the CRC engine and return the updated result.
 * @param  data  8-bit input byte.
 * @retval Updated 32-bit CRC value.
 */
uint32_t crc_calc_byte(uint8_t data);

/**
 * @brief  Compute the CRC over a block of 32-bit words.
 * @param  buf  Pointer to the input word buffer.
 * @param  len  Number of 32-bit words to process.
 * @retval Resulting 32-bit CRC value.
 */
uint32_t crc_calc_block(const uint32_t *buf, uint32_t len);

/**
 * @brief  Read the current CRC data register value.
 * @retval Current 32-bit CRC value.
 */
uint32_t crc_value_get(void);

/**
 * @brief  Write an 8-bit value to the independent data register (IDR).
 * @param  value  8-bit value to store.
 */
void crc_idr_set(uint8_t value);

/**
 * @brief  Read the 8-bit value stored in the independent data register (IDR).
 * @retval 8-bit IDR value.
 */
uint8_t crc_idr_get(void);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_CRC_H */
