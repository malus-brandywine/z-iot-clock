/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define TICK_TIMER

#include <zephyr/logging/log.h>
#include <zephyr/kernel.h>
#include <zephyr/net/socket.h>
#include <zephyr/net/socket_service.h>
#include <zephyr/net/sntp.h>
#include <arpa/inet.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/net_config.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
#include <zephyr/sys/time_units.h>
#include <unistd.h>

#include "display_time.h"
#include "wifi_conn.h"
#include "utz/utz.h"
#include "sntp_flag.h"

LOG_MODULE_REGISTER(tick_timer, LOG_LEVEL_DBG);

/*** "Display Time" timer ***/

void dtime_work_handler(struct k_work *work)
{
	int res;
    time_t wallclock_local;
    struct tm sntp_tm;

    int64_t tz_offset_sec;
    uzone_t active_zone;
    uoffset_t offset = {0};
    udatetime_t dt = {0};

    time_t now = time(NULL);
    localtime_r(&now, &sntp_tm);

#if 0
    LOG_INF("Wallclock Date-Time: %d-%02d-%02d   %02d:%02d:%02d\n",
        sntp_tm.tm_year + 1900,
        sntp_tm.tm_mon + 1,
        sntp_tm.tm_mday,
        sntp_tm.tm_hour,
        sntp_tm.tm_min,
        sntp_tm.tm_sec);
#endif

    get_zone_by_name(CONFIG_TIMEZONE_NAME, &active_zone);
    dt.date.year = sntp_tm.tm_year - 100;
    dt.date.month = sntp_tm.tm_mon + 1;
    dt.date.dayofmonth = sntp_tm.tm_mday;
    dt.time.hour = sntp_tm.tm_hour;
    dt.time.minute = sntp_tm.tm_min;
    dt.time.second = 0;

    get_current_offset(&active_zone, &dt, &offset);
    tz_offset_sec = offset.hours * 3600 + offset.minutes * 60;

    struct timeval tv;
    res = gettimeofday(&tv, NULL);
    wallclock_local = tv.tv_sec + tz_offset_sec;

    localtime_r(&wallclock_local, &sntp_tm);

    display_wallclock(&sntp_tm, flag_no_wifi, flag_no_sntp);

}

K_WORK_DEFINE(dtime_work, dtime_work_handler);

void display_timer_handler(struct k_timer *dummy)
{
    k_work_submit(&dtime_work);
}

K_TIMER_DEFINE(display_timer, display_timer_handler, NULL);

#undef TICK_TIMER

