/** @file
 *  @brief Button Service
 */

/*
 * Copyright (c) 2019 Marcio Montenegro <mtuxpe@gmail.com>
 * Copyright (c) 2025 Dmitriy Korovkin <dnkorovkin@gmail.com>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _BUTTON_SVC_H_
#define _BUTTON_SVC_H_

#include <zephyr/drivers/gpio.h>

#ifdef __cplusplus
extern "C" {
#endif

extern int button_init(int btn_num, gpio_callback_handler_t handler);

#ifdef __cplusplus
}
#endif

#endif
