/**
 * @file    mh2030a_divsqrt.h
 * @brief   Hardware divider and square-root (DIVSQRT) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_DIVSQRT_H
#define MH2030A_DIVSQRT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

typedef enum {
    DIVSQRT_MODE_SIGNED   = 0U,
    DIVSQRT_MODE_UNSIGNED = 1U
} divsqrt_mode_t;

/* DIVSQRT interrupt enable bitmasks */
#define DIVSQRT_IT_OVERFLOW   DIVSQRT_CR_OVFIE_MASK
typedef uint32_t divsqrt_it_mask_t;

/* DIVSQRT status / clear flag bitmasks */
#define DIVSQRT_FLAG_OVERFLOW DIVSQRT_SR_OVF_MASK
typedef uint32_t divsqrt_flag_mask_t;

/* Parameter validation macros */
#define DIVSQRT_MODE_VALID(x)                                                                      \
    (((x) == DIVSQRT_MODE_SIGNED) || ((x) == DIVSQRT_MODE_UNSIGNED))
#define DIVSQRT_IT_MASK_VALID(x)   (((x) != 0UL) && (((x) & ~DIVSQRT_IT_OVERFLOW) == 0UL))
#define DIVSQRT_FLAG_MASK_VALID(x) (((x) != 0UL) && (((x) & ~DIVSQRT_FLAG_OVERFLOW) == 0UL))

/**
 * @brief  Select signed or unsigned hardware division mode.
 * @param  mode  Division sign mode (DIVSQRT_MODE_SIGNED or DIVSQRT_MODE_UNSIGNED).
 */
void divsqrt_mode_set(divsqrt_mode_t mode);

/**
 * @brief  Write the 32-bit dividend to start or prepare a division operation.
 * @param  dividend  Dividend operand.
 */
void divsqrt_dividend_set(int32_t dividend);

/**
 * @brief  Write the 32-bit divisor register.
 * @param  divisor  Divisor operand.
 */
void divsqrt_divisor_set(int32_t divisor);

/**
 * @brief  Read the hardware division quotient result.
 * @retval 32-bit division quotient.
 */
int32_t divsqrt_quotient_get(void);

/**
 * @brief  Read the hardware division remainder result.
 * @retval 32-bit division remainder.
 */
int32_t divsqrt_remainder_get(void);

/**
 * @brief  Write the 32-bit unsigned radicand to start a square-root operation.
 * @param  radicand  Unsigned radicand value.
 */
void divsqrt_radicand_set(uint32_t radicand);

/**
 * @brief  Read the integer square-root result.
 * @retval 16-bit integer square root returned in a 32-bit word.
 */
uint32_t divsqrt_sqrt_get(void);

/**
 * @brief  Enable one or more DIVSQRT interrupts.
 * @param  it_mask  Bitmask of DIVSQRT_IT_* flags.
 */
void divsqrt_it_enable(divsqrt_it_mask_t it_mask);

/**
 * @brief  Disable one or more DIVSQRT interrupts.
 * @param  it_mask  Bitmask of DIVSQRT_IT_* flags.
 */
void divsqrt_it_disable(divsqrt_it_mask_t it_mask);

/**
 * @brief  Check whether the specified DIVSQRT status flag is set.
 * @param  flag  Bitmask of DIVSQRT_FLAG_* flags to test.
 * @retval true if any specified flag is set, false otherwise.
 */
bool divsqrt_flag_get(divsqrt_flag_mask_t flag);

/**
 * @brief  Clear one or more DIVSQRT status flags.
 * @param  flag  Bitmask of DIVSQRT_FLAG_* flags to clear.
 */
void divsqrt_flag_clear(divsqrt_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_DIVSQRT_H */
