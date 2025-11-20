/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/logging/log.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/reboot.h>
#include "tick_timer.h"
#include "wifi_conn.h"

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE
#include "pico_display28/button_svc.h"
#include "pico_display28/led_picodisp.h"
#include "display_time.h"
#include "experimental/scr.h"
#endif

LOG_MODULE_REGISTER(z_iot_clock, LOG_LEVEL_DBG);

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE

static uint8_t ledset = 0;

static void Y_button_pressed(const struct device *gpio,
                         struct gpio_callback *cb, uint32_t pins)
{
    scr_switch();
}

static void X_button_reset(const struct device *gpio,
                         struct gpio_callback *cb, uint32_t pins)
{
        LOG_INF("Cold Reset");
        sys_reboot(SYS_REBOOT_COLD);
}

static void B_button_pressed(const struct device *gpio,
                         struct gpio_callback *cb, uint32_t pins)
{

    ledset++;
    ledset %= 8;
    shield_leds_all_off();

    if( ledset & 1 )
        led_on(leds, 0);
    if( ledset & 2 )
        led_on(leds, 1);
    if( ledset & 4 )
        led_on(leds, 2);
}

#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

int main(void)
{

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE

    if ( graph_display_init() != 0) {
        LOG_ERR("Display hasn't been initialized, aborting");
        return -1;
    }

    scr_set();

    if ( shield_leds_init() != 0) {
        LOG_ERR("Display leds not ready, aborting");
        return -1;
    }

    if ( button_init(3, Y_button_pressed ) != 0) {
            LOG_ERR("Y Button fault");
            return -1;
    }

    if ( button_init(2, X_button_reset ) != 0) {
            LOG_ERR("X Button fault");
            return -1;
    }

    if ( button_init(1, B_button_pressed ) != 0) {
            LOG_ERR("B Button fault");
            return -1;
    }

#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

    if ( wifi_init() != 0) {
        LOG_ERR("Network hasn't been initialized, aborting");
        return -1;
    }

    LOG_INF("Uptime %u s: \'Time Display\' Timer starts", k_uptime_seconds());
    k_timer_start(&display_timer,
                        K_SECONDS(CONFIG_DISPLAY_TIMER_FIRST_EXPIRE_SEC),
                        K_SECONDS(CONFIG_WALLCLOCK_TICK_SEC));

	return 0;
}

