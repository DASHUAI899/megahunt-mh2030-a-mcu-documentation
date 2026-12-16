/**
 * @file    mh2030a_usart.h
 * @brief   USART peripheral driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_USART_H
#define MH2030A_USART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* USART mode bitmasks */
#define USART_MODE_RX        USART_CR1_RE_MASK
#define USART_MODE_TX        USART_CR1_TE_MASK
#define USART_MODE_TX_RX     (USART_CR1_RE_MASK | USART_CR1_TE_MASK)
typedef uint32_t usart_mode_mask_t;

/* USART DMA request bitmasks */
#define USART_DMA_RX         USART_CR3_DMAR_MASK
#define USART_DMA_TX         USART_CR3_DMAT_MASK
typedef uint32_t usart_dma_mask_t;

/* USART status flags (USART_ISR) */
#define USART_FLAG_PE        USART_ISR_PE_MASK
#define USART_FLAG_FE        USART_ISR_FE_MASK
#define USART_FLAG_NF        USART_ISR_NF_MASK
#define USART_FLAG_ORE       USART_ISR_ORE_MASK
#define USART_FLAG_IDLE      USART_ISR_IDLE_MASK
#define USART_FLAG_RXNE      USART_ISR_RXNE_MASK
#define USART_FLAG_TC        USART_ISR_TC_MASK
#define USART_FLAG_TXE       USART_ISR_TXE_MASK
#define USART_FLAG_CTSIF     USART_ISR_CTSIF_MASK
#define USART_FLAG_CTS       USART_ISR_CTS_MASK
#define USART_FLAG_RTOF      USART_ISR_RTOF_MASK
#define USART_FLAG_BUSY      USART_ISR_BUSY_MASK
#define USART_FLAG_CMF       USART_ISR_CMF_MASK
#define USART_FLAG_WUF       USART_ISR_WUF_MASK
#define USART_FLAG_TEACK     USART_ISR_TEACK_MASK
#define USART_FLAG_REACK     USART_ISR_REACK_MASK
#define USART_FLAG_LBD       USART_ISR_LBDF_MASK  /*!< LIN break detected */
#define USART_FLAG_EOB       USART_ISR_EOBF_MASK  /*!< Smartcard block complete */
#define USART_FLAG_ABRF      USART_ISR_ABRF_MASK  /*!< Auto baud finished; check ABRE */
#define USART_FLAG_ABRE      USART_ISR_ABRE_MASK  /*!< Auto baud failed */
#define USART_FLAG_SBK       USART_ISR_SBKF_MASK  /*!< Break transmission pending */
#define USART_FLAG_RWU       USART_ISR_RWU_MASK   /*!< Receiver muted */
typedef uint32_t usart_flag_mask_t;

/* USART interrupt enable bitmasks (single-bit masks) */
#define USART_IT_IDLE        MH_BIT(0U)
#define USART_IT_RXNE        MH_BIT(1U)
#define USART_IT_TC          MH_BIT(2U)
#define USART_IT_TXE         MH_BIT(3U)
#define USART_IT_PE          MH_BIT(4U)
#define USART_IT_ERR         MH_BIT(5U)
#define USART_IT_CTS         MH_BIT(6U)
#define USART_IT_CM          MH_BIT(7U)
#define USART_IT_RTO         MH_BIT(8U)
#define USART_IT_WU          MH_BIT(9U)
#define USART_IT_LBD         MH_BIT(10U)
#define USART_IT_EOB         MH_BIT(11U)
typedef uint32_t usart_it_mask_t;

/* Pin inversion bitmasks */
#define USART_INV_TX         USART_CR2_TXINV_MASK
#define USART_INV_RX         USART_CR2_RXINV_MASK
typedef uint32_t usart_inv_pin_mask_t;

typedef enum {
    USART_WORD_LEN_8B = 0U,
    USART_WORD_LEN_9B = 1U
} usart_word_len_t;

typedef enum {
    USART_STOP_BITS_1   = 0U,
    USART_STOP_BITS_2   = 2U,
    USART_STOP_BITS_1_5 = 3U
} usart_stop_bits_t;

typedef enum {
    USART_PARITY_NONE = 0U,
    USART_PARITY_EVEN = 1U,
    USART_PARITY_ODD  = 2U
} usart_parity_t;

typedef enum {
    USART_FLOW_NONE    = 0U,
    USART_FLOW_RTS     = 1U,
    USART_FLOW_CTS     = 2U,
    USART_FLOW_RTS_CTS = 3U
} usart_flow_ctrl_t;

typedef enum {
    USART_WAKEUP_ADDR  = 0U,
    USART_WAKEUP_START = 2U,
    USART_WAKEUP_RXNE  = 3U
} usart_wakeup_src_t;

/* Parameter validation macros */
#define USART_INSTANCE_VALID(x) \
    (((x) == USART1) || ((x) == USART2) || ((x) == USART3) || ((x) == USART4) || \
     ((x) == USART5) || ((x) == USART6))
#define USART_WORD_LEN_VALID(x) \
    (((x) == USART_WORD_LEN_8B) || ((x) == USART_WORD_LEN_9B))
#define USART_STOP_BITS_VALID(x) \
    (((x) == USART_STOP_BITS_1) || ((x) == USART_STOP_BITS_2) || ((x) == USART_STOP_BITS_1_5))
#define USART_PARITY_VALID(x) \
    (((x) == USART_PARITY_NONE) || ((x) == USART_PARITY_EVEN) || ((x) == USART_PARITY_ODD))
#define USART_FLOW_CTRL_VALID(x) \
    (((x) == USART_FLOW_NONE) || ((x) == USART_FLOW_RTS) || ((x) == USART_FLOW_CTS) || \
     ((x) == USART_FLOW_RTS_CTS))
#define USART_WAKEUP_SRC_VALID(x) \
    (((x) == USART_WAKEUP_ADDR) || ((x) == USART_WAKEUP_START) || ((x) == USART_WAKEUP_RXNE))

typedef struct {
    uint32_t          baudrate;
    usart_word_len_t  word_len;
    usart_stop_bits_t stop_bits;
    usart_parity_t    parity;
    usart_flow_ctrl_t flow_ctrl;
    usart_mode_mask_t mode;
} usart_cfg_t;

/**
 * @brief Reset the specified USART peripheral to its default state.
 * @param usart Pointer to USART peripheral instance (USART1..USART6).
 */
void     usart_deinit(usart_reg_t *usart);

/**
 * @brief Fill a USART configuration structure with default values (115200 8N1 TX/RX).
 * @param cfg Pointer to configuration structure to initialize.
 */
void     usart_cfg_default(usart_cfg_t *cfg);

/**
 * @brief Initialize the specified USART peripheral according to the configuration.
 * @param usart Pointer to USART peripheral instance.
 * @param cfg   Pointer to USART configuration structure.
 */
void     usart_init(usart_reg_t *usart, const usart_cfg_t *cfg);

/**
 * @brief Enable the specified USART peripheral.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_enable(usart_reg_t *usart);

/**
 * @brief Disable the specified USART peripheral.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_disable(usart_reg_t *usart);

/**
 * @brief Configure the baud rate of the specified USART peripheral.
 * @param usart    Pointer to USART peripheral instance.
 * @param baudrate Target baud rate in bits per second (must be > 0).
 */
void     usart_baudrate_set(usart_reg_t *usart, uint32_t baudrate);

/**
 * @brief Write a data frame (8-bit or 9-bit) to the USART transmit data register.
 * @param usart Pointer to USART peripheral instance.
 * @param data  Data word to transmit (masked to 9 bits).
 */
void     usart_data_send(usart_reg_t *usart, uint16_t data);

/**
 * @brief Read the most recently received data frame from the USART receive register.
 * @param usart Pointer to USART peripheral instance.
 * @retval Received 9-bit data word.
 */
uint16_t usart_data_recv(const usart_reg_t *usart);

/**
 * @brief Enable DMA request(s) for the specified USART peripheral.
 * @param usart   Pointer to USART peripheral instance.
 * @param dma_req Bitmask of USART_DMA_* requests to enable.
 */
void     usart_dma_enable(usart_reg_t *usart, usart_dma_mask_t dma_req);

/**
 * @brief Disable DMA request(s) for the specified USART peripheral.
 * @param usart   Pointer to USART peripheral instance.
 * @param dma_req Bitmask of USART_DMA_* requests to disable.
 */
void     usart_dma_disable(usart_reg_t *usart, usart_dma_mask_t dma_req);

/**
 * @brief Enable one or more USART interrupt sources.
 * @param usart   Pointer to USART peripheral instance.
 * @param it_mask Bitmask of USART_IT_* interrupts to enable.
 */
void     usart_it_enable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief Disable one or more USART interrupt sources.
 * @param usart   Pointer to USART peripheral instance.
 * @param it_mask Bitmask of USART_IT_* interrupts to disable.
 */
void     usart_it_disable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified USART status flags are set.
 * @param usart Pointer to USART peripheral instance.
 * @param flag  Bitmask of USART_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool     usart_flag_get(const usart_reg_t *usart, usart_flag_mask_t flag);

/**
 * @brief Clear one or more USART status flags via the ICR register.
 * @param usart Pointer to USART peripheral instance.
 * @param flags Bitmask of clearable USART_FLAG_* flags, including LBD and EOB.
 * @note ABRF, ABRE, SBK, RWU and other non-ICR states are ignored.
 */
void     usart_flag_clear(usart_reg_t *usart, usart_flag_mask_t flags);

/**
 * @brief Check whether any of the specified USART interrupts are pending and enabled.
 * @param usart   Pointer to USART peripheral instance.
 * @param it_flag Bitmask of USART_IT_* interrupts to test.
 * @retval true  At least one specified interrupt is enabled and pending.
 * @retval false No specified interrupt is both enabled and pending.
 */
bool     usart_it_flag_get(const usart_reg_t *usart, usart_it_mask_t it_flag);

/**
 * @brief Clear pending status flags corresponding to the specified USART interrupts.
 * @param usart    Pointer to USART peripheral instance.
 * @param it_flags Bitmask of USART_IT_* interrupts to clear.
 */
void     usart_it_flag_clear(usart_reg_t *usart, usart_it_mask_t it_flags);

/* Extended features */

/**
 * @brief Enable TX/RX pin swap on the specified USART peripheral.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_swap_pins_enable(usart_reg_t *usart);

/**
 * @brief Disable TX/RX pin swap on the specified USART peripheral.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_swap_pins_disable(usart_reg_t *usart);

/**
 * @brief Enable active level inversion on the specified TX/RX pin(s).
 * @param usart Pointer to USART peripheral instance.
 * @param pins  Bitmask of USART_INV_* pins to invert.
 */
void     usart_pin_invert_enable(usart_reg_t *usart, usart_inv_pin_mask_t pins);

/**
 * @brief Disable active level inversion on the specified TX/RX pin(s).
 * @param usart Pointer to USART peripheral instance.
 * @param pins  Bitmask of USART_INV_* pins to restore to normal polarity.
 */
void     usart_pin_invert_disable(usart_reg_t *usart, usart_inv_pin_mask_t pins);

/**
 * @brief Disable receiver overrun error detection on the specified USART peripheral.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_overrun_disable(usart_reg_t *usart);

/**
 * @brief Enable USART operation in Stop mode.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_stop_mode_enable(usart_reg_t *usart);

/**
 * @brief Disable USART operation in Stop mode.
 * @param usart Pointer to USART peripheral instance.
 */
void     usart_stop_mode_disable(usart_reg_t *usart);

/**
 * @brief Select the wakeup event source from Stop mode.
 * @param usart  Pointer to USART peripheral instance.
 * @param source Wakeup event source selection.
 */
void     usart_stop_wakeup_source_set(usart_reg_t *usart, usart_wakeup_src_t source);

typedef uint32_t usart_direction_mask_t;
#define USART_DIRECTION_VALID(x) (((x) & ~USART_MODE_TX_RX) == 0U)

typedef enum {
    USART_AUTO_BAUD_START_BIT = 0U,
    USART_AUTO_BAUD_FALLING_EDGE = 1U,
    USART_AUTO_BAUD_FRAME_7F = 2U,
    USART_AUTO_BAUD_FRAME_55 = 3U
} usart_auto_baud_mode_t;

typedef enum {
    USART_DE_ACTIVE_HIGH = 0U,
    USART_DE_ACTIVE_LOW = 1U
} usart_de_polarity_t;

typedef enum {
    USART_MUTE_ON_IDLE = 0U,
    USART_MUTE_ON_ADDRESS = 1U
} usart_mute_wakeup_t;

typedef enum {
    USART_LIN_BREAK_10_BITS = 0U,
    USART_LIN_BREAK_11_BITS = 1U
} usart_lin_break_t;

typedef uint16_t usart_request_mask_t;
#define USART_REQUEST_AUTO_BAUD USART_RQR_ABRRQ_MASK
#define USART_REQUEST_BREAK     USART_RQR_SBKRQ_MASK
#define USART_REQUEST_MUTE      USART_RQR_MMRQ_MASK
#define USART_REQUEST_RX_FLUSH  USART_RQR_RXFRQ_MASK
#define USART_REQUEST_TX_FLUSH  USART_RQR_TXFRQ_MASK
#define USART_REQUESTS_VALID(x) (((x) != 0U) && (((x) & ~USART_RQR_REQUEST_MASK) == 0U))
#define USART_AUTO_BAUD_MODE_VALID(x) ((uint32_t)(x) <= USART_AUTO_BAUD_FRAME_55)
#define USART_DE_POLARITY_VALID(x) (((x) == USART_DE_ACTIVE_HIGH) || ((x) == USART_DE_ACTIVE_LOW))
#define USART_DE_TIME_VALID(x) ((x) <= (USART_CR1_DEAT_MASK >> USART_CR1_DEAT_POS))
#define USART_MUTE_WAKEUP_VALID(x) (((x) == USART_MUTE_ON_IDLE) || ((x) == USART_MUTE_ON_ADDRESS))
#define USART_LIN_BREAK_VALID(x) (((x) == USART_LIN_BREAK_10_BITS) || ((x) == USART_LIN_BREAK_11_BITS))
#define USART_RECEIVER_TIMEOUT_VALID(x) ((x) <= USART_RTOR_RTO_MASK)
#define USART_SMARTCARD_RETRY_VALID(x) ((x) <= (USART_CR3_SCARCNT_MASK >> USART_CR3_SCARCNT_POS))

/** @brief Enable or disable the selected transmitter and receiver directions. */
void usart_direction_set(usart_reg_t *usart, usart_direction_mask_t directions, bool enable);

/**
 * @brief Configure and enable or disable hardware RS-485 DE while USART is disabled.
 * @param assertion Assertion time in oversampling clock periods, from 0 to 31.
 * @param deassertion Deassertion time in oversampling clock periods, from 0 to 31.
 */
void usart_rs485_de_config(usart_reg_t *usart, bool enable, usart_de_polarity_t polarity,
                           uint8_t assertion, uint8_t deassertion);

/** @brief Enable or disable the receive-timeout counter. */
void usart_receiver_timeout_enable_set(usart_reg_t *usart, bool enable);

/** @brief Set the receiver timeout in bit periods. */
void usart_receiver_timeout_set(usart_reg_t *usart, uint32_t timeout);

/** @brief Configure and enable or disable automatic baud detection. */
void usart_auto_baud_config(usart_reg_t *usart, bool enable, usart_auto_baud_mode_t mode);

/** @brief Select single-wire half-duplex while USART is disabled. */
void usart_half_duplex_set(usart_reg_t *usart, bool enable);

/** @brief Select MSB-first data order while USART is disabled. */
void usart_msb_first_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable data inversion while USART is disabled. */
void usart_data_invert_set(usart_reg_t *usart, bool enable);

/** @brief Select whether reception errors stop DMA requests. */
void usart_dma_disable_on_rx_error_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable receiver mute mode. */
void usart_mute_mode_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable Smartcard mode while USART is disabled. */
void usart_smartcard_enable_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable Smartcard NACK generation while USART is disabled. */
void usart_smartcard_nack_set(usart_reg_t *usart, bool enable);

/** @brief Issue one or more USART request commands using a single write to RQR. */
void usart_request(usart_reg_t *usart, usart_request_mask_t requests);

/** @brief Configure synchronous clock output while USART is disabled. */
void usart_sync_clock_config(usart_reg_t *usart, bool enable, bool idle_high,
                             bool second_edge, bool last_bit_clock);

/** @brief Configure LIN mode and the break detection length while USART is disabled. */
void usart_lin_config(usart_reg_t *usart, bool enable, usart_lin_break_t length);

/** @brief Configure multiprocessor address detection and the receiver mute wake-up source. */
void usart_mute_address_config(usart_reg_t *usart, uint8_t address, bool seven_bit,
                              usart_mute_wakeup_t wakeup);

/** @brief Configure the guard time, retry count and block length for Smartcard operation. */
void usart_smartcard_timing_config(usart_reg_t *usart, uint8_t guard_time,
                                  uint8_t retry_count, uint8_t block_length);

/** @brief Configure IrDA and select normal or low-power pulses while USART is disabled. */
void usart_irda_config(usart_reg_t *usart, bool enable, bool low_power);

/** @brief Set the guard-time/prescaler register prescale value while USART is disabled. */
void usart_prescaler_set(usart_reg_t *usart, uint8_t prescaler);

/**
 * @brief USART synchronous clock initialization configuration structure.
 */
typedef struct {
    bool enable;         /*!< Enable synchronous clock output (CLKEN) */
    bool idle_high;      /*!< Clock polarity high when idle (CPOL) */
    bool second_edge;    /*!< Data capture on second clock edge (CPHA) */
    bool last_bit_clock; /*!< Output clock pulse for last data bit (LBCL) */
} usart_sync_clock_cfg_t;

/**
 * @brief  Enable 8x oversampling mode (CR1.OVER8) while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 */
void usart_oversampling8_enable(usart_reg_t *usart);

/**
 * @brief  Disable 8x oversampling mode (restore 16x oversampling) while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 */
void usart_oversampling8_disable(usart_reg_t *usart);

/**
 * @brief  Enable one-sample bit method (CR3.ONEBIT) while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 */
void usart_onebit_enable(usart_reg_t *usart);

/**
 * @brief  Disable one-sample bit method (restore three-sample majority vote) while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 */
void usart_onebit_disable(usart_reg_t *usart);

/**
 * @brief  Re-enable receiver overrun error detection (clear CR3.OVRDIS) while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 */
void usart_overrun_enable(usart_reg_t *usart);

/**
 * @brief  Populate a usart_sync_clock_cfg_t structure with default values.
 * @param  cfg  Pointer to synchronous clock configuration structure.
 */
void usart_sync_clock_cfg_default(usart_sync_clock_cfg_t *cfg);

/**
 * @brief  Initialize USART synchronous clock output according to cfg while USART is disabled.
 * @param  usart  Pointer to USART peripheral instance.
 * @param  cfg    Pointer to synchronous clock configuration structure.
 */
void usart_sync_clock_init(usart_reg_t *usart, const usart_sync_clock_cfg_t *cfg);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_USART_H */
