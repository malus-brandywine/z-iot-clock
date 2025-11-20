/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define LED_PICODISP

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

#include "led_picodisp.h"

LOG_MODULE_REGISTER(shield_leds, LOG_LEVEL_DBG);


const struct gpio_dt_spec led[] = {
        GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios),
        GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios),
        GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios)
};


int shield_led_init(int led_num)
{
        int ret;

        ret = gpio_pin_configure_dt(&led[led_num], GPIO_OUTPUT);
        if (ret != 0) {
                LOG_ERR("Error %d: can't configure led on GPIO %s pin %d",
                        ret, led[led_num].port->name,
                        led[led_num].pin);
                return ret;
        }

        return 0;
}

int shield_leds_init(void)
{
    if (!device_is_ready(leds)) {
        return -1;
    }

    shield_led_init(0);
    shield_led_init(1);
    shield_led_init(2);

    return 0;
}

void shield_leds_all_on(void)
{
    for (int i = 0;  i < SHIELD_LEDS_NUM; i++)
        led_on(leds, i);
}

void shield_leds_all_off(void)
{
    for (int i = 0;  i < SHIELD_LEDS_NUM; i++)
        led_off(leds, i);
}

#undef LED_PICODISP

