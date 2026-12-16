/**
 * @file    mh2030a_tim.h
 * @brief   General-purpose and advanced Timer (TIM) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_TIM_H
#define MH2030A_TIM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* TIM interrupt enable bitmasks (TIM_DIER) */
#define TIM_IT_UPDATE    (0x0001U)
#define TIM_IT_CC1       (0x0002U)
#define TIM_IT_CC2       (0x0004U)
#define TIM_IT_CC3       (0x0008U)
#define TIM_IT_CC4       (0x0010U)
#define TIM_IT_COM       (0x0020U)
#define TIM_IT_TRIGGER   (0x0040U)
#define TIM_IT_BREAK     (0x0080U)
typedef uint16_t tim_it_mask_t;

/* TIM status flag bitmasks (TIM_SR) */
#define TIM_FLAG_UPDATE  (0x0001U)
#define TIM_FLAG_CC1     (0x0002U)
#define TIM_FLAG_CC2     (0x0004U)
#define TIM_FLAG_CC3     (0x0008U)
#define TIM_FLAG_CC4     (0x0010U)
#define TIM_FLAG_COM     (0x0020U)
#define TIM_FLAG_TRIGGER (0x0040U)
#define TIM_FLAG_BREAK   (0x0080U)
#define TIM_FLAG_CC1OF   (0x0200U)
#define TIM_FLAG_CC2OF   (0x0400U)
#define TIM_FLAG_CC3OF   (0x0800U)
#define TIM_FLAG_CC4OF   (0x1000U)
typedef uint16_t tim_flag_mask_t;

/* TIM14 remap options (TIM14_OR) */
typedef enum {
    TIM14_REMAP_GPIO   = 0x0000U,
    TIM14_REMAP_RTCCLK = 0x0001U,
    TIM14_REMAP_HSE32  = 0x0002U,
    TIM14_REMAP_MCO    = 0x0003U
} tim14_remap_t;

typedef enum {
    TIM_CH_1 = 0U,
    TIM_CH_2 = 1U,
    TIM_CH_3 = 2U,
    TIM_CH_4 = 3U
} tim_channel_t;

typedef enum {
    TIM_COUNT_UP            = 0U,
    TIM_COUNT_DOWN          = 1U,
    TIM_COUNT_CENTER_DOWN   = 2U,
    TIM_COUNT_CENTER_UP     = 3U,
    TIM_COUNT_CENTER_UPDOWN = 4U
} tim_count_mode_t;

typedef enum {
    TIM_CKD_DIV1 = 0U,
    TIM_CKD_DIV2 = 1U,
    TIM_CKD_DIV4 = 2U
} tim_ckd_t;

typedef enum {
    TIM_OC_MODE_TIMING   = 0U,
    TIM_OC_MODE_ACTIVE   = 1U,
    TIM_OC_MODE_INACTIVE = 2U,
    TIM_OC_MODE_TOGGLE   = 3U,
    TIM_OC_MODE_FORCE_LO = 4U,
    TIM_OC_MODE_FORCE_HI = 5U,
    TIM_OC_MODE_PWM1     = 6U,
    TIM_OC_MODE_PWM2     = 7U
} tim_oc_mode_t;

typedef enum {
    TIM_POL_HIGH = 0U,
    TIM_POL_LOW  = 1U
} tim_polarity_t;

typedef enum {
    TIM_IC_POL_RISING  = 0U,
    TIM_IC_POL_FALLING = 1U,
    TIM_IC_POL_BOTH    = 2U
} tim_ic_polarity_t;

typedef enum {
    TIM_IC_SEL_DIRECT   = 1U,
    TIM_IC_SEL_INDIRECT = 2U,
    TIM_IC_SEL_TRC      = 3U
} tim_ic_sel_t;

typedef enum {
    TIM_IC_PSC_DIV1 = 0U,
    TIM_IC_PSC_DIV2 = 1U,
    TIM_IC_PSC_DIV4 = 2U,
    TIM_IC_PSC_DIV8 = 3U
} tim_ic_psc_t;

/* Parameter validation macros */
#define TIM_INSTANCE_VALID(x) \
    (((x) == TIM1) || ((x) == TIM2) || ((x) == TIM3) || ((x) == TIM6) || ((x) == TIM7) || \
     ((x) == TIM14) || ((x) == TIM15) || ((x) == TIM16) || ((x) == TIM17))
#define TIM_CHANNEL_VALID(x) \
    (((x) == TIM_CH_1) || ((x) == TIM_CH_2) || ((x) == TIM_CH_3) || ((x) == TIM_CH_4))
#define TIM_COUNT_MODE_VALID(x) \
    (((x) == TIM_COUNT_UP) || ((x) == TIM_COUNT_DOWN) || ((x) == TIM_COUNT_CENTER_DOWN) || \
     ((x) == TIM_COUNT_CENTER_UP) || ((x) == TIM_COUNT_CENTER_UPDOWN))
#define TIM_CKD_VALID(x) \
    (((x) == TIM_CKD_DIV1) || ((x) == TIM_CKD_DIV2) || ((x) == TIM_CKD_DIV4))
#define TIM_OC_MODE_VALID(x) \
    (((x) == TIM_OC_MODE_TIMING) || ((x) == TIM_OC_MODE_ACTIVE) || \
     ((x) == TIM_OC_MODE_INACTIVE) || ((x) == TIM_OC_MODE_TOGGLE) || \
     ((x) == TIM_OC_MODE_FORCE_LO) || ((x) == TIM_OC_MODE_FORCE_HI) || \
     ((x) == TIM_OC_MODE_PWM1) || ((x) == TIM_OC_MODE_PWM2))
#define TIM_POLARITY_VALID(x) (((x) == TIM_POL_HIGH) || ((x) == TIM_POL_LOW))
#define TIM_IC_POLARITY_VALID(x) \
    (((x) == TIM_IC_POL_RISING) || ((x) == TIM_IC_POL_FALLING) || ((x) == TIM_IC_POL_BOTH))
#define TIM_IC_SEL_VALID(x) \
    (((x) == TIM_IC_SEL_DIRECT) || ((x) == TIM_IC_SEL_INDIRECT) || ((x) == TIM_IC_SEL_TRC))
#define TIM_IC_PSC_VALID(x) \
    (((x) == TIM_IC_PSC_DIV1) || ((x) == TIM_IC_PSC_DIV2) || ((x) == TIM_IC_PSC_DIV4) || \
     ((x) == TIM_IC_PSC_DIV8))
#define TIM_IC_FILTER_VALID(x) ((x) <= 15U)
#define TIM14_REMAP_VALID(x) \
    (((x) == TIM14_REMAP_GPIO) || ((x) == TIM14_REMAP_RTCCLK) || ((x) == TIM14_REMAP_HSE32) || \
     ((x) == TIM14_REMAP_MCO))

typedef struct {
    uint16_t         prescaler;
    tim_count_mode_t count_mode;
    uint32_t         period;
    tim_ckd_t        clock_div;
    uint8_t          rep_counter;
} tim_base_cfg_t;

typedef struct {
    tim_oc_mode_t  mode;
    bool           output_enable;
    bool           output_n_enable;
    uint32_t       pulse;
    tim_polarity_t polarity;
    tim_polarity_t n_polarity;
    bool           idle_high;
    bool           n_idle_high;
} tim_oc_cfg_t;

typedef struct {
    tim_channel_t     channel;
    tim_ic_polarity_t polarity;
    tim_ic_sel_t      selection;
    tim_ic_psc_t      prescaler;
    uint8_t           filter;
} tim_ic_cfg_t;

/**
 * @brief Reset the specified timer peripheral to its default state.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_deinit(tim_reg_t *tim);

/**
 * @brief Fill a timer time-base configuration structure with default values.
 * @param cfg Pointer to time-base configuration structure to initialize.
 */
void     tim_base_cfg_default(tim_base_cfg_t *cfg);

/**
 * @brief Initialize the time-base unit of the specified timer peripheral.
 * @param tim Pointer to TIM peripheral instance.
 * @param cfg Pointer to time-base configuration structure.
 */
void     tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg);

/**
 * @brief Enable the counter of the specified timer peripheral.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_enable(tim_reg_t *tim);

/**
 * @brief Disable the counter of the specified timer peripheral.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_disable(tim_reg_t *tim);

/**
 * @brief Enable auto-reload register (ARR) preload buffering.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_arr_preload_enable(tim_reg_t *tim);

/**
 * @brief Disable auto-reload register (ARR) preload buffering.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_arr_preload_disable(tim_reg_t *tim);

/**
 * @brief Set the current counter value (CNT).
 * @param tim   Pointer to TIM peripheral instance.
 * @param count New counter value.
 */
void     tim_counter_set(tim_reg_t *tim, uint32_t count);

/**
 * @brief Read the current counter value (CNT).
 * @param tim Pointer to TIM peripheral instance.
 * @retval Current counter value.
 */
uint32_t tim_counter_get(const tim_reg_t *tim);

/**
 * @brief Set the auto-reload period value (ARR).
 * @param tim    Pointer to TIM peripheral instance.
 * @param period New auto-reload value.
 */
void     tim_autoreload_set(tim_reg_t *tim, uint32_t period);

/**
 * @brief Fill an output-compare configuration structure with default values.
 * @param cfg Pointer to output-compare configuration structure to initialize.
 */
void     tim_oc_cfg_default(tim_oc_cfg_t *cfg);

/**
 * @brief Initialize an output-compare channel of the specified timer peripheral.
 * @param tim Pointer to TIM peripheral instance.
 * @param ch  Timer channel index (TIM_CH_1..TIM_CH_4).
 * @param cfg Pointer to output-compare configuration structure.
 */
void     tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg);

/**
 * @brief Enable capture/compare register (CCR) preload buffering for a channel.
 * @param tim Pointer to TIM peripheral instance.
 * @param ch  Timer channel index (TIM_CH_1..TIM_CH_4).
 */
void     tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief Set the capture/compare register (CCR) value for a channel.
 * @param tim   Pointer to TIM peripheral instance.
 * @param ch    Timer channel index (TIM_CH_1..TIM_CH_4).
 * @param value New compare value.
 */
void     tim_ccr_set(tim_reg_t *tim, tim_channel_t ch, uint32_t value);

/**
 * @brief Read the capture/compare register (CCR) value for a channel.
 * @param tim Pointer to TIM peripheral instance.
 * @param ch  Timer channel index (TIM_CH_1..TIM_CH_4).
 * @retval Current CCR value for the selected channel.
 */
uint32_t tim_ccr_get(const tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief Enable main output (MOE) for advanced/break-capable timers.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_pwm_output_enable(tim_reg_t *tim);

/**
 * @brief Disable main output (MOE) for advanced/break-capable timers.
 * @param tim Pointer to TIM peripheral instance.
 */
void     tim_pwm_output_disable(tim_reg_t *tim);

/**
 * @brief Fill an input-capture configuration structure with default values.
 * @param cfg Pointer to input-capture configuration structure to initialize.
 */
void     tim_ic_cfg_default(tim_ic_cfg_t *cfg);

/**
 * @brief Initialize an input-capture channel of the specified timer peripheral.
 * @param tim Pointer to TIM peripheral instance.
 * @param cfg Pointer to input-capture configuration structure.
 */
void     tim_ic_init(tim_reg_t *tim, const tim_ic_cfg_t *cfg);

/**
 * @brief Configure the active capture edge polarity for an input-capture channel.
 * @param tim      Pointer to TIM peripheral instance.
 * @param ch       Timer channel index (TIM_CH_1..TIM_CH_4).
 * @param polarity Active edge polarity (rising, falling, or both).
 */
void     tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_polarity_t polarity);

/**
 * @brief Configure the TIM14 input remap option register (OR).
 * @param tim   Pointer to TIM peripheral instance (TIM14).
 * @param remap Input remap selection.
 */
void     tim_remap_set(tim_reg_t *tim, tim14_remap_t remap);

/**
 * @brief Enable one or more timer interrupt sources.
 * @param tim     Pointer to TIM peripheral instance.
 * @param it_mask Bitmask of TIM_IT_* interrupts to enable.
 */
void     tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief Disable one or more timer interrupt sources.
 * @param tim     Pointer to TIM peripheral instance.
 * @param it_mask Bitmask of TIM_IT_* interrupts to disable.
 */
void     tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified timer status flags are set.
 * @param tim  Pointer to TIM peripheral instance.
 * @param flag Bitmask of TIM_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool     tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag);

/**
 * @brief Clear one or more timer status flags.
 * @param tim   Pointer to TIM peripheral instance.
 * @param flags Bitmask of TIM_FLAG_* flags to clear.
 */
void     tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags);

/**
 * @brief Check whether any of the specified timer interrupts are pending and enabled.
 * @param tim     Pointer to TIM peripheral instance.
 * @param it_flag Bitmask of TIM_IT_* interrupts to test.
 * @retval true  At least one specified interrupt is enabled and pending.
 * @retval false No specified interrupt is both enabled and pending.
 */
bool     tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_flag);

/**
 * @brief Clear pending status flags corresponding to the specified timer interrupts.
 * @param tim      Pointer to TIM peripheral instance.
 * @param it_flags Bitmask of TIM_IT_* interrupts to clear.
 */
void     tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_flags);

typedef uint16_t tim_dma_mask_t;
#define TIM_DMA_UPDATE  MH_BIT(8U)
#define TIM_DMA_CC1     MH_BIT(9U)
#define TIM_DMA_CC2     MH_BIT(10U)
#define TIM_DMA_CC3     MH_BIT(11U)
#define TIM_DMA_CC4     MH_BIT(12U)
#define TIM_DMA_COM     MH_BIT(13U)
#define TIM_DMA_TRIGGER MH_BIT(14U)

typedef uint16_t tim_event_mask_t;
#define TIM_EVENT_UPDATE  TIM_EGR_UG_MASK
#define TIM_EVENT_CC1     MH_BIT(1U)
#define TIM_EVENT_CC2     MH_BIT(2U)
#define TIM_EVENT_CC3     MH_BIT(3U)
#define TIM_EVENT_CC4     MH_BIT(4U)
#define TIM_EVENT_COM     MH_BIT(5U)
#define TIM_EVENT_TRIGGER MH_BIT(6U)
#define TIM_EVENT_BREAK   MH_BIT(7U)

typedef enum {
    TIM_TRGO_RESET = 0U, TIM_TRGO_ENABLE, TIM_TRGO_UPDATE, TIM_TRGO_COMPARE_PULSE,
    TIM_TRGO_OC1REF, TIM_TRGO_OC2REF, TIM_TRGO_OC3REF, TIM_TRGO_OC4REF
} tim_trgo_t;

typedef enum {
    TIM_TRIGGER_ITR0 = 0U, TIM_TRIGGER_ITR1, TIM_TRIGGER_ITR2, TIM_TRIGGER_ITR3,
    TIM_TRIGGER_TI1_EDGE, TIM_TRIGGER_TI1, TIM_TRIGGER_TI2, TIM_TRIGGER_ETR
} tim_trigger_t;

typedef enum {
    TIM_SLAVE_DISABLED = 0U, TIM_SLAVE_ENCODER_TI1, TIM_SLAVE_ENCODER_TI2, TIM_SLAVE_ENCODER_BOTH,
    TIM_SLAVE_RESET, TIM_SLAVE_GATED, TIM_SLAVE_TRIGGER, TIM_SLAVE_EXTERNAL_CLOCK
} tim_slave_mode_t;

typedef enum {
    TIM_ETR_PSC_DIV1 = 0U, TIM_ETR_PSC_DIV2, TIM_ETR_PSC_DIV4, TIM_ETR_PSC_DIV8
} tim_etr_psc_t;

typedef enum {
    TIM_DMA_BASE_CR1 = 0U, TIM_DMA_BASE_CR2, TIM_DMA_BASE_SMCR, TIM_DMA_BASE_DIER,
    TIM_DMA_BASE_SR, TIM_DMA_BASE_EGR, TIM_DMA_BASE_CCMR1, TIM_DMA_BASE_CCMR2,
    TIM_DMA_BASE_CCER, TIM_DMA_BASE_CNT, TIM_DMA_BASE_PSC, TIM_DMA_BASE_ARR,
    TIM_DMA_BASE_RCR, TIM_DMA_BASE_CCR1, TIM_DMA_BASE_CCR2, TIM_DMA_BASE_CCR3,
    TIM_DMA_BASE_CCR4, TIM_DMA_BASE_BDTR
} tim_dma_base_t;

typedef enum {
    TIM_BREAK_LOCK_OFF = 0U, TIM_BREAK_LOCK_1, TIM_BREAK_LOCK_2, TIM_BREAK_LOCK_3
} tim_break_lock_t;

typedef struct {
    uint8_t dead_time; /*!< Encoded DTG value (see reference manual). */
    tim_break_lock_t lock;
    bool off_state_idle;
    bool off_state_run;
    bool break_enable;
    tim_polarity_t break_polarity;
    bool automatic_output;
} tim_break_cfg_t;

#define TIM_BASIC_INSTANCE(x) (((x) == TIM6) || ((x) == TIM7))
#define TIM_FULL_CAPTURE_INSTANCE(x) (((x) == TIM1) || ((x) == TIM2) || ((x) == TIM3))
#define TIM_BREAK_INSTANCE(x) (((x) == TIM1) || ((x) == TIM15) || ((x) == TIM16) || ((x) == TIM17))
#define TIM_SYNC_INSTANCE(x) (TIM_FULL_CAPTURE_INSTANCE(x) || ((x) == TIM15))
#define TIM_CHANNEL_AVAILABLE(x, ch) \
    (TIM_CHANNEL_VALID(ch) && !TIM_BASIC_INSTANCE(x) && \
     (TIM_FULL_CAPTURE_INSTANCE(x) || ((ch) == TIM_CH_1) || (((x) == TIM15) && ((ch) == TIM_CH_2))))
#define TIM_COMPLEMENTARY_AVAILABLE(x, ch) \
    (TIM_BREAK_INSTANCE(x) && (((ch) == TIM_CH_1) || (((x) == TIM1) && \
                               (((ch) == TIM_CH_2) || ((ch) == TIM_CH_3)))))
#define TIM_TRGO_VALID(x) ((uint32_t)(x) <= TIM_TRGO_OC4REF)
#define TIM_TRIGGER_VALID(x) ((uint32_t)(x) <= TIM_TRIGGER_ETR)
#define TIM_SLAVE_MODE_VALID(x) ((uint32_t)(x) <= TIM_SLAVE_EXTERNAL_CLOCK)
#define TIM_ENCODER_MODE_VALID(x) (((x) >= TIM_SLAVE_ENCODER_TI1) && ((x) <= TIM_SLAVE_ENCODER_BOTH))
#define TIM_ETR_PSC_VALID(x) ((uint32_t)(x) <= TIM_ETR_PSC_DIV8)
#define TIM_BREAK_LOCK_VALID(x) ((uint32_t)(x) <= TIM_BREAK_LOCK_3)
#define TIM_DMA_BURST_VALID(base, count) \
    (((uint32_t)(base) <= TIM_DMA_BASE_BDTR) && ((count) >= 1U) && \
     ((count) <= (TIM_DMA_BASE_BDTR + 1U - (uint32_t)(base))))

/** @brief Write the prescaler. If immediate is true, generate an update event to reload it. */
void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate);

/** @brief Read the timer prescaler setting. */
uint16_t tim_prescaler_get(const tim_reg_t *tim);

/** @brief Generate a combination of supported software timer events. */
void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events);

/** @brief Enable or disable the selected timer-side DMA requests. */
void tim_dma_request_set(tim_reg_t *tim, tim_dma_mask_t requests, bool enable);

/** @brief Select update events instead of capture/compare events for CC DMA requests. */
void tim_cc_dma_on_update_set(tim_reg_t *tim, bool enable);

/**
 * @brief Select the first DMA burst register and number of transfers.
 * @note The selected range must use registers implemented on the timer instance.
 */
void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count);

/** @brief Load default break and dead-time configuration values. */
void tim_break_cfg_default(tim_break_cfg_t *cfg);

/**
 * @brief Configure dead time and break behavior while main outputs are disabled.
 * @note LOCK is write-once after reset. Apply the desired lock level on the first BDTR write.
 * @return MH_ERR_BUSY if main outputs are enabled or a nonzero lock is active.
 */
mh_status_t tim_break_config(tim_reg_t *tim, const tim_break_cfg_t *cfg);

/** @brief Select the trigger output. Basic timers support reset, enable and update only. */
void tim_trigger_output_set(tim_reg_t *tim, tim_trgo_t source);

/**
 * @brief Select a slave trigger and mode on a timer with a slave controller.
 * @note Use tim_encoder_config for encoder modes so that both capture inputs are configured.
 */
void tim_slave_config(tim_reg_t *tim, tim_slave_mode_t mode, tim_trigger_t trigger);

/** @brief Enable or disable master/slave synchronization. */
void tim_master_slave_set(tim_reg_t *tim, bool enable);

/** @brief Use the internal timer clock and disable external clock mode 2. */
void tim_internal_clock_select(tim_reg_t *tim);

/**
 * @brief Configure the ETR filter, prescaler and polarity. Enable mode 2 to clock directly from ETR.
 * @note For mode 1, select TIM_SLAVE_EXTERNAL_CLOCK and TIM_TRIGGER_ETR using tim_slave_config.
 */
void tim_etr_config(tim_reg_t *tim, tim_etr_psc_t prescaler, tim_polarity_t polarity,
                    uint8_t filter, bool external_mode2);

/**
 * @brief Configure PWM input on channel 1 or 2 using the opposite channel for pulse width.
 * @note The input config must select the corresponding direct input with rising or falling polarity.
 */
void tim_pwm_input_config(tim_reg_t *tim, const tim_ic_cfg_t *input);

/** @brief Configure both encoder input channels and select an encoder counting mode. */
void tim_encoder_config(tim_reg_t *tim, tim_slave_mode_t mode,
                        tim_polarity_t ti1_polarity, tim_polarity_t ti2_polarity);

/** @brief Select the XOR of channels 1, 2 and 3 as Hall sensor input. */
void tim_hall_sensor_set(tim_reg_t *tim, bool enable);

/** @brief Enable or disable one-pulse operation. */
void tim_one_pulse_set(tim_reg_t *tim, bool enable);

/** @brief Enable or disable buffered capture/compare control for complementary outputs. */
void tim_cc_control_preload_set(tim_reg_t *tim, bool enable);

/** @brief Allow a trigger input to generate a commutation event. */
void tim_commutation_on_trigger_set(tim_reg_t *tim, bool enable);

/** @brief Select the filtered ETR signal instead of the internal OC reference-clear input. */
void tim_oc_clear_source_set(tim_reg_t *tim, bool enable);

/** @brief Disable output-compare preload on an implemented channel. */
void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t channel);

/** @brief Enable or disable fast output compare. */
void tim_oc_fast_set(tim_reg_t *tim, tim_channel_t channel, bool enable);

/** @brief Enable or disable the OC reference-clear input for a channel. */
void tim_oc_clear_set(tim_reg_t *tim, tim_channel_t channel, bool enable);

/** @brief Set or force the output-compare mode without changing compare data. */
void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t channel, tim_oc_mode_t mode);

/** @brief Set the input capture prescale on an implemented channel. */
void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t channel, tim_ic_psc_t prescaler);

/** @brief Enable or disable the selected channel or its complementary output. */
void tim_channel_enable_set(tim_reg_t *tim, tim_channel_t channel, bool complementary, bool enable);

/** @brief Set output polarity for the selected main or complementary channel. */
void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                         tim_polarity_t polarity);

/** @brief Select the trigger input without changing the slave mode. */
void tim_trigger_input_set(tim_reg_t *tim, tim_trigger_t trigger);

/**
 * @brief Configure external clock mode 1 from TI1, the TI1 edge detector, or TI2.
 * @note The source must match the channel in input. Start the counter separately.
 */
void tim_external_input_clock_config(tim_reg_t *tim, tim_trigger_t source,
                                     const tim_ic_cfg_t *input);

/**
 * @brief Timer update request source selection (CR1.URS).
 */
typedef enum {
    TIM_UPDATE_SRC_GLOBAL  = 0U, /*!< Counter overflow/underflow, UG bit, or slave controller */
    TIM_UPDATE_SRC_REGULAR = 1U  /*!< Counter overflow/underflow only */
} tim_update_src_t;

#define TIM_UPDATE_SRC_VALID(x)                                                                    \
    (((x) == TIM_UPDATE_SRC_GLOBAL) || ((x) == TIM_UPDATE_SRC_REGULAR))
#define TIM_INTERNAL_TRIGGER_VALID(x) ((uint32_t)(x) <= TIM_TRIGGER_ITR3)

/**
 * @brief  Change the timer counting direction / center-aligned mode at runtime.
 * @param  tim   Timer peripheral instance (TIM1, TIM2, TIM3).
 * @param  mode  Counting mode (tim_count_mode_t).
 */
void tim_count_mode_set(tim_reg_t *tim, tim_count_mode_t mode);

/**
 * @brief  Disable or re-enable timer update event generation (CR1.UDIS).
 * @param  tim      Timer peripheral instance.
 * @param  disable  true to disable update events, false to enable them.
 */
void tim_update_disable_set(tim_reg_t *tim, bool disable);

/**
 * @brief  Select the timer update interrupt / DMA request source (CR1.URS).
 * @param  tim     Timer peripheral instance.
 * @param  source  Update request source (tim_update_src_t).
 */
void tim_update_request_set(tim_reg_t *tim, tim_update_src_t source);

/**
 * @brief  Configure the timer dead-time and digital filter clock division (CR1.CKD).
 * @param  tim  Timer peripheral instance (non-basic timer).
 * @param  ckd  Clock division ratio (tim_ckd_t).
 */
void tim_clock_division_set(tim_reg_t *tim, tim_ckd_t ckd);

/**
 * @brief  Configure External Clock Mode 1 using the ETR pin.
 * @param  tim        Timer peripheral instance (TIM1, TIM2, TIM3).
 * @param  prescaler  ETR prescaler (tim_etr_psc_t).
 * @param  polarity   ETR polarity (tim_polarity_t).
 * @param  filter     ETR digital filter (0..15).
 */
void tim_etr_clock_mode1_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter);

/**
 * @brief  Configure External Clock Mode 2 using the ETR pin.
 * @param  tim        Timer peripheral instance (TIM1, TIM2, TIM3).
 * @param  prescaler  ETR prescaler (tim_etr_psc_t).
 * @param  polarity   ETR polarity (tim_polarity_t).
 * @param  filter     ETR digital filter (0..15).
 */
void tim_etr_clock_mode2_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter);

/**
 * @brief  Configure an internal trigger (ITR0..ITR3) as external clock source.
 * @param  tim      Timer peripheral instance with slave controller.
 * @param  trigger  Internal trigger selection (TIM_TRIGGER_ITR0..TIM_TRIGGER_ITR3).
 */
void tim_itrx_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_TIM_H */
