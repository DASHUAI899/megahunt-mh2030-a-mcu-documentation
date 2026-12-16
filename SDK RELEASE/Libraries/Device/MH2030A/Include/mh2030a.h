/**
 * @file    mh2030a.h
 * @brief   Top-level CMSIS device header and common definitions for MH2030A series MCUs.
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

#ifndef MH2030A_H
#define MH2030A_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Cortex-M0 processor and core peripheral configuration */
#define __CM0_REV              0x0000U /*!< Core revision r0p0 */
#define __MPU_PRESENT          0U      /*!< MPU not present */
#define __NVIC_PRIO_BITS       2U      /*!< 2 priority bits */
#define __Vendor_SysTickConfig 0U      /*!< Standard CMSIS SysTick configuration */

/* Default oscillator frequencies (Hz) */
#ifndef HSE_VALUE
#define HSE_VALUE              (8000000UL)
#endif

#ifndef HSI_VALUE
#define HSI_VALUE              (8000000UL)
#endif

#ifndef HSI14_VALUE
#define HSI14_VALUE            (14000000UL)
#endif

#ifndef LSE_VALUE
#define LSE_VALUE              (32768UL)
#endif

#ifndef LSI_VALUE
#define LSI_VALUE              (40000UL)
#endif

/**
 * @brief MH2030A interrupt numbers.
 */
typedef enum IRQn {
    /* Cortex-M0 processor exceptions */
    NonMaskableInt_IRQn      = -14, /*!< Non-maskable interrupt */
    HardFault_IRQn           = -13, /*!< Hard fault */
    SVC_IRQn                 = -5,  /*!< Supervisor call */
    PendSV_IRQn              = -2,  /*!< Pendable service request */
    SysTick_IRQn             = -1,  /*!< System tick timer */

    /* MH2030A peripheral interrupts */
    WWDG_IRQn                = 0,   /*!< Window watchdog */
    PVD_VDDIO2_IRQn          = 1,   /*!< PVD through EXTI line */
    RTC_IRQn                 = 2,   /*!< RTC through EXTI line */
    FLASH_IRQn               = 3,   /*!< Flash global interrupt */
    RCC_CRS_IRQn             = 4,   /*!< RCC global interrupt */
    EXTI0_1_IRQn             = 5,   /*!< EXTI lines 0 and 1 */
    EXTI2_3_IRQn             = 6,   /*!< EXTI lines 2 and 3 */
    EXTI4_15_IRQn            = 7,   /*!< EXTI lines 4 to 15 */
    TSC_IRQn                 = 8,   /*!< Touch sensing controller */
    DMA1_Channel1_IRQn       = 9,   /*!< DMA1 channel 1 */
    DMA1_Channel2_3_IRQn     = 10,  /*!< DMA1 channels 2 and 3 */
    DMA1_Channel4_5_IRQn     = 11,  /*!< DMA1 channels 4 and 5 */
    ADC1_COMP_IRQn           = 12,  /*!< ADC1, COMP1 and COMP2 */
    TIM1_BRK_UP_TRG_COM_IRQn = 13,  /*!< TIM1 break, update, trigger and commutation */
    TIM1_CC_IRQn             = 14,  /*!< TIM1 capture compare */
    TIM2_IRQn                = 15,  /*!< TIM2 global */
    TIM3_IRQn                = 16,  /*!< TIM3 global */
    TIM6_DAC_IRQn            = 17,  /*!< TIM6 global */
    TIM7_IRQn                = 18,  /*!< TIM7 global */
    TIM14_IRQn               = 19,  /*!< TIM14 global */
    TIM15_IRQn               = 20,  /*!< TIM15 global */
    TIM16_IRQn               = 21,  /*!< TIM16 global */
    TIM17_IRQn               = 22,  /*!< TIM17 global */
    I2C1_IRQn                = 23,  /*!< I2C1 global */
    I2C2_IRQn                = 24,  /*!< I2C2 global */
    SPI1_IRQn                = 25,  /*!< SPI1 global */
    SPI2_IRQn                = 26,  /*!< SPI2 global */
    USART1_IRQn              = 27,  /*!< USART1 global */
    USART2_IRQn              = 28,  /*!< USART2 global */
    USART3_6_IRQn            = 29,  /*!< USART3..USART6 global */
    ALU_IRQn                 = 30   /*!< DIVSQRT / ALU global */
} IRQn_Type;

#include "core_cm0.h"
#include "system_mh2030a.h"

/**
 * @brief Common driver return status codes.
 */
typedef enum {
    MH_OK          = 0,  /*!< Operation succeeded */
    MH_ERR_PARAM   = -1, /*!< Invalid parameter */
    MH_ERR_TIMEOUT = -2, /*!< Hardware wait timeout */
    MH_ERR_BUSY    = -3, /*!< Peripheral busy */
    MH_ERR_HW      = -4  /*!< Hardware error */
} mh_status_t;

/* Bit, bitfield, and register access helpers */
#define MH_BIT(n)                     (1UL << (n))
#define MH_FIELD_PREP(mask, pos, val) ((((uint32_t)(val)) << (pos)) & (mask))
#define MH_FIELD_GET(mask, pos, reg)  ((((uint32_t)(reg)) & (mask)) >> (pos))
#define MH_REG_SET(reg, mask)         ((reg) |= (mask))
#define MH_REG_CLR(reg, mask)         ((reg) &= ~(mask))
#define MH_REG_MOD(reg, clr, set)     ((reg) = ((reg) & ~(clr)) | (set))
#define MH_REG_READ(reg)              ((reg))
#define MH_REG_WRITE(reg, val)        ((reg) = (val))

/* Optional runtime assertion */
#ifdef MH_USE_ASSERT
void mh_assert_failed(const char *file, uint32_t line);
#define MH_ASSERT(expr)            ((expr) ? (void)0 : mh_assert_failed(__FILE__, __LINE__))
#else
#define MH_ASSERT(expr)            ((void)0)
#endif

/* Memory base addresses */
#define FLASH_BASE                 (0x08000000UL)
#define SRAM_BASE                  (0x20000000UL)
#define PERIPH_BASE                (0x40000000UL)
#define OB_BASE                    (0x1FFFF800UL)

/* Peripheral bus base addresses */
#define APBPERIPH_BASE             (PERIPH_BASE)
#define AHBPERIPH_BASE             (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE            (PERIPH_BASE + 0x08000000UL)

/* APB1 peripheral base addresses */
#define TIM2_BASE                  (APBPERIPH_BASE + 0x00000000UL)
#define TIM3_BASE                  (APBPERIPH_BASE + 0x00000400UL)
#define TIM6_BASE                  (APBPERIPH_BASE + 0x00001000UL)
#define TIM7_BASE                  (APBPERIPH_BASE + 0x00001400UL)
#define TIM14_BASE                 (APBPERIPH_BASE + 0x00002000UL)
#define RTC_BASE                   (APBPERIPH_BASE + 0x00002800UL)
#define WWDG_BASE                  (APBPERIPH_BASE + 0x00002C00UL)
#define IWDG_BASE                  (APBPERIPH_BASE + 0x00003000UL)
#define SPI2_BASE                  (APBPERIPH_BASE + 0x00003800UL)
#define USART2_BASE                (APBPERIPH_BASE + 0x00004400UL)
#define USART3_BASE                (APBPERIPH_BASE + 0x00004800UL)
#define USART4_BASE                (APBPERIPH_BASE + 0x00004C00UL)
#define USART5_BASE                (APBPERIPH_BASE + 0x00005000UL)
#define I2C1_BASE                  (APBPERIPH_BASE + 0x00005400UL)
#define I2C2_BASE                  (APBPERIPH_BASE + 0x00005800UL)
#define PWR_BASE                   (APBPERIPH_BASE + 0x00007000UL)

/* APB2 peripheral base addresses */
#define SYSCFG_BASE                (APBPERIPH_BASE + 0x00010000UL)
#define COMP_BASE                  (APBPERIPH_BASE + 0x0001001CUL)
#define OPA1_BASE                  (APBPERIPH_BASE + 0x00010024UL)
#define OPA2_BASE                  (APBPERIPH_BASE + 0x00010028UL)
#define OPA3_BASE                  (APBPERIPH_BASE + 0x0001002CUL)
#define EXTI_BASE                  (APBPERIPH_BASE + 0x00010400UL)
#define USART6_BASE                (APBPERIPH_BASE + 0x00011400UL)
#define ADC1_BASE                  (APBPERIPH_BASE + 0x00012400UL)
#define ADC_COMMON_BASE            (APBPERIPH_BASE + 0x00012708UL)
#define TIM1_BASE                  (APBPERIPH_BASE + 0x00012C00UL)
#define SPI1_BASE                  (APBPERIPH_BASE + 0x00013000UL)
#define USART1_BASE                (APBPERIPH_BASE + 0x00013800UL)
#define TIM15_BASE                 (APBPERIPH_BASE + 0x00014000UL)
#define TIM16_BASE                 (APBPERIPH_BASE + 0x00014400UL)
#define TIM17_BASE                 (APBPERIPH_BASE + 0x00014800UL)
#define DBGMCU_BASE                (APBPERIPH_BASE + 0x00015800UL)

/* AHB1 peripheral base addresses */
#define DMA1_BASE                  (AHBPERIPH_BASE + 0x00000000UL)
#define DMA1_CH1_BASE              (DMA1_BASE + 0x00000008UL)
#define DMA1_CH2_BASE              (DMA1_BASE + 0x0000001CUL)
#define DMA1_CH3_BASE              (DMA1_BASE + 0x00000030UL)
#define DMA1_CH4_BASE              (DMA1_BASE + 0x00000044UL)
#define DMA1_CH5_BASE              (DMA1_BASE + 0x00000058UL)
#define RCC_BASE                   (AHBPERIPH_BASE + 0x00001000UL)
#define FLASH_REG_BASE             (AHBPERIPH_BASE + 0x00002000UL)
#define CRC_BASE                   (AHBPERIPH_BASE + 0x00003000UL)

/* AHB2 peripheral base addresses */
#define GPIOA_BASE                 (AHB2PERIPH_BASE + 0x00000000UL)
#define GPIOB_BASE                 (AHB2PERIPH_BASE + 0x00000400UL)
#define GPIOC_BASE                 (AHB2PERIPH_BASE + 0x00000800UL)
#define GPIOD_BASE                 (AHB2PERIPH_BASE + 0x00000C00UL)
#define GPIOF_BASE                 (AHB2PERIPH_BASE + 0x00001400UL)
#define DIVSQRT_BASE               (AHB2PERIPH_BASE + 0x00004000UL)

#include "mh2030a_reg.h"

#if defined(MH2030A_USE_STDPERIPH) || defined(USE_STDPERIPH_DRIVER)
#include "mh2030a_conf.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /* MH2030A_H */
