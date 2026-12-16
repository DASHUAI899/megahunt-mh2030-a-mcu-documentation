/**
 * @file    mh2030a_rtc.c
 * @brief   Real-Time Clock (RTC) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_rtc.h"

#define RTC_TIMEOUT               (0x00020000UL)
#define RTC_DEFAULT_ASYNCH_PREDIV (127U)
#define RTC_DEFAULT_SYNCH_PREDIV  (255U)
#define RTC_BCD_HIGH_NIBBLE_POS   (4U)
#define RTC_BCD_LOW_NIBBLE_MASK   (0x0FU)
#define RTC_BCD_RADIX             (10U)

static uint8_t bin_to_bcd(uint8_t val)
{
    return (uint8_t)(((val / RTC_BCD_RADIX) << RTC_BCD_HIGH_NIBBLE_POS) | (val % RTC_BCD_RADIX));
}

static uint8_t bcd_to_bin(uint8_t val)
{
    return (uint8_t)(((val >> RTC_BCD_HIGH_NIBBLE_POS) * RTC_BCD_RADIX) +
                     (val & RTC_BCD_LOW_NIBBLE_MASK));
}

void rtc_write_protect_disable(void)
{
    RTC->wpr = RTC_WPR_KEY1;
    RTC->wpr = RTC_WPR_KEY2;
}

void rtc_write_protect_enable(void)
{
    RTC->wpr = RTC_WPR_LOCK_KEY;
}

mh_status_t rtc_init_mode_enter(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    if ((RTC->isr & RTC_ISR_INITF_MASK) == 0UL) {
        RTC->isr = RTC_ISR_INIT_ENTER_VAL;
        while ((RTC->isr & RTC_ISR_INITF_MASK) == 0UL) {
            if (timeout == 0UL) {
                return MH_ERR_TIMEOUT;
            }
            timeout--;
        }
    }

    return MH_OK;
}

void rtc_init_mode_exit(void)
{
    RTC->isr &= ~RTC_ISR_INIT_MASK;
}

mh_status_t rtc_synchro_wait(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    RTC->isr &= RTC_ISR_RSF_CLEAR_MASK;
    while ((RTC->isr & RTC_ISR_RSF_MASK) == 0UL) {
        if (timeout == 0UL) {
            rtc_write_protect_enable();
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    rtc_write_protect_enable();

    return MH_OK;
}

void rtc_cfg_default(rtc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->hour_format   = RTC_HOUR_FMT_24;
    cfg->asynch_prediv = RTC_DEFAULT_ASYNCH_PREDIV;
    cfg->synch_prediv  = RTC_DEFAULT_SYNCH_PREDIV;
}

mh_status_t rtc_init(const rtc_cfg_t *cfg)
{
    mh_status_t status;

    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return MH_ERR_PARAM;
    }

    MH_ASSERT(RTC_HOUR_FMT_VALID(cfg->hour_format));

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        if (cfg->hour_format == RTC_HOUR_FMT_12) {
            RTC->cr |= RTC_CR_FMT_MASK;
        } else {
            RTC->cr &= ~RTC_CR_FMT_MASK;
        }
        RTC->prer =
            MH_FIELD_PREP(RTC_PRER_PREDIV_S_MASK, RTC_PRER_PREDIV_S_POS, cfg->synch_prediv) |
            MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS, cfg->asynch_prediv);
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();

    return status;
}

mh_status_t rtc_time_set(const rtc_time_t *time)
{
    mh_status_t status;
    uint32_t    tr;

    MH_ASSERT(time != NULL);

    if (time == NULL) {
        return MH_ERR_PARAM;
    }

    tr = MH_FIELD_PREP(RTC_TR_HU_MASK, RTC_TR_HU_POS, bin_to_bcd(time->hours)) |
         MH_FIELD_PREP(RTC_TR_MNU_MASK, RTC_TR_MNU_POS, bin_to_bcd(time->minutes)) |
         MH_FIELD_PREP(RTC_TR_SU_MASK, RTC_TR_SU_POS, bin_to_bcd(time->seconds)) |
         (time->pm ? RTC_TR_PM_MASK : 0UL);

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        RTC->tr = tr & RTC_TR_RESERVED_MASK;
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();

    if ((status == MH_OK) && ((RTC->cr & RTC_CR_BYPSHAD_MASK) == 0UL)) {
        status = rtc_synchro_wait();
    }

    return status;
}

void rtc_time_get(rtc_time_t *time)
{
    uint32_t tr;

    MH_ASSERT(time != NULL);

    if (time == NULL) {
        return;
    }

    tr            = RTC->tr & RTC_TR_RESERVED_MASK;
    time->hours   = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_HU_MASK, RTC_TR_HU_POS, tr));
    time->minutes = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_MNU_MASK, RTC_TR_MNU_POS, tr));
    time->seconds = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_SU_MASK, RTC_TR_SU_POS, tr));
    time->pm      = ((tr & RTC_TR_PM_MASK) != 0UL);
}

mh_status_t rtc_date_set(const rtc_date_t *date)
{
    mh_status_t status;
    uint32_t    dr;

    MH_ASSERT(date != NULL);

    if (date == NULL) {
        return MH_ERR_PARAM;
    }

    dr = MH_FIELD_PREP(RTC_DR_YU_MASK, RTC_DR_YU_POS, bin_to_bcd(date->year)) |
         MH_FIELD_PREP(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, date->weekday) |
         MH_FIELD_PREP(RTC_DR_MU_MASK, RTC_DR_MU_POS, bin_to_bcd(date->month)) |
         MH_FIELD_PREP(RTC_DR_DU_MASK, RTC_DR_DU_POS, bin_to_bcd(date->date));

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        RTC->dr = dr & RTC_DR_RESERVED_MASK;
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();

    if ((status == MH_OK) && ((RTC->cr & RTC_CR_BYPSHAD_MASK) == 0UL)) {
        status = rtc_synchro_wait();
    }

    return status;
}

void rtc_date_get(rtc_date_t *date)
{
    uint32_t dr;

    MH_ASSERT(date != NULL);

    if (date == NULL) {
        return;
    }

    dr            = RTC->dr & RTC_DR_RESERVED_MASK;
    date->year    = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_YU_MASK, RTC_DR_YU_POS, dr));
    date->weekday = (uint8_t)MH_FIELD_GET(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, dr);
    date->month   = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_MU_MASK, RTC_DR_MU_POS, dr));
    date->date    = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_DU_MASK, RTC_DR_DU_POS, dr));
}

void rtc_alarm_set(const rtc_alarm_cfg_t *alarm)
{
    uint32_t reg;

    MH_ASSERT(alarm != NULL);

    if (alarm == NULL) {
        return;
    }

    reg = MH_FIELD_PREP(RTC_ALRMAR_DU_MASK, RTC_ALRMAR_DU_POS, bin_to_bcd(alarm->date_weekday)) |
          (alarm->weekday_sel ? RTC_ALRMAR_WDSEL_MASK : 0UL) |
          MH_FIELD_PREP(RTC_TR_HU_MASK, RTC_TR_HU_POS, bin_to_bcd(alarm->time.hours)) |
          (alarm->time.pm ? RTC_TR_PM_MASK : 0UL) |
          MH_FIELD_PREP(RTC_TR_MNU_MASK, RTC_TR_MNU_POS, bin_to_bcd(alarm->time.minutes)) |
          MH_FIELD_PREP(RTC_TR_SU_MASK, RTC_TR_SU_POS, bin_to_bcd(alarm->time.seconds)) |
          (alarm->mask & RTC_ALARM_MASK_ALL);

    rtc_write_protect_disable();
    RTC->alrmar = reg;
    rtc_write_protect_enable();
}

mh_status_t rtc_alarm_enable(void)
{
    rtc_write_protect_disable();
    RTC->cr |= RTC_CR_ALRAE_MASK;
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_alarm_disable(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    RTC->cr &= ~RTC_CR_ALRAE_MASK;
    while ((RTC->isr & RTC_ISR_ALRAWF_MASK) == 0UL) {
        if (timeout == 0UL) {
            rtc_write_protect_enable();
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_wakeup_config(rtc_wut_clk_t clk_src, uint16_t counter)
{
    mh_status_t status;

    MH_ASSERT(RTC_WUT_CLK_VALID(clk_src));

    status = rtc_wakeup_disable();
    if (status != MH_OK) {
        return status;
    }

    rtc_write_protect_disable();
    MH_REG_MOD(RTC->cr, RTC_CR_WUCKSEL_MASK,
               MH_FIELD_PREP(RTC_CR_WUCKSEL_MASK, RTC_CR_WUCKSEL_POS, clk_src));
    RTC->wutr = (uint32_t)counter;
    rtc_write_protect_enable();

    return MH_OK;
}

void rtc_wakeup_enable(void)
{
    rtc_write_protect_disable();
    RTC->cr |= RTC_CR_WUTE_MASK;
    rtc_write_protect_enable();
}

mh_status_t rtc_wakeup_disable(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    RTC->cr &= ~RTC_CR_WUTE_MASK;
    while ((RTC->isr & RTC_ISR_WUTWF_MASK) == 0UL) {
        if (timeout == 0UL) {
            rtc_write_protect_enable();
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    rtc_write_protect_enable();
    return MH_OK;
}

void rtc_it_enable(rtc_it_mask_t it_mask)
{
    MH_ASSERT(RTC_IT_FLAGS_VALID(it_mask));

    rtc_write_protect_disable();
    RTC->cr |= (it_mask & ~RTC_IT_TAMPER);
    if ((it_mask & RTC_IT_TAMPER) != 0U) {
        RTC->tafcr |= RTC_TAFCR_TAMPIE_MASK;
    }
    rtc_write_protect_enable();
}

void rtc_it_disable(rtc_it_mask_t it_mask)
{
    MH_ASSERT(RTC_IT_FLAGS_VALID(it_mask));

    rtc_write_protect_disable();
    RTC->cr &= ~(it_mask & ~RTC_IT_TAMPER);
    if ((it_mask & RTC_IT_TAMPER) != 0U) {
        RTC->tafcr &= ~RTC_TAFCR_TAMPIE_MASK;
    }
    rtc_write_protect_enable();
}

bool rtc_flag_get(rtc_flag_mask_t flag)
{
    return ((RTC->isr & flag) != 0UL);
}

void rtc_flag_clear(rtc_flag_mask_t flags)
{
    RTC->isr = ((~((flags) | RTC_ISR_INIT_MASK)) | (RTC->isr & RTC_ISR_INIT_MASK));
}

void rtc_backup_write(uint8_t index, uint32_t value)
{
    MH_ASSERT(RTC_BKP_INDEX_VALID(index));

    if (index < RTC_BKP_COUNT) {
        RTC->bkpr[index] = value;
    }
}

uint32_t rtc_backup_read(uint8_t index)
{
    MH_ASSERT(RTC_BKP_INDEX_VALID(index));

    if (index < RTC_BKP_COUNT) {
        return RTC->bkpr[index];
    }
    return 0UL;
}

static void rtc_register_config(volatile uint32_t *reg, uint32_t mask, uint32_t value)
{
    rtc_write_protect_disable();
    MH_REG_MOD(*reg, mask, value);
    rtc_write_protect_enable();
}

static void rtc_decode_time(uint32_t value, rtc_time_t *time)
{
    time->hours = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_HU_MASK, RTC_TR_HU_POS, value));
    time->minutes = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_MNU_MASK, RTC_TR_MNU_POS, value));
    time->seconds = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_SU_MASK, RTC_TR_SU_POS, value));
    time->pm = (value & RTC_TR_PM_MASK) != 0U;
}


mh_status_t rtc_deinit(void)
{
    mh_status_t status;
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        RTC->tr = 0U;
        RTC->dr = RTC_DR_RESET_VALUE;
        RTC->cr = 0U;
        RTC->prer = MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS, RTC_DEFAULT_ASYNCH_PREDIV) |
                    RTC_DEFAULT_SYNCH_PREDIV;
        rtc_init_mode_exit();
        while ((RTC->isr & (RTC_ISR_ALRAWF_MASK | RTC_ISR_WUTWF_MASK | RTC_ISR_RECALPF_MASK)) !=
               (RTC_ISR_ALRAWF_MASK | RTC_ISR_WUTWF_MASK)) {
            if (timeout == 0U) {
                status = MH_ERR_TIMEOUT;
                break;
            }
            timeout--;
        }
        if (status == MH_OK) {
            RTC->alrmar = 0U;
            RTC->alrmassr = 0U;
            RTC->wutr = RTC_WUTR_WUT_MASK;
            RTC->calr = 0U;
            RTC->tafcr = 0U;
            rtc_flag_clear(RTC_FLAG_ALRAF | RTC_FLAG_WUTF | RTC_FLAG_TSF | RTC_FLAG_TSOVF |
                           RTC_FLAG_TAMPER1 | RTC_FLAG_TAMPER2 | RTC_FLAG_TAMPER3);
        }
    } else {
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();
    return (status == MH_OK) ? rtc_synchro_wait() : status;
}

void rtc_alarm_get(rtc_alarm_cfg_t *alarm)
{
    MH_ASSERT(alarm != NULL);
    if (alarm != NULL) {
        uint32_t value = RTC->alrmar;
        rtc_decode_time(value, &alarm->time);
        alarm->mask = value & RTC_ALARM_MASK_ALL;
        alarm->weekday_sel = (value & RTC_ALRMAR_WDSEL_MASK) != 0U;
        alarm->date_weekday = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_ALRMAR_DU_MASK, RTC_ALRMAR_DU_POS, value));
    }
}

uint16_t rtc_wakeup_counter_get(void)
{
    return (uint16_t)(RTC->wutr & RTC_WUTR_WUT_MASK);
}

uint16_t rtc_subsecond_get(void)
{
    uint16_t subsecond = (uint16_t)(RTC->ssr & RTC_SSR_SS_MASK);

    (void)RTC->dr;
    return subsecond;
}

uint16_t rtc_alarm_subsecond_get(void)
{
    return (uint16_t)(RTC->alrmassr & RTC_ALRMASSR_SS_MASK);
}

mh_status_t rtc_alarm_subsecond_config(uint16_t subsecond, uint8_t compare_bits)
{
    MH_ASSERT(RTC_SUBSECOND_VALID(subsecond));
    MH_ASSERT(RTC_ALARM_SUBSECOND_BITS_VALID(compare_bits));
    if (!RTC_SUBSECOND_VALID(subsecond) || !RTC_ALARM_SUBSECOND_BITS_VALID(compare_bits)) {
        return MH_ERR_PARAM;
    }
    if ((RTC->isr & RTC_ISR_ALRAWF_MASK) == 0U) {
        return MH_ERR_BUSY;
    }
    rtc_register_config(&RTC->alrmassr, RTC_ALRMASSR_SS_MASK | RTC_ALRMASSR_MASKSS_MASK,
                        subsecond | MH_FIELD_PREP(RTC_ALRMASSR_MASKSS_MASK, RTC_ALRMASSR_MASKSS_POS, compare_bits));
    return MH_OK;
}

bool rtc_it_flag_get(rtc_it_mask_t interrupts)
{
    MH_ASSERT(RTC_IT_FLAGS_VALID(interrupts));
    uint32_t control = RTC->cr & interrupts;
    uint32_t flags = RTC->isr;

    return ((flags & (control >> RTC_IT_PENDING_SHIFT)) != 0U) ||
           (((interrupts & RTC_IT_TAMPER) != 0U) && ((RTC->tafcr & RTC_TAFCR_TAMPIE_MASK) != 0U) &&
            ((flags & (RTC_FLAG_TAMPER1 | RTC_FLAG_TAMPER2 | RTC_FLAG_TAMPER3)) != 0U));
}

void rtc_timestamp_config(rtc_edge_t edge, bool enable)
{
    MH_ASSERT(RTC_EDGE_VALID(edge));
    rtc_write_protect_disable();
    RTC->cr &= ~RTC_CR_TSE_MASK;
    MH_REG_MOD(RTC->cr, RTC_CR_TSEDGE_MASK, edge == RTC_EDGE_FALLING ? RTC_CR_TSEDGE_MASK : 0U);
    if (enable) {
        RTC->cr |= RTC_CR_TSE_MASK;
    }
    rtc_write_protect_enable();
}

void rtc_timestamp_get(rtc_timestamp_t *timestamp)
{
    MH_ASSERT(timestamp != NULL);
    if (timestamp != NULL) {
        uint32_t date;
        uint32_t time;
        timestamp->subsecond = rtc_timestamp_subsecond_get();
        time = RTC->tstr;
        date = RTC->tsdr;
        rtc_decode_time(time, &timestamp->time);
        timestamp->weekday = (uint8_t)MH_FIELD_GET(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, date);
        timestamp->month = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_MU_MASK, RTC_DR_MU_POS, date));
        timestamp->day = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_DU_MASK, RTC_DR_DU_POS, date));
    }
}

uint16_t rtc_timestamp_subsecond_get(void)
{
    return (uint16_t)(RTC->tsssr & RTC_SSR_SS_MASK);
}

void rtc_tamper_enable_set(rtc_tamper_mask_t inputs, bool enable)
{
    MH_ASSERT(RTC_TAMPER_VALID(inputs));
    rtc_register_config(&RTC->tafcr, inputs, enable ? inputs : 0U);
}

void rtc_tamper_trigger_set(rtc_tamper_mask_t inputs, bool falling_or_high)
{
    MH_ASSERT(RTC_TAMPER_VALID(inputs));
    MH_ASSERT((RTC->tafcr & inputs) == 0U);
    uint32_t mask = inputs << RTC_TAFCR_TAMP_TRIGGER_SHIFT;

    rtc_register_config(&RTC->tafcr, mask, falling_or_high ? mask : 0U);
}

void rtc_tamper_sampling_config(rtc_tamper_filter_t filter, rtc_tamper_sample_t sample,
                                rtc_tamper_precharge_t precharge, bool pullup)
{
    MH_ASSERT(RTC_TAMPER_FILTER_VALID(filter));
    MH_ASSERT(RTC_TAMPER_SAMPLE_VALID(sample));
    MH_ASSERT(RTC_TAMPER_PRECHARGE_VALID(precharge));
    MH_ASSERT((RTC->tafcr & RTC_TAMPER_ALL) == 0U);
    rtc_register_config(&RTC->tafcr, RTC_TAFCR_TAMPFLT_MASK | RTC_TAFCR_TAMPFREQ_MASK |
                        RTC_TAFCR_TAMPPRCH_MASK | RTC_TAFCR_TAMPPUDIS_MASK,
                        MH_FIELD_PREP(RTC_TAFCR_TAMPFLT_MASK, RTC_TAFCR_TAMPFLT_POS, filter) |
                        MH_FIELD_PREP(RTC_TAFCR_TAMPFREQ_MASK, RTC_TAFCR_TAMPFREQ_POS, sample) |
                        MH_FIELD_PREP(RTC_TAFCR_TAMPPRCH_MASK, RTC_TAFCR_TAMPPRCH_POS, precharge) |
                        (pullup ? 0U : RTC_TAFCR_TAMPPUDIS_MASK));
}

void rtc_tamper_timestamp_set(bool enable)
{
    rtc_register_config(&RTC->tafcr, RTC_TAFCR_TAMPTS_MASK, enable ? RTC_TAFCR_TAMPTS_MASK : 0U);
}

void rtc_daylight_saving_adjust(bool add_hour, bool store)
{
    rtc_register_config(&RTC->cr, RTC_CR_ADD1H_MASK | RTC_CR_SUB1H_MASK | RTC_CR_BKP_MASK,
                        (add_hour ? RTC_CR_ADD1H_MASK : RTC_CR_SUB1H_MASK) |
                        (store ? RTC_CR_BKP_MASK : 0U));
}

bool rtc_daylight_saving_stored_get(void)
{
    return (RTC->cr & RTC_CR_BKP_MASK) != 0U;
}

void rtc_output_config(rtc_output_t source, bool active_low, bool push_pull)
{
    MH_ASSERT(RTC_OUTPUT_VALID(source));
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->tafcr, RTC_TAFCR_ALARMOUTTYPE_MASK, push_pull ? RTC_TAFCR_ALARMOUTTYPE_MASK : 0U);
    MH_REG_MOD(RTC->cr, RTC_CR_OSEL_MASK | RTC_CR_POL_MASK | RTC_CR_COE_MASK,
               MH_FIELD_PREP(RTC_CR_OSEL_MASK, RTC_CR_OSEL_POS, source) |
               (active_low ? RTC_CR_POL_MASK : 0U));
    rtc_write_protect_enable();
}

void rtc_calibration_output_config(rtc_calibration_output_t frequency, bool enable)
{
    MH_ASSERT(RTC_CALIBRATION_OUTPUT_VALID(frequency));
    MH_ASSERT(!enable || ((RTC->cr & RTC_CR_OSEL_MASK) == 0U));
    rtc_register_config(&RTC->cr, RTC_CR_COSEL_MASK | RTC_CR_COE_MASK,
                        (frequency == RTC_CALIBRATION_OUTPUT_1HZ ? RTC_CR_COSEL_MASK : 0U) |
                        (enable ? RTC_CR_COE_MASK : 0U));
}

mh_status_t rtc_smooth_calibration_config(rtc_calibration_period_t period, bool add_pulses,
                                          uint16_t masked_pulses)
{
    MH_ASSERT(RTC_CALIBRATION_PERIOD_VALID(period));
    MH_ASSERT(RTC_CALIBRATION_PULSES_VALID(masked_pulses));
    uint32_t window;

    if (!RTC_CALIBRATION_PERIOD_VALID(period) || !RTC_CALIBRATION_PULSES_VALID(masked_pulses) ||
        ((period == RTC_CALIBRATION_8S) && ((masked_pulses & 3U) != 0U)) ||
        ((period == RTC_CALIBRATION_16S) && ((masked_pulses & 1U) != 0U))) {
        return MH_ERR_PARAM;
    }
    if ((RTC->isr & RTC_ISR_RECALPF_MASK) != 0U) {
        return MH_ERR_BUSY;
    }
    window = period == RTC_CALIBRATION_8S ? RTC_CALR_CALW8_MASK : 0U;
    if (period == RTC_CALIBRATION_16S) {
        window = RTC_CALR_CALW16_MASK;
    }
    rtc_write_protect_disable();
    RTC->calr = window | (add_pulses ? RTC_CALR_CALP_MASK : 0U) | masked_pulses;
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_shift(bool add_second, uint16_t subtract_subseconds)
{
    MH_ASSERT(subtract_subseconds <= RTC_SHIFTR_SUBFS_MASK);
    if ((subtract_subseconds > RTC_SHIFTR_SUBFS_MASK) || ((RTC->cr & RTC_CR_REFCKON_MASK) != 0U)) {
        return MH_ERR_PARAM;
    }
    if ((RTC->isr & RTC_ISR_SHPF_MASK) != 0U) {
        return MH_ERR_BUSY;
    }
    rtc_write_protect_disable();
    RTC->shiftr = (add_second ? RTC_SHIFTR_ADD1S_MASK : 0U) | subtract_subseconds;
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_reference_clock_set(bool enable)
{
    mh_status_t status;

    if (enable && ((RTC->prer & (RTC_PRER_PREDIV_S_MASK | RTC_PRER_PREDIV_A_MASK)) !=
                   (MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS, RTC_DEFAULT_ASYNCH_PREDIV) |
                    RTC_DEFAULT_SYNCH_PREDIV))) {
        return MH_ERR_PARAM;
    }
    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        MH_REG_MOD(RTC->cr, RTC_CR_REFCKON_MASK, enable ? RTC_CR_REFCKON_MASK : 0U);
    }
    rtc_init_mode_exit();
    rtc_write_protect_enable();
    if ((status == MH_OK) && ((RTC->cr & RTC_CR_BYPSHAD_MASK) == 0U)) {
        status = rtc_synchro_wait();
    }
    return status;
}

mh_status_t rtc_shadow_bypass_set(bool enable)
{
    rtc_register_config(&RTC->cr, RTC_CR_BYPSHAD_MASK, enable ? RTC_CR_BYPSHAD_MASK : 0U);
    return enable ? MH_OK : rtc_synchro_wait();
}

void rtc_time_default(rtc_time_t *time)
{
    MH_ASSERT(time != NULL);
    if (time == NULL) {
        return;
    }

    time->hours   = 0U;
    time->minutes = 0U;
    time->seconds = 0U;
    time->pm      = false;
}

void rtc_date_default(rtc_date_t *date)
{
    MH_ASSERT(date != NULL);
    if (date == NULL) {
        return;
    }

    date->weekday = 1U;
    date->month   = 1U;
    date->date    = 1U;
    date->year    = 0U;
}

void rtc_alarm_cfg_default(rtc_alarm_cfg_t *alarm)
{
    MH_ASSERT(alarm != NULL);
    if (alarm == NULL) {
        return;
    }

    rtc_time_default(&alarm->time);
    alarm->mask         = RTC_ALARM_MASK_NONE;
    alarm->weekday_sel  = false;
    alarm->date_weekday = 1U;
}

void rtc_it_flag_clear(rtc_it_mask_t it_flags)
{
    rtc_flag_mask_t flags = 0UL;

    if ((it_flags & RTC_IT_ALRA) != 0UL) {
        flags |= RTC_FLAG_ALRAF;
    }
    if ((it_flags & RTC_IT_WUT) != 0UL) {
        flags |= RTC_FLAG_WUTF;
    }
    if ((it_flags & RTC_IT_TS) != 0UL) {
        flags |= RTC_FLAG_TSF;
    }
    if ((it_flags & RTC_IT_TAMPER) != 0UL) {
        flags |= (RTC_FLAG_TAMPER1 | RTC_FLAG_TAMPER2 | RTC_FLAG_TAMPER3);
    }

    if (flags != 0UL) {
        rtc_flag_clear(flags);
    }
}

void rtc_wakeup_clock_set(rtc_wut_clk_t clk_src)
{
    MH_ASSERT(RTC_WUT_CLK_VALID(clk_src));
    rtc_register_config(&RTC->cr, RTC_CR_WUCKSEL_MASK,
                        MH_FIELD_PREP(RTC_CR_WUCKSEL_MASK, RTC_CR_WUCKSEL_POS, clk_src));
}

void rtc_wakeup_counter_set(uint16_t counter)
{
    rtc_write_protect_disable();
    RTC->wutr = (uint32_t)counter;
    rtc_write_protect_enable();
}
