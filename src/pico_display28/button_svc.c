/** @file
 *  @brief Button Service sample
 */

/*
 * Copyright (c) 2019 Marcio Montenegro <mtuxpe@gmail.com>
 * Copyright (c) 2025 Dmitriy Korovkin <dnkorovkin@gmail.com>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "button_svc.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>

LOG_MODULE_REGISTER(button_svc);


static const struct gpio_dt_spec button[] = {
        GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios),
        GPIO_DT_SPEC_GET(DT_ALIAS(sw1), gpios),
        GPIO_DT_SPEC_GET(DT_ALIAS(sw2), gpios),
        GPIO_DT_SPEC_GET(DT_ALIAS(sw3), gpios)
};

#define N_BUTTONS (sizeof(button) / sizeof(struct gpio_dt_spec))

static struct gpio_callback gpio_cb[N_BUTTONS];

int button_init(int btn_num, gpio_callback_handler_t handler)
{
        int ret;

        if (btn_num >= N_BUTTONS) {
                LOG_ERR("Error: button number %d exceeds number of buttons %d",
                        btn_num, N_BUTTONS);
                return -ENODEV;
        }

        if (!device_is_ready(button[btn_num].port)) {
                LOG_ERR("Error: button GPIO device %s is not ready",
                        button[btn_num].port->name);
                return -ENODEV;
        }

        ret = gpio_pin_configure_dt(&button[btn_num], GPIO_INPUT);
        if (ret != 0) {
                LOG_ERR("Error %d: can't configure button on GPIO %s pin %d",
                        ret, button[btn_num].port->name,
                        button[btn_num].pin);
                return ret;
        }

        gpio_init_callback(&gpio_cb[btn_num], handler,
                           BIT(button[btn_num].pin));
        gpio_add_callback(button[btn_num].port, &gpio_cb[btn_num]);
        ret = gpio_pin_interrupt_configure_dt(&button[btn_num],
                                              GPIO_INT_EDGE_TO_ACTIVE);
        if (ret != 0) {
                LOG_ERR("Error %d: can't configure button interrupt on "
                        "GPIO %s pin %d", ret, button[btn_num].port->name,
                        button[btn_num].pin);
                return ret;
        }
        return 0;
}
