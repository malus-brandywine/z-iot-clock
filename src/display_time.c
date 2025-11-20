/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DISPLAY_TIME

#include <zephyr/logging/log.h>
#include "display_time.h"

#ifndef CONFIG_DISPLAY_TIME_TO_CONSOLE
#include <lvgl.h>
#include <lvgl_input_device.h>
#include <stdio.h>
#include <string.h>
#include "utz/utz.h"
#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

LOG_MODULE_REGISTER(display_time);

#ifdef CONFIG_DISPLAY_TIME_TO_CONSOLE
void display_wallclock(struct tm * sntp_tm,  bool flag_no_wifi, bool flag_no_sntp)
{
        LOG_INF("###   Wallclock Date-Time: %d-%02d-%02d   %02d:%02d:%02d",
            sntp_tm->tm_year + 1900,
            sntp_tm->tm_mon + 1,
            sntp_tm->tm_mday,
            sntp_tm->tm_hour,
            sntp_tm->tm_min,
            sntp_tm->tm_sec);
}

#else /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

#define COLOR_PEACH 0xff8f76
#define COLOR_LIGHT_BLUE    0x85e0ef
#define COLOR_RASPBERRY 0xee5b81

#define NORMAL_OP_COLOR COLOR_PEACH /* Normal operation */
#define NO_SNTP_COLOR   COLOR_LIGHT_BLUE    /* Missed SNTP synchronization */
#define NO_NETWORK_COLOR    COLOR_RASPBERRY /* No network connection */
#define INIT_COLOR  0xffffff

static const struct device *display_dev;
static lv_style_t style_regular_font;
static lv_style_t style_large_font;

static lv_obj_t* date_label;
static lv_obj_t* wday_label;
static lv_obj_t* time_label;
static lv_obj_t* sec_label;

int graph_display_init(void)
{

    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		LOG_ERR("Device not ready, aborting test");
		return -1;
	}

   lv_obj_set_style_bg_color(lv_screen_active(),
                                  lv_color_hex(0x0),
                                  LV_PART_MAIN);

    lv_style_init(&style_regular_font);
    lv_style_set_text_font(&style_regular_font, &lv_font_montserrat_24);
    lv_style_set_text_color(&style_regular_font, lv_color_hex(INIT_COLOR));
    lv_style_set_text_align(&style_regular_font, LV_TEXT_ALIGN_CENTER);

    lv_style_init(&style_large_font);
    lv_style_set_text_font(&style_large_font, &lv_font_montserrat_48);
     lv_style_set_text_color(&style_large_font, lv_color_hex(INIT_COLOR));
    lv_style_set_text_align(&style_large_font, LV_TEXT_ALIGN_CENTER);

    wday_label = lv_label_create(lv_screen_active());
    lv_obj_add_style(wday_label, &style_regular_font, 0);
    lv_label_set_text(wday_label, "Weekday");
    lv_obj_align(wday_label, LV_ALIGN_CENTER, 0, 27);

    date_label = lv_label_create(lv_screen_active());
    lv_obj_add_style(date_label, &style_regular_font, 0);
    lv_obj_align(date_label, LV_ALIGN_CENTER, 0, 54);
    lv_label_set_text(date_label, "Date");

    time_label = lv_label_create(lv_screen_active());
    lv_obj_add_style(time_label, &style_large_font, 0);
    lv_obj_align(time_label, LV_ALIGN_CENTER, 0, -30);
    lv_label_set_text(time_label, "00:00");

    sec_label = lv_label_create(lv_screen_active());
    lv_obj_add_style(sec_label, &style_regular_font, 0);
    lv_label_set_text(sec_label, "00");
    lv_obj_align(sec_label, LV_ALIGN_CENTER, 90, -25);

    display_blanking_off(display_dev);
    display_set_brightness(display_dev, 250);

    lv_timer_handler();
    
    return 0;
}

void display_wallclock(struct tm * sntp_tm,  bool flag_no_wifi, bool flag_no_sntp)
{

    char msg_string[12];

    lv_color_t chosen_color = lv_color_hex(NORMAL_OP_COLOR);

    if ( flag_no_wifi )
        chosen_color = lv_color_hex(NO_NETWORK_COLOR);
    else if ( flag_no_sntp )
        chosen_color = lv_color_hex(NO_SNTP_COLOR);


    lv_style_set_text_color(&style_large_font, chosen_color);
    lv_style_set_text_color(&style_regular_font, chosen_color);

    sprintf(msg_string, "%s", day_of_week(sntp_tm->tm_wday));
    lv_label_set_text(wday_label, msg_string);
    lv_obj_refresh_style(wday_label, LV_PART_MAIN, LV_STYLE_PROP_ANY);

    sprintf(msg_string, "%02d-%02d-%04d", sntp_tm->tm_mon + 1, sntp_tm->tm_mday, sntp_tm->tm_year + 1900);
    lv_label_set_text(date_label, msg_string);
    lv_obj_refresh_style(date_label, LV_PART_MAIN, LV_STYLE_PROP_ANY);

    sprintf(msg_string, "%02d:%02d", sntp_tm->tm_hour, sntp_tm->tm_min);
    lv_label_set_text(time_label, msg_string);
    lv_obj_refresh_style(time_label, LV_PART_MAIN, LV_STYLE_PROP_ANY);

    sprintf(msg_string, "%02d", sntp_tm->tm_sec);
    lv_label_set_text(sec_label, msg_string);
    lv_obj_refresh_style(sec_label, LV_PART_MAIN, LV_STYLE_PROP_ANY);

    lv_timer_handler();

        LOG_INF("###   Wallclock Date-Time: %d-%02d-%02d   %02d:%02d:%02d",
            sntp_tm->tm_year + 1900,
            sntp_tm->tm_mon + 1,
            sntp_tm->tm_mday,
            sntp_tm->tm_hour,
            sntp_tm->tm_min,
            sntp_tm->tm_sec);

}

#endif /* CONFIG_DISPLAY_TIME_TO_CONSOLE */

#undef DISPLAY_TIME
