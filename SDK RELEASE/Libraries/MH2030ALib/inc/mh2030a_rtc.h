/**
 * @file    mh2030a_rtc.h
 * @brief   Real-Time Clock (RTC) driver interface for MH2030A series MCUs.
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

#ifndef MH2030A_RTC_H
#define MH2030A_RTC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030a.h"

/* RTC alarm mask bitmasks */
#define RTC_ALARM_MASK_NONE       (0x00000000UL)
#define RTC_ALARM_MASK_DATEWEEK   MH_BIT(31U)
#define RTC_ALARM_MASK_HOURS      MH_BIT(23U)
#define RTC_ALARM_MASK_MINUTES    MH_BIT(15U)
#define RTC_ALARM_MASK_SECONDS    MH_BIT(7U)
#define RTC_ALARM_MASK_ALL        (0x80808080UL)
typedef uint32_t rtc_alarm_mask_t;

/* RTC interrupts */
#define RTC_IT_ALRA               RTC_CR_ALRAIE_MASK
#define RTC_IT_WUT                RTC_CR_WUTIE_MASK
#define RTC_IT_TS                 RTC_CR_TSIE_MASK
typedef uint32_t rtc_it_mask_t;

/* RTC status flags */
#define RTC_FLAG_ALRAF            RTC_ISR_ALRAF_MASK
#define RTC_FLAG_WUTF             RTC_ISR_WUTF_MASK
#define RTC_FLAG_TSF              RTC_ISR_TSF_MASK
#define RTC_FLAG_TSOVF            RTC_ISR_TSOVF_MASK
#define RTC_FLAG_RSF              RTC_ISR_RSF_MASK
#define RTC_FLAG_INITS            RTC_ISR_INITS_MASK
typedef uint32_t rtc_flag_mask_t;

typedef enum {
    RTC_HOUR_FMT_24 = 0U,
    RTC_HOUR_FMT_12 = 1U
} rtc_hour_fmt_t;

typedef enum {
    RTC_WUT_CLK_RTCCLK_DIV16  = 0U,
    RTC_WUT_CLK_RTCCLK_DIV8   = 1U,
    RTC_WUT_CLK_RTCCLK_DIV4   = 2U,
    RTC_WUT_CLK_RTCCLK_DIV2   = 3U,
    RTC_WUT_CLK_CK_SPRE_16BIT = 4U,
    RTC_WUT_CLK_CK_SPRE_17BIT = 6U
} rtc_wut_clk_t;

/* Parameter validation macros */
#define RTC_HOUR_FMT_VALID(x) \
    (((x) == RTC_HOUR_FMT_24) || ((x) == RTC_HOUR_FMT_12))
#define RTC_WUT_CLK_VALID(x) \
    (((x) == RTC_WUT_CLK_RTCCLK_DIV16) || ((x) == RTC_WUT_CLK_RTCCLK_DIV8) || \
     ((x) == RTC_WUT_CLK_RTCCLK_DIV4) || ((x) == RTC_WUT_CLK_RTCCLK_DIV2) || \
     ((x) == RTC_WUT_CLK_CK_SPRE_16BIT) || ((x) == RTC_WUT_CLK_CK_SPRE_17BIT))
#define RTC_BKP_INDEX_VALID(x) ((x) < RTC_BKP_COUNT)

typedef struct {
    rtc_hour_fmt_t hour_format;
    uint8_t        asynch_prediv;
    uint16_t       synch_prediv;
} rtc_cfg_t;

typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    bool    pm;
} rtc_time_t;

typedef struct {
    uint8_t weekday; /*!< 1..7 (Monday..Sunday) */
    uint8_t month;   /*!< 1..12 */
    uint8_t date;    /*!< 1..31 */
    uint8_t year;    /*!< 0..99 */
} rtc_date_t;

typedef struct {
    rtc_time_t       time;
    rtc_alarm_mask_t mask;
    bool             weekday_sel;
    uint8_t          date_weekday;
} rtc_alarm_cfg_t;

/**
 * @brief Unlock RTC register write protection by writing the key sequence.
 */
void        rtc_write_protect_disable(void);

/**
 * @brief Re-enable RTC register write protection.
 */
void        rtc_write_protect_enable(void);

/**
 * @brief Enter RTC initialization mode and wait until INITF is set.
 * @retval MH_OK          Entered initialization mode successfully.
 * @retval MH_ERR_TIMEOUT Timed out waiting for INITF flag.
 */
mh_status_t rtc_init_mode_enter(void);

/**
 * @brief Exit RTC initialization mode to resume calendar counting.
 */
void        rtc_init_mode_exit(void);

/**
 * @brief Wait for RTC calendar shadow registers to synchronize (RSF flag).
 * @retval MH_OK          Shadow registers synchronized.
 * @retval MH_ERR_TIMEOUT Timed out waiting for RSF flag.
 */
mh_status_t rtc_synchro_wait(void);

/**
 * @brief Fill an RTC configuration structure with default values (24h, 32768 Hz prescalers).
 * @param cfg Pointer to configuration structure to initialize.
 */
void        rtc_cfg_default(rtc_cfg_t *cfg);

/**
 * @brief Initialize RTC hour format and asynchronous/synchronous prescalers.
 * @param cfg Pointer to RTC configuration structure.
 * @retval MH_OK          Initialization succeeded.
 * @retval MH_ERR_PARAM   Invalid configuration pointer.
 * @retval MH_ERR_TIMEOUT Timed out entering initialization mode.
 */
mh_status_t rtc_init(const rtc_cfg_t *cfg);

/**
 * @brief Set the current RTC time in binary format.
 * @param time Pointer to time structure (hours, minutes, seconds, AM/PM).
 * @retval MH_OK          Time updated successfully.
 * @retval MH_ERR_PARAM   Invalid time pointer.
 * @retval MH_ERR_TIMEOUT Timed out entering init mode or synchronizing.
 */
mh_status_t rtc_time_set(const rtc_time_t *time);

/**
 * @brief Read the current RTC time in binary format.
 * @param time Pointer to time structure to populate.
 */
void        rtc_time_get(rtc_time_t *time);

/**
 * @brief Set the current RTC calendar date in binary format.
 * @param date Pointer to date structure (year, month, date, weekday).
 * @retval MH_OK          Date updated successfully.
 * @retval MH_ERR_PARAM   Invalid date pointer.
 * @retval MH_ERR_TIMEOUT Timed out entering init mode or synchronizing.
 */
mh_status_t rtc_date_set(const rtc_date_t *date);

/**
 * @brief Read the current RTC calendar date in binary format.
 * @param date Pointer to date structure to populate.
 */
void        rtc_date_get(rtc_date_t *date);

/**
 * @brief Configure RTC Alarm A time, date/weekday, and field comparison masks.
 * @param alarm Pointer to alarm configuration structure.
 */
void        rtc_alarm_set(const rtc_alarm_cfg_t *alarm);

/**
 * @brief Enable RTC Alarm A.
 * @retval MH_OK Operation succeeded.
 */
mh_status_t rtc_alarm_enable(void);

/**
 * @brief Disable RTC Alarm A and wait until alarm register write access is allowed.
 * @retval MH_OK          Alarm disabled successfully.
 * @retval MH_ERR_TIMEOUT Timed out waiting for ALRAWF flag.
 */
mh_status_t rtc_alarm_disable(void);

/**
 * @brief Configure the RTC periodic wakeup timer clock source and reload value.
 * @param clk_src Wakeup timer clock source selection.
 * @param counter 16-bit wakeup auto-reload counter value.
 * @retval MH_OK          Wakeup timer configured successfully.
 * @retval MH_ERR_TIMEOUT Timed out disabling the wakeup timer before reconfiguration.
 */
mh_status_t rtc_wakeup_config(rtc_wut_clk_t clk_src, uint16_t counter);

/**
 * @brief Enable the RTC periodic wakeup timer.
 */
void        rtc_wakeup_enable(void);

/**
 * @brief Disable the RTC periodic wakeup timer and wait until WUTWF is set.
 * @retval MH_OK          Wakeup timer disabled successfully.
 * @retval MH_ERR_TIMEOUT Timed out waiting for WUTWF flag.
 */
mh_status_t rtc_wakeup_disable(void);

/**
 * @brief Enable one or more RTC interrupt sources.
 * @param it_mask Bitmask of RTC_IT_* interrupts to enable.
 */
void        rtc_it_enable(rtc_it_mask_t it_mask);

/**
 * @brief Disable one or more RTC interrupt sources.
 * @param it_mask Bitmask of RTC_IT_* interrupts to disable.
 */
void        rtc_it_disable(rtc_it_mask_t it_mask);

/**
 * @brief Check whether any of the specified RTC status flags are set.
 * @param flag Bitmask of RTC_FLAG_* flags to test.
 * @retval true  At least one specified flag is set.
 * @retval false None of the specified flags are set.
 */
bool        rtc_flag_get(rtc_flag_mask_t flag);

/**
 * @brief Clear one or more RTC status flags.
 * @param flags Bitmask of RTC_FLAG_* flags to clear.
 */
void        rtc_flag_clear(rtc_flag_mask_t flags);

/**
 * @brief Write a 32-bit value to the specified RTC backup register.
 * @param index Backup register index (0..RTC_BKP_COUNT-1).
 * @param value 32-bit data value to store.
 */
void        rtc_backup_write(uint8_t index, uint32_t value);

/**
 * @brief Read a 32-bit value from the specified RTC backup register.
 * @param index Backup register index (0..RTC_BKP_COUNT-1).
 * @retval Stored 32-bit value, or 0 if index is out of range.
 */
uint32_t    rtc_backup_read(uint8_t index);

#define RTC_FLAG_TAMPER1 RTC_ISR_TAMP1F_MASK
#define RTC_FLAG_TAMPER2 RTC_ISR_TAMP2F_MASK
#define RTC_FLAG_TAMPER3 RTC_ISR_TAMP3F_MASK
#define RTC_IT_TAMPER    MH_BIT(31U)

typedef uint32_t rtc_tamper_mask_t;
#define RTC_TAMPER_1 RTC_TAFCR_TAMP1E_MASK
#define RTC_TAMPER_2 RTC_TAFCR_TAMP2E_MASK
#define RTC_TAMPER_3 RTC_TAFCR_TAMP3E_MASK
#define RTC_TAMPER_ALL (RTC_TAMPER_1 | RTC_TAMPER_2 | RTC_TAMPER_3)
#define RTC_TAMPER_VALID(x) (((x) != 0U) && (((x) & ~RTC_TAMPER_ALL) == 0U))

typedef enum {
    RTC_EDGE_RISING = 0U,
    RTC_EDGE_FALLING = 1U
} rtc_edge_t;

typedef enum {
    RTC_TAMPER_NO_FILTER = 0U,
    RTC_TAMPER_FILTER_2 = 1U,
    RTC_TAMPER_FILTER_4 = 2U,
    RTC_TAMPER_FILTER_8 = 3U
} rtc_tamper_filter_t;

typedef enum {
    RTC_TAMPER_SAMPLE_DIV32768 = 0U, RTC_TAMPER_SAMPLE_DIV16384,
    RTC_TAMPER_SAMPLE_DIV8192, RTC_TAMPER_SAMPLE_DIV4096,
    RTC_TAMPER_SAMPLE_DIV2048, RTC_TAMPER_SAMPLE_DIV1024,
    RTC_TAMPER_SAMPLE_DIV512, RTC_TAMPER_SAMPLE_DIV256
} rtc_tamper_sample_t;

typedef enum {
    RTC_TAMPER_PRECHARGE_1 = 0U, RTC_TAMPER_PRECHARGE_2,
    RTC_TAMPER_PRECHARGE_4, RTC_TAMPER_PRECHARGE_8
} rtc_tamper_precharge_t;

typedef enum {
    RTC_OUTPUT_OFF = 0U, RTC_OUTPUT_ALARM_A = 1U, RTC_OUTPUT_WAKEUP = 3U
} rtc_output_t;

typedef enum {
    RTC_CALIBRATION_32S = 0U, RTC_CALIBRATION_16S, RTC_CALIBRATION_8S
} rtc_calibration_period_t;

typedef enum {
    RTC_CALIBRATION_OUTPUT_512HZ = 0U, RTC_CALIBRATION_OUTPUT_1HZ
} rtc_calibration_output_t;

typedef struct {
    rtc_time_t time;
    uint8_t weekday;
    uint8_t month;
    uint8_t day;
    uint16_t subsecond;
} rtc_timestamp_t;

#define RTC_EDGE_VALID(x) (((x) == RTC_EDGE_RISING) || ((x) == RTC_EDGE_FALLING))
#define RTC_SUBSECOND_VALID(x) ((x) <= RTC_ALRMASSR_SS_MASK)
#define RTC_ALARM_SUBSECOND_BITS_VALID(x) ((x) <= (RTC_ALRMASSR_MASKSS_MASK >> RTC_ALRMASSR_MASKSS_POS))
#define RTC_TAMPER_FILTER_VALID(x) ((uint32_t)(x) <= RTC_TAMPER_FILTER_8)
#define RTC_TAMPER_SAMPLE_VALID(x) ((uint32_t)(x) <= RTC_TAMPER_SAMPLE_DIV256)
#define RTC_TAMPER_PRECHARGE_VALID(x) ((uint32_t)(x) <= RTC_TAMPER_PRECHARGE_8)
#define RTC_OUTPUT_VALID(x) (((x) == RTC_OUTPUT_OFF) || ((x) == RTC_OUTPUT_ALARM_A) || \
                             ((x) == RTC_OUTPUT_WAKEUP))
#define RTC_CALIBRATION_PERIOD_VALID(x) ((uint32_t)(x) <= RTC_CALIBRATION_8S)
#define RTC_CALIBRATION_OUTPUT_VALID(x) ((uint32_t)(x) <= RTC_CALIBRATION_OUTPUT_1HZ)
#define RTC_CALIBRATION_PULSES_VALID(x) ((x) <= RTC_CALR_CALM_MASK)
#define RTC_IT_FLAGS_VALID(x) (((x) != 0U) && (((x) & ~(RTC_IT_ALRA | RTC_IT_WUT | \
                                                        RTC_IT_TS | RTC_IT_TAMPER)) == 0U))

/**
 * @brief Restore RTC calendar, alarm, wake-up and calibration defaults without resetting backup registers.
 * @note Enable backup-domain writes and the RTC clock before calling.
 */
mh_status_t rtc_deinit(void);

/** @brief Read back the configured Alarm A time, matching mask and date or weekday. */
void rtc_alarm_get(rtc_alarm_cfg_t *alarm);

/** @brief Read the wake-up timer reload value. */
uint16_t rtc_wakeup_counter_get(void);

/** @brief Read the current synchronous prescaler count and release the shadow-register lock. */
uint16_t rtc_subsecond_get(void);

/** @brief Read the Alarm A subsecond compare value. */
uint16_t rtc_alarm_subsecond_get(void);

/**
 * @brief Set the Alarm A subsecond compare value and the number of matched low bits.
 * @return MH_ERR_BUSY while Alarm A is enabled or its update window is closed.
 */
mh_status_t rtc_alarm_subsecond_config(uint16_t subsecond, uint8_t compare_bits);

/** @brief Check if any selected RTC interrupt is enabled and pending. */
bool rtc_it_flag_get(rtc_it_mask_t interrupts);

/** @brief Configure the timestamp input edge and enable or disable timestamp capture. */
void rtc_timestamp_config(rtc_edge_t edge, bool enable);

/** @brief Read the latched timestamp. Clear TSF after consuming the result. */
void rtc_timestamp_get(rtc_timestamp_t *timestamp);

/** @brief Read the latched timestamp subsecond counter. */
uint16_t rtc_timestamp_subsecond_get(void);

/** @brief Enable or disable the selected tamper inputs. An active tamper event may clear backup registers. */
void rtc_tamper_enable_set(rtc_tamper_mask_t inputs, bool enable);

/** @brief Select rising/falling edge without filtering, or active low/high level with filtering. */
void rtc_tamper_trigger_set(rtc_tamper_mask_t inputs, bool falling_or_high);

/** @brief Configure the common tamper filter, sample divider, precharge time and pull-up. */
void rtc_tamper_sampling_config(rtc_tamper_filter_t filter, rtc_tamper_sample_t sample,
                                rtc_tamper_precharge_t precharge, bool pullup);

/** @brief Enable or disable timestamp capture from tamper events. */
void rtc_tamper_timestamp_set(bool enable);

/** @brief Set or clear the daylight saving store flag and request a one-hour adjustment. */
void rtc_daylight_saving_adjust(bool add_hour, bool store);

/** @brief Read the daylight saving store flag. */
bool rtc_daylight_saving_stored_get(void);

/** @brief Select the RTC output source, active polarity and output driver. */
void rtc_output_config(rtc_output_t source, bool active_low, bool push_pull);

/** @brief Configure the RTC calibration clock output when no alarm or wake-up output is selected. */
void rtc_calibration_output_config(rtc_calibration_output_t frequency, bool enable);

/**
 * @brief Set the calibration window and the number of suppressed pulses.
 * @note An 8-second window requires a multiple of four pulses. A 16-second window requires an even pulse count.
 */
mh_status_t rtc_smooth_calibration_config(rtc_calibration_period_t period, bool add_pulses,
                                          uint16_t masked_pulses);

/** @brief Request a calendar correction using the RTC shift register. */
mh_status_t rtc_shift(bool add_second, uint16_t subtract_subseconds);

/** @brief Enable or disable reference clock detection using initialization mode. */
mh_status_t rtc_reference_clock_set(bool enable);

/** @brief Enable or disable shadow-register bypass and synchronize when returning to shadow mode. */
mh_status_t rtc_shadow_bypass_set(bool enable);

/**
 * @brief  Populate an rtc_time_t structure with default values (00:00:00, AM).
 * @param  time  Pointer to time structure.
 */
void rtc_time_default(rtc_time_t *time);

/**
 * @brief  Populate an rtc_date_t structure with default values (Monday, Jan 1, 2000).
 * @param  date  Pointer to date structure.
 */
void rtc_date_default(rtc_date_t *date);

/**
 * @brief  Populate an rtc_alarm_cfg_t structure with default values.
 * @param  alarm  Pointer to alarm configuration structure.
 */
void rtc_alarm_cfg_default(rtc_alarm_cfg_t *alarm);

/**
 * @brief  Clear pending status flags corresponding to the specified RTC interrupts.
 * @param  it_flags  Bitmask of RTC_IT_* interrupts to clear.
 */
void rtc_it_flag_clear(rtc_it_mask_t it_flags);

/**
 * @brief  Select the wakeup timer clock source independently (requires wakeup disabled).
 * @param  clk_src  Wakeup timer clock source (rtc_wut_clk_t).
 */
void rtc_wakeup_clock_set(rtc_wut_clk_t clk_src);

/**
 * @brief  Set the 16-bit wakeup timer auto-reload value independently (requires wakeup disabled).
 * @param  counter  16-bit wakeup auto-reload value.
 */
void rtc_wakeup_counter_set(uint16_t counter);

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_RTC_H */
