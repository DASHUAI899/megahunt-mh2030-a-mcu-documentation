/**
 * @file    mh2030a_flash.h
 * @brief   Embedded Flash memory controller driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_FLASH_H
#define MH2030A_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* Parameter validation macros */
#define FLASH_LATENCY_VALID(x)                                                       \
    (((x) == FLASH_LATENCY_0WS) || ((x) == FLASH_LATENCY_1WS) ||                     \
     ((x) == FLASH_LATENCY_2WS))
#define FLASH_OB_RDP_VALID(x)                                                        \
    (((x) == FLASH_OB_RDP_LEVEL_0) || ((x) == FLASH_OB_RDP_LEVEL_1))

/**
 * @brief Flash memory read access wait-state latency.
 */
typedef enum {
    FLASH_LATENCY_0WS = 0U, /*!< 0 wait states */
    FLASH_LATENCY_1WS = 1U, /*!< 1 wait state */
    FLASH_LATENCY_2WS = 2U  /*!< 2 wait states */
} flash_latency_t;

/* Flash status flags (combinable with '|') */
#define FLASH_FLAG_BSY       FLASH_SR_BSY_MASK
#define FLASH_FLAG_PGERR     FLASH_SR_PGERR_MASK
#define FLASH_FLAG_WRPERR    FLASH_SR_WRPERR_MASK
#define FLASH_FLAG_EOP       FLASH_SR_EOP_MASK
typedef uint32_t flash_flag_mask_t;

/* Flash interrupts (combinable with '|') */
#define FLASH_IT_EOP         FLASH_CR_EOPIE_MASK
#define FLASH_IT_ERR         FLASH_CR_ERRIE_MASK
typedef uint32_t flash_it_mask_t;

/* Option byte read protection levels */
#define FLASH_OB_RDP_LEVEL_0 (0xAAU)
#define FLASH_OB_RDP_LEVEL_1 (0xBBU)

/* Option byte write protection page masks (each bit protects 2 pages, bit 31 protects 62..127) */
#define FLASH_OB_WRP_ALL     (0xFFFFFFFFUL)
typedef uint32_t flash_ob_wrp_mask_t;

/**
 * @brief  Configure Flash memory read latency (wait states).
 * @param  latency  Wait-state selection (flash_latency_t).
 */
void flash_latency_set(flash_latency_t latency);

/**
 * @brief  Enable the Flash prefetch buffer.
 */
void flash_prefetch_enable(void);

/**
 * @brief  Disable the Flash prefetch buffer.
 */
void flash_prefetch_disable(void);

/**
 * @brief  Return whether the Flash prefetch buffer is currently active.
 * @retval true if enabled, false if disabled.
 */
bool flash_prefetch_status_get(void);

/**
 * @brief  Unlock the Flash program/erase control register.
 */
void flash_unlock(void);

/**
 * @brief  Lock the Flash program/erase control register.
 */
void flash_lock(void);

/**
 * @brief  Unlock the Option Bytes programming interface.
 */
void flash_ob_unlock(void);

/**
 * @brief  Lock the Option Bytes programming interface.
 */
void flash_ob_lock(void);

/**
 * @brief  Trigger an Option Bytes reload (causes a system reset).
 */
void flash_ob_launch(void);

/**
 * @brief  Wait for an ongoing Flash operation to complete or time out.
 * @param  timeout  Maximum loop iterations before returning MH_ERR_TIMEOUT.
 * @retval MH_OK on completion, MH_ERR_TIMEOUT on timeout, MH_ERR_HW on error.
 */
mh_status_t flash_wait_last_op(uint32_t timeout);

/**
 * @brief  Erase a single Flash memory page.
 * @param  page_addr  Address within the target Flash page.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_page_erase(uint32_t page_addr);

/**
 * @brief  Erase all user Flash memory pages.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_mass_erase(void);

/**
 * @brief  Program a 32-bit word into Flash memory.
 * @param  addr  Destination Flash address (halfword-aligned).
 * @param  data  32-bit word value to program.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_word_program(uint32_t addr, uint32_t data);

/**
 * @brief  Program a 16-bit halfword into Flash memory.
 * @param  addr  Destination Flash address (halfword-aligned).
 * @param  data  16-bit halfword value to program.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_halfword_program(uint32_t addr, uint16_t data);

/**
 * @brief  Erase all Option Bytes (preserves RDP level 0 if currently unprotected).
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_erase(void);

/**
 * @brief  Enable Option Bytes write protection for selected page groups.
 * @param  wrp_pages  Write protection bitmask (flash_ob_wrp_mask_t).
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_wrp_enable(flash_ob_wrp_mask_t wrp_pages);

/**
 * @brief  Configure the Option Bytes read protection (RDP) level.
 * @param  rdp_level  Protection level (FLASH_OB_RDP_LEVEL_0 or FLASH_OB_RDP_LEVEL_1).
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_rdp_config(uint8_t rdp_level);

/**
 * @brief  Program a user data byte in the Option Bytes area.
 * @param  addr  Option Byte user data address.
 * @param  data  8-bit data value to program.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_data_program(uint32_t addr, uint8_t data);

/**
 * @brief  Read the Option Bytes write protection register (WRPR).
 * @retval 32-bit write protection status mask.
 */
uint32_t flash_ob_wrp_get(void);

/**
 * @brief  Read the Option Bytes user configuration byte.
 * @retval 8-bit user option value.
 */
uint8_t flash_ob_user_get(void);

/**
 * @brief  Check whether Flash read protection (RDP) is active.
 * @retval true if read protection is enabled, false if level 0 (unprotected).
 */
bool flash_ob_rdp_get(void);

/**
 * @brief  Enable selected Flash interrupt source(s).
 * @param  it_mask  Bitmask of FLASH_IT_* flags (flash_it_mask_t).
 */
void flash_it_enable(flash_it_mask_t it_mask);

/**
 * @brief  Disable selected Flash interrupt source(s).
 * @param  it_mask  Bitmask of FLASH_IT_* flags (flash_it_mask_t).
 */
void flash_it_disable(flash_it_mask_t it_mask);

/**
 * @brief  Check whether the specified Flash status flag is set.
 * @param  flag  Flag bitmask (flash_flag_mask_t: FLASH_FLAG_*).
 * @retval true if set, false otherwise.
 */
bool flash_flag_get(flash_flag_mask_t flag);

/**
 * @brief  Clear the specified Flash status flag(s).
 * @param  flags  Bitmask of FLASH_FLAG_* flags (flash_flag_mask_t).
 */
void flash_flag_clear(flash_flag_mask_t flags);

typedef enum {
    FLASH_OP_READY,
    FLASH_OP_BUSY,
    FLASH_OP_WRITE_PROTECTED,
    FLASH_OP_PROGRAM_ERROR
} flash_op_status_t;

typedef uint8_t flash_ob_user_mask_t;
#define FLASH_OB_USER_WATCHDOG_SOFTWARE MH_BIT(0U)
#define FLASH_OB_USER_NO_STOP_RESET     MH_BIT(1U)
#define FLASH_OB_USER_NO_STANDBY_RESET  MH_BIT(2U)
#define FLASH_OB_USER_NBOOT1            MH_BIT(4U)
#define FLASH_OB_USER_VDDA_MONITOR      MH_BIT(5U)
#define FLASH_OB_USER_SRAM_PARITY_OFF   MH_BIT(6U)
#define FLASH_OB_USER_VALID_MASK (FLASH_OB_USER_WATCHDOG_SOFTWARE | FLASH_OB_USER_NO_STOP_RESET | \
                                  FLASH_OB_USER_NO_STANDBY_RESET | FLASH_OB_USER_NBOOT1 | \
                                  FLASH_OB_USER_VDDA_MONITOR | FLASH_OB_USER_SRAM_PARITY_OFF)
#define FLASH_OB_USER_VALID(x) (((x) & ~FLASH_OB_USER_VALID_MASK) == 0U)

/** @brief Return the current Flash state without waiting or clearing status flags. */
flash_op_status_t flash_status_get(void);

/**
 * @brief Program the USER option byte after unlocking option-byte writes.
 * @note Pass a complete USER configuration. A changed, previously programmed byte must be erased first.
 * @note This function never erases option bytes or reloads them. Erasing option bytes affects other settings.
 * @return MH_ERR_PARAM for invalid flags, MH_ERR_BUSY for active Flash, or MH_ERR_HW if programming is unavailable.
 */
mh_status_t flash_ob_user_write(flash_ob_user_mask_t flags);

/**
 * @brief Option Byte IWDG mode selection.
 */
typedef enum {
    FLASH_OB_IWDG_HW = 0x00U, /*!< Hardware IWDG selected */
    FLASH_OB_IWDG_SW = 0x01U  /*!< Software IWDG selected */
} flash_ob_iwdg_t;

/**
 * @brief Option Byte Stop mode reset selection.
 */
typedef enum {
    FLASH_OB_STOP_RST   = 0x00U, /*!< Reset generated when entering Stop mode */
    FLASH_OB_STOP_NORST = 0x02U  /*!< No reset generated when entering Stop mode */
} flash_ob_stop_t;

/**
 * @brief Option Byte Standby mode reset selection.
 */
typedef enum {
    FLASH_OB_STDBY_RST   = 0x00U, /*!< Reset generated when entering Standby mode */
    FLASH_OB_STDBY_NORST = 0x04U  /*!< No reset generated when entering Standby mode */
} flash_ob_stdby_t;

/**
 * @brief Option Byte BOOT1 bit selection.
 */
typedef enum {
    FLASH_OB_BOOT1_RESET = 0x00U, /*!< BOOT1 reset */
    FLASH_OB_BOOT1_SET   = 0x10U  /*!< BOOT1 set */
} flash_ob_boot1_t;

/**
 * @brief Option Byte VDDA analog monitor selection.
 */
typedef enum {
    FLASH_OB_VDDA_OFF = 0x00U, /*!< Analog monitoring on VDDA power source disabled */
    FLASH_OB_VDDA_ON  = 0x20U  /*!< Analog monitoring on VDDA power source enabled */
} flash_ob_vdda_t;

/**
 * @brief Option Byte SRAM parity check selection.
 */
typedef enum {
    FLASH_OB_SRAM_PARITY_SET   = 0x00U, /*!< SRAM parity check enabled */
    FLASH_OB_SRAM_PARITY_RESET = 0x40U  /*!< SRAM parity check disabled */
} flash_ob_sram_parity_t;

#define FLASH_OB_IWDG_VALID(x)        (((x) == FLASH_OB_IWDG_HW) || ((x) == FLASH_OB_IWDG_SW))
#define FLASH_OB_STOP_VALID(x)        (((x) == FLASH_OB_STOP_RST) || ((x) == FLASH_OB_STOP_NORST))
#define FLASH_OB_STDBY_VALID(x)       (((x) == FLASH_OB_STDBY_RST) || ((x) == FLASH_OB_STDBY_NORST))
#define FLASH_OB_BOOT1_VALID(x)       (((x) == FLASH_OB_BOOT1_RESET) || ((x) == FLASH_OB_BOOT1_SET))
#define FLASH_OB_VDDA_VALID(x)        (((x) == FLASH_OB_VDDA_OFF) || ((x) == FLASH_OB_VDDA_ON))
#define FLASH_OB_SRAM_PARITY_VALID(x) (((x) == FLASH_OB_SRAM_PARITY_SET) || ((x) == FLASH_OB_SRAM_PARITY_RESET))

/**
 * @brief  Program the IWDG, Stop, and Standby bits of the USER Option Byte.
 * @param  iwdg   IWDG hardware/software selection.
 * @param  stop   Stop mode reset selection.
 * @param  stdby  Standby mode reset selection.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_user_config(flash_ob_iwdg_t iwdg, flash_ob_stop_t stop, flash_ob_stdby_t stdby);

/**
 * @brief  Program the BOOT1 bit of the USER Option Byte.
 * @param  boot1  BOOT1 bit state.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_boot_config(flash_ob_boot1_t boot1);

/**
 * @brief  Program the VDDA analog monitor bit of the USER Option Byte.
 * @param  vdda  VDDA monitor enable/disable selection.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_vdda_config(flash_ob_vdda_t vdda);

/**
 * @brief  Program the SRAM parity check bit of the USER Option Byte.
 * @param  sram_parity  SRAM parity enable/disable selection.
 * @retval MH_OK on success, or error status code.
 */
mh_status_t flash_ob_sram_parity_config(flash_ob_sram_parity_t sram_parity);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_FLASH_H */
