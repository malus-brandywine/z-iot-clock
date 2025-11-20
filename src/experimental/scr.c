/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <lvgl.h>
#include "screen1.h"
#include "screen2.h"


static lv_obj_t * scr_pic [3];

static uint8_t counter = 1;

void scr_set(void)
{
    scr_pic[0] = lv_screen_active();
    scr_pic[1] = lv_obj_create(NULL);
    scr_pic[2] = lv_obj_create(NULL);

    lv_obj_t * icon1 = lv_image_create(scr_pic[1]);
    lv_image_set_src(icon1, &screen1);

    lv_timer_handler();
    
    lv_obj_t * icon2 = lv_image_create(scr_pic[2]);
    lv_image_set_src(icon2, &screen2);

    lv_timer_handler();

}

void scr_switch(void)
{

    lv_screen_load(scr_pic[counter]);
    if ( (++counter) == 3 )
        counter = 0;

    lv_timer_handler();
}

