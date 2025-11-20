/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <zephyr/drivers/led.h>
#include <zephyr/drivers/gpio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SHIELD_LEDS_NUM 3

#ifdef LED_PICODISP
#define LED_NODE_ID DT_NODELABEL(shield_leds)
const struct device *const leds = DEVICE_DT_GET(LED_NODE_ID);
#else
extern const struct device *const leds;
int shield_leds_init(void);
void shield_leds_all_on(void);
void shield_leds_all_off(void);
#endif /* LED_PICODISP */

#ifdef __cplusplus
}
#endif

