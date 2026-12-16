/**
 * @file    mh2030a_gpio.c
 * @brief   General-Purpose I/O (GPIO) driver implementation for MH2030A series MCUs.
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

#include "mh2030a_gpio.h"
#include "mh2030a_rcc.h"

#define GPIO_AFR_PIN_SHIFT    (3U)
#define GPIO_AFR_PIN_MASK     (0x7U)
#define GPIO_BSRR_RESET_SHIFT (16U)

void gpio_deinit(gpio_reg_t *gpio)
{
    rcc_ahb_periph_mask_t periph = 0UL;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (gpio == GPIOA) {
        periph = RCC_AHB_GPIOA;
    } else if (gpio == GPIOB) {
        periph = RCC_AHB_GPIOB;
    } else if (gpio == GPIOC) {
        periph = RCC_AHB_GPIOC;
    } else if (gpio == GPIOD) {
        periph = RCC_AHB_GPIOD;
    } else if (gpio == GPIOF) {
        periph = RCC_AHB_GPIOF;
    } else {
        return;
    }

    rcc_ahb_reset_enable(periph);
    rcc_ahb_reset_disable(periph);
}

void gpio_cfg_default(gpio_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->pins  = GPIO_PIN_ALL;
    cfg->mode  = GPIO_MODE_INPUT;
    cfg->otype = GPIO_OTYPE_PP;
    cfg->speed = GPIO_SPEED_LOW;
    cfg->pull  = GPIO_PULL_NONE;
}

void gpio_init(gpio_reg_t *gpio, const gpio_cfg_t *cfg)
{
    uint32_t pin;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(cfg != NULL);

    if ((gpio == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(GPIO_MODE_VALID(cfg->mode));
    MH_ASSERT(GPIO_OTYPE_VALID(cfg->otype));
    MH_ASSERT(GPIO_SPEED_VALID(cfg->speed));
    MH_ASSERT(GPIO_PULL_VALID(cfg->pull));

    for (pin = 0U; pin < GPIO_PIN_COUNT; pin++) {
        uint32_t shift;
        uint32_t mask;

        if ((cfg->pins & MH_BIT(pin)) == 0UL) {
            continue;
        }

        shift = pin * GPIO_FIELD_2BIT_WIDTH;
        mask  = GPIO_FIELD_2BIT_MASK << shift;

        if ((cfg->mode == GPIO_MODE_OUTPUT) || (cfg->mode == GPIO_MODE_AF)) {
            MH_REG_MOD(gpio->ospeedr, mask, MH_FIELD_PREP(mask, shift, cfg->speed));
            if (cfg->otype == GPIO_OTYPE_OD) {
                gpio->otyper |= (uint16_t)MH_BIT(pin);
            } else {
                gpio->otyper &= (uint16_t)(~MH_BIT(pin));
            }
        }

        MH_REG_MOD(gpio->moder, mask, MH_FIELD_PREP(mask, shift, cfg->mode));
        MH_REG_MOD(gpio->pupdr, mask, MH_FIELD_PREP(mask, shift, cfg->pull));
    }
}

void gpio_af_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_af_t af)
{
    uint32_t pin;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_AF_VALID(af));

    if (gpio == NULL) {
        return;
    }

    for (pin = 0U; pin < GPIO_PIN_COUNT; pin++) {
        if ((pins & MH_BIT(pin)) != 0UL) {
            uint32_t idx   = pin >> GPIO_AFR_PIN_SHIFT;
            uint32_t shift = (pin & GPIO_AFR_PIN_MASK) * GPIO_AF_FIELD_WIDTH;
            uint32_t mask  = GPIO_AF_FIELD_MASK << shift;
            MH_REG_MOD(gpio->afr[idx], mask, MH_FIELD_PREP(mask, shift, af));
        }
    }
}

void gpio_drive_strength_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_drive_t level)
{
    uint32_t pin;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_DRIVE_VALID(level));

    if (gpio == NULL) {
        return;
    }

    for (pin = 0U; pin < GPIO_PIN_COUNT; pin++) {
        if ((pins & MH_BIT(pin)) != 0UL) {
            uint32_t shift = pin * GPIO_FIELD_2BIT_WIDTH;
            uint32_t mask  = GPIO_FIELD_2BIT_MASK << shift;
            MH_REG_MOD(gpio->ds, mask, MH_FIELD_PREP(mask, shift, level));
        }
    }
}

void gpio_pin_lock(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t tmp;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (gpio == NULL) {
        return;
    }

    tmp        = GPIO_LCKR_LCKK_MASK | (pins & GPIO_PIN_ALL_MASK);
    gpio->lckr = tmp;
    gpio->lckr = pins & GPIO_PIN_ALL_MASK;
    gpio->lckr = tmp;
    tmp        = gpio->lckr;
    (void)tmp;
}

void gpio_pin_set(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->bsrr = pins & GPIO_PIN_ALL_MASK;
}

void gpio_pin_reset(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->brr = (uint16_t)(pins & GPIO_PIN_ALL_MASK);
}

void gpio_pin_toggle(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t odr;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    odr        = gpio->odr;
    gpio->bsrr = ((odr & pins) << GPIO_BSRR_RESET_SHIFT) | (~odr & (pins & GPIO_PIN_ALL_MASK));
}

void gpio_pin_write(gpio_reg_t *gpio, gpio_pin_mask_t pins, bool level)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (level) {
        gpio->bsrr = pins & GPIO_PIN_ALL_MASK;
    } else {
        gpio->brr = (uint16_t)(pins & GPIO_PIN_ALL_MASK);
    }
}

bool gpio_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (((uint32_t)gpio->idr & pin) != 0UL);
}

bool gpio_pin_output_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (((uint32_t)gpio->odr & pin) != 0UL);
}

uint16_t gpio_port_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return gpio->idr;
}

uint16_t gpio_port_output_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return gpio->odr;
}

void gpio_port_write(gpio_reg_t *gpio, uint16_t value)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->odr = value;
}
