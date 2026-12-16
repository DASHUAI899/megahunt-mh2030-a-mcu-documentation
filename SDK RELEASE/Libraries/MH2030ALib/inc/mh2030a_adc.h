/**
 * @file    mh2030a_adc.h
 * @brief   Analog-to-Digital Converter (ADC) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_ADC_H
#define MH2030A_ADC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* ADC channels (bitmask in ADC_CHSELR) */
#define ADC_CH_0             MH_BIT(0U)
#define ADC_CH_1             MH_BIT(1U)
#define ADC_CH_2             MH_BIT(2U)
#define ADC_CH_3             MH_BIT(3U)
#define ADC_CH_4             MH_BIT(4U)
#define ADC_CH_5             MH_BIT(5U)
#define ADC_CH_6             MH_BIT(6U)
#define ADC_CH_7             MH_BIT(7U)
#define ADC_CH_8             MH_BIT(8U)
#define ADC_CH_9             MH_BIT(9U)
#define ADC_CH_10            MH_BIT(10U)
#define ADC_CH_11            MH_BIT(11U)
#define ADC_CH_12            MH_BIT(12U)
#define ADC_CH_13            MH_BIT(13U)
#define ADC_CH_14            MH_BIT(14U)
#define ADC_CH_15            MH_BIT(15U)
#define ADC_CH_TEMPSENSOR    MH_BIT(16U)
#define ADC_CH_VREFINT       MH_BIT(17U)
#define ADC_CH_VBAT          MH_BIT(18U)
typedef uint32_t adc_ch_mask_t;

/* ADC status flags (ADC_ISR) */
#define ADC_FLAG_ADRDY       ADC_ISR_ADRDY_MASK
#define ADC_FLAG_EOSMP       ADC_ISR_EOSMP_MASK
#define ADC_FLAG_EOC         ADC_ISR_EOC_MASK
#define ADC_FLAG_EOSEQ       ADC_ISR_EOSEQ_MASK
#define ADC_FLAG_OVR         ADC_ISR_OVR_MASK
#define ADC_FLAG_AWD         ADC_ISR_AWD_MASK
typedef uint32_t adc_flag_mask_t;

/** ADC control states read from CR, independent of ISR flags. */
#define ADC_CTRL_ENABLED           ADC_CR_ADEN_MASK
#define ADC_CTRL_DISABLE_PENDING   ADC_CR_ADDIS_MASK
#define ADC_CTRL_CONVERSION_ACTIVE ADC_CR_ADSTART_MASK
#define ADC_CTRL_STOP_PENDING      ADC_CR_ADSTP_MASK
#define ADC_CTRL_CALIBRATING       ADC_CR_ADCAL_MASK
typedef uint32_t adc_control_mask_t;

#define ADC_CTRL_ALL (ADC_CTRL_ENABLED | ADC_CTRL_DISABLE_PENDING | ADC_CTRL_CONVERSION_ACTIVE | \
                      ADC_CTRL_STOP_PENDING | ADC_CTRL_CALIBRATING)
#define ADC_CONTROL_MASK_VALID(x) (((x) != 0U) && (((x) & ~ADC_CTRL_ALL) == 0U))

typedef enum {
    ADC_DMA_ONE_SHOT = 0U,
    ADC_DMA_CIRCULAR = 1U
} adc_dma_mode_t;

#define ADC_DMA_MODE_VALID(x) (((x) == ADC_DMA_ONE_SHOT) || ((x) == ADC_DMA_CIRCULAR))

/* ADC interrupts (ADC_IER) */
#define ADC_IT_ADRDY         ADC_ISR_ADRDY_MASK
#define ADC_IT_EOSMP         ADC_ISR_EOSMP_MASK
#define ADC_IT_EOC           ADC_ISR_EOC_MASK
#define ADC_IT_EOSEQ         ADC_ISR_EOSEQ_MASK
#define ADC_IT_OVR           ADC_ISR_OVR_MASK
#define ADC_IT_AWD           ADC_ISR_AWD_MASK
typedef uint32_t adc_it_mask_t;

typedef enum {
    ADC_RES_12BIT = 0U,
    ADC_RES_10BIT = 1U,
    ADC_RES_8BIT  = 2U,
    ADC_RES_6BIT  = 3U
} adc_res_t;

typedef enum {
    ADC_ALIGN_RIGHT = 0U,
    ADC_ALIGN_LEFT  = 1U
} adc_align_t;

typedef enum {
    ADC_SCAN_UPWARD   = 0U,
    ADC_SCAN_BACKWARD = 1U
} adc_scan_dir_t;

typedef enum {
    ADC_TRIG_EDGE_NONE    = 0U,
    ADC_TRIG_EDGE_RISING  = 1U,
    ADC_TRIG_EDGE_FALLING = 2U,
    ADC_TRIG_EDGE_BOTH    = 3U
} adc_trig_edge_t;

typedef enum {
    ADC_CLK_ADCCLK    = 0U, /*!< Asynchronous HSI14 clock */
    ADC_CLK_PCLK_DIV2 = 1U,
    ADC_CLK_PCLK_DIV4 = 2U,
    ADC_CLK_PCLK_DIV8 = 3U
} adc_clk_mode_t;

typedef enum {
    ADC_SAMPLE_1_5   = 0U,
    ADC_SAMPLE_7_5   = 1U,
    ADC_SAMPLE_13_5  = 2U,
    ADC_SAMPLE_28_5  = 3U,
    ADC_SAMPLE_41_5  = 4U,
    ADC_SAMPLE_55_5  = 5U,
    ADC_SAMPLE_71_5  = 6U,
    ADC_SAMPLE_239_5 = 7U
} adc_sample_time_t;

/* Parameter validation macros */
#define ADC_INSTANCE_VALID(x) ((x) == ADC1)
#define ADC_RES_VALID(x) \
    (((x) == ADC_RES_12BIT) || ((x) == ADC_RES_10BIT) || ((x) == ADC_RES_8BIT) || \
     ((x) == ADC_RES_6BIT))
#define ADC_ALIGN_VALID(x)    (((x) == ADC_ALIGN_RIGHT) || ((x) == ADC_ALIGN_LEFT))
#define ADC_SCAN_DIR_VALID(x) (((x) == ADC_SCAN_UPWARD) || ((x) == ADC_SCAN_BACKWARD))
#define ADC_TRIG_EDGE_VALID(x) \
    (((x) == ADC_TRIG_EDGE_NONE) || ((x) == ADC_TRIG_EDGE_RISING) || \
     ((x) == ADC_TRIG_EDGE_FALLING) || ((x) == ADC_TRIG_EDGE_BOTH))
#define ADC_TRIG_SRC_VALID(x) ((x) <= 7U)
#define ADC_CLK_MODE_VALID(x) \
    (((x) == ADC_CLK_ADCCLK) || ((x) == ADC_CLK_PCLK_DIV2) || ((x) == ADC_CLK_PCLK_DIV4) || \
     ((x) == ADC_CLK_PCLK_DIV8))
#define ADC_SAMPLE_TIME_VALID(x) \
    (((x) == ADC_SAMPLE_1_5) || ((x) == ADC_SAMPLE_7_5) || ((x) == ADC_SAMPLE_13_5) || \
     ((x) == ADC_SAMPLE_28_5) || ((x) == ADC_SAMPLE_41_5) || ((x) == ADC_SAMPLE_55_5) || \
     ((x) == ADC_SAMPLE_71_5) || ((x) == ADC_SAMPLE_239_5))

typedef struct {
    adc_res_t       resolution;
    bool            continuous;
    adc_trig_edge_t trig_edge;
    uint8_t         trig_src;
    adc_align_t     align;
    adc_scan_dir_t  scan_dir;
} adc_cfg_t;

/**
 * @brief Reset the specified ADC peripheral to its default state.
 * @param adc Pointer to ADC peripheral instance (ADC1).
 */
void     adc_deinit(adc_reg_t *adc);

/**
 * @brief Fill an ADC configuration structure with default values.
 * @param cfg Pointer to configuration structure to initialize.
 */
void     adc_cfg_default(adc_cfg_t *cfg);

/**
 * @brief Initialize the specified ADC peripheral according to the configuration.
 * @param adc Pointer to ADC peripheral instance.
 * @param cfg Pointer to ADC configuration structure.
 */
void     adc_init(adc_reg_t *adc, const adc_cfg_t *cfg);

/**
 * @brief Configure the ADC clock mode (asynchronous HSI14 or synchronous PCLK divider).
 * @param adc  Pointer to ADC peripheral instance.
 * @param mode Clock mode selection.
 */
void     adc_clock_mode_set(adc_reg_t *adc, adc_clk_mode_t mode);

/**
 * @brief Enable the specified ADC peripheral.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_enable(adc_reg_t *adc);

/**
 * @brief Request disabling of the specified ADC peripheral.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_disable(adc_reg_t *adc);

/**
 * @brief Run ADC self-calibration and return the resulting calibration factor.
 * @param adc Pointer to ADC peripheral instance.
 * @return Calibration factor on success or zero on failure.
 * @note Use adc_calibrate_checked() to distinguish a valid zero from failure.
 */
uint32_t adc_calibrate(adc_reg_t *adc);

/**
 * @brief Calibrate a disabled, idle ADC with a bounded wait.
 * @param adc ADC instance.
 * @param[out] factor Calibration result, updated only on success.
 * @return MH_OK, MH_ERR_PARAM, MH_ERR_BUSY or MH_ERR_TIMEOUT.
 */
mh_status_t adc_calibrate_checked(adc_reg_t *adc, uint32_t *factor);

/**
 * @brief Test ADC control states without reading the interrupt status register.
 * @param adc ADC instance.
 * @param mask One or more ADC_CTRL_* bits.
 * @return True if any requested state is active.
 */
bool adc_control_state_get(const adc_reg_t *adc, adc_control_mask_t mask);

/**
 * @brief Select the DMA request mode without changing DMAEN.
 * @param adc ADC instance with no conversion in progress.
 * @param mode One-shot or circular request mode.
 * @return MH_OK, MH_ERR_PARAM or MH_ERR_BUSY if conversion is active.
 */
mh_status_t adc_dma_mode_set(adc_reg_t *adc, adc_dma_mode_t mode);

/**
 * @brief Add channel(s) to the ADC conversion sequence and set the sampling time.
 * @param adc         Pointer to ADC peripheral instance.
 * @param channels    Bitmask of ADC_CH_* channels to enable.
 * @param sample_time Sampling time selection.
 */
void     adc_channel_config(adc_reg_t *adc, adc_ch_mask_t channels, adc_sample_time_t sample_time);

/**
 * @brief Clear all selected channels in the ADC channel selection register.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_channel_clear(adc_reg_t *adc);

/**
 * @brief Start ADC regular conversion.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_start(adc_reg_t *adc);

/**
 * @brief Stop an ongoing ADC conversion.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_stop(adc_reg_t *adc);

/**
 * @brief Read the latest conversion result from the ADC data register.
 * @param adc Pointer to ADC peripheral instance.
 * @retval 16-bit conversion data value.
 */
uint16_t adc_data_get(const adc_reg_t *adc);

/**
 * @brief Enable ADC DMA transfer requests.
 * @param adc      Pointer to ADC peripheral instance.
 * @param circular true for circular DMA mode, false for one-shot DMA mode.
 */
void     adc_dma_enable(adc_reg_t *adc, bool circular);

/**
 * @brief Disable ADC DMA transfer requests.
 * @param adc Pointer to ADC peripheral instance.
 */
void     adc_dma_disable(adc_reg_t *adc);

/**
 * @brief Enable the internal voltage reference (VREFINT) channel.
 */
void     adc_vrefint_enable(void);

/**
 * @brief Disable the internal voltage reference (VREFINT) channel.
 */
void     adc_vrefint_disable(void);

/**
 * @brief Enable the internal temperature sensor channel.
 */
void     adc_tempsensor_enable(void);

/**
 * @brief Disable the internal temperature sensor channel.
 */
void     adc_tempsensor_disable(void);

/**
 * @brief Enable one or more ADC interrupt sources.
 * @param adc     Pointer to ADC peripheral instance.
 * @param it_mask Bitmask of ADC_IT_* interrupts to enable.
 */
void     adc_it_enable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief Disable one or more ADC interrupt sources.
 * @param adc     Pointer to ADC peripheral instance.
 * @param it_mask Bitmask of ADC_IT_* interrupts to disable.
 */
void     adc_it_disable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified ADC status flags are set.
 * @param adc  Pointer to ADC peripheral instance.
 * @param flag Bitmask of ADC_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool     adc_flag_get(const adc_reg_t *adc, adc_flag_mask_t flag);

/**
 * @brief Clear one or more ADC status flags.
 * @param adc   Pointer to ADC peripheral instance.
 * @param flags Bitmask of ADC_FLAG_* flags to clear.
 */
void     adc_flag_clear(adc_reg_t *adc, adc_flag_mask_t flags);

/**
 * @brief Check whether any of the specified ADC interrupts are pending and enabled.
 * @param adc     Pointer to ADC peripheral instance.
 * @param it_flag Bitmask of ADC_IT_* interrupts to test.
 * @retval true  At least one specified interrupt is enabled and pending.
 * @retval false No specified interrupt is both enabled and pending.
 */
bool     adc_it_flag_get(const adc_reg_t *adc, adc_it_mask_t it_flag);

/**
 * @brief Clear pending status flags corresponding to the specified ADC interrupts.
 * @param adc      Pointer to ADC peripheral instance.
 * @param it_flags Bitmask of ADC_IT_* interrupts to clear.
 */
void     adc_it_flag_clear(adc_reg_t *adc, adc_it_mask_t it_flags);

#define ADC_WATCHDOG_CHANNEL_MAX (18U)
#define ADC_WATCHDOG_THRESHOLD_MAX (0x0FFFU)
#define ADC_WATCHDOG_CHANNEL_VALID(x) ((uint32_t)(x) <= ADC_WATCHDOG_CHANNEL_MAX)
#define ADC_WATCHDOG_THRESHOLDS_VALID(low, high) \
    (((low) <= (high)) && ((high) <= ADC_WATCHDOG_THRESHOLD_MAX))

/**
 * @brief Enable or disable continuous conversion.
 * @note Configure while no conversion is in progress.
 */
void adc_continuous_set(adc_reg_t *adc, bool enable);

/**
 * @brief Enable or disable automatic ADC power-off.
 * @note Configure while no conversion is in progress.
 */
void adc_auto_power_off_set(adc_reg_t *adc, bool enable);

/**
 * @brief Enable or disable waiting for the previous conversion data to be read.
 * @note Configure while no conversion is in progress.
 */
void adc_wait_mode_set(adc_reg_t *adc, bool enable);

/**
 * @brief Enable or disable discontinuous conversion.
 * @note Configure while no conversion is in progress.
 */
void adc_discontinuous_set(adc_reg_t *adc, bool enable);

/**
 * @brief Select whether new results overwrite unread data on overrun.
 * @note Configure while no conversion is in progress.
 */
void adc_overrun_overwrite_set(adc_reg_t *adc, bool enable);

/**
 * @brief Enable or disable the analog watchdog.
 * @note Configure while no conversion is in progress.
 */
void adc_watchdog_enable_set(adc_reg_t *adc, bool enable);

/**
 * @brief Select single-channel monitoring instead of all enabled channels.
 * @note Configure while no conversion is in progress.
 */
void adc_watchdog_single_channel_set(adc_reg_t *adc, bool enable);

/** @brief Enable or disable the internal VBAT channel when supported by the device. */
void adc_vbat_set(bool enable);

/** @brief Select the channel number for single-channel watchdog monitoring. */
void adc_watchdog_channel_set(adc_reg_t *adc, uint8_t channel);

/** @brief Set the inclusive 12-bit analog watchdog thresholds. */
void adc_watchdog_thresholds_set(adc_reg_t *adc, uint16_t low, uint16_t high);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_ADC_H */
