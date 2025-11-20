/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

#include <time.h>

#ifndef DISPLAY_TIME

void display_wallclock(struct tm * sntp_tm,  bool flag_no_wifi, bool flag_no_sntp);

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE

int graph_display_init(void);

#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

#endif
