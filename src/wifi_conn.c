/*
 * Copyright (c) 2025 Nataliya Korovkina
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define WIFI_CONN
#include <arpa/inet.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(project_wifi, LOG_LEVEL_DBG);

#define NET_EVENT_WIFI_MASK                                                                        \
	(NET_EVENT_WIFI_CONNECT_RESULT | NET_EVENT_WIFI_DISCONNECT_RESULT)


static struct net_if *iface;
static struct wifi_connect_req_params conn_config;
static void wifi_connect(void);
static void wifi_conn_work_handler(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(wifi_conn_work, wifi_conn_work_handler);

bool flag_no_wifi = true;

int wifi_init(void)
{

	if (!(iface = net_if_get_wifi_sta()) ) {
		LOG_INF("WiFi: network interface was not initialized");
		return -EIO;
	}

    if ( !net_if_is_up(iface))
    {
        LOG_INF("WiFi: connection is DOWN");
        flag_no_wifi = true;
    }
    else
    {
        LOG_INF("WiFi: connection is UP");
        flag_no_wifi = false;
    }

	return 0;
}


static void wifi_connect(void)
{
    int res = 0;

	conn_config.ssid = (const uint8_t *)CONFIG_WIFI_CREDENTIALS_STATIC_SSID;
	conn_config.ssid_length = sizeof(CONFIG_WIFI_CREDENTIALS_STATIC_SSID) - 1;
	conn_config.psk = (const uint8_t *)CONFIG_WIFI_CREDENTIALS_STATIC_PASSWORD;
	conn_config.psk_length = sizeof(CONFIG_WIFI_CREDENTIALS_STATIC_PASSWORD) - 1;
	conn_config.security = WIFI_SECURITY_TYPE_PSK;
	conn_config.channel = WIFI_CHANNEL_ANY;
	conn_config.band = WIFI_FREQ_BAND_2_4_GHZ;

	LOG_INF("WiFi: Connecting to SSID: %s", conn_config.ssid);

	res = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface, &conn_config,
			   sizeof(struct wifi_connect_req_params));
	if (res) {
		LOG_ERR("WiFi: Unable to Connect to %s, reason (%d)", CONFIG_WIFI_CREDENTIALS_STATIC_SSID, res);
	    if (res == -EALREADY)
	    {
	        LOG_INF("WiFi: Already connected, disconnecting...");
	        res = net_mgmt(NET_REQUEST_WIFI_DISCONNECT, iface, &conn_config,
			    sizeof(struct wifi_connect_req_params));
		}
	}

    if (res < 0)
        k_work_reschedule(&wifi_conn_work, K_SECONDS(CONFIG_WIFI_CONN_TIMEOUT_SEC));

}

static void wifi_conn_work_handler(struct k_work *work)
{
	ARG_UNUSED(work);
	wifi_connect();
}


/* Handling WiFi events */
static void wifi_event_handler(struct net_mgmt_event_callback *cb, uint64_t mgmt_event,
			       struct net_if *iface)
{
	switch (mgmt_event) {

	case NET_EVENT_WIFI_CONNECT_RESULT:
	{
        if ( net_if_is_up(iface))
        {
            k_work_cancel_delayable(&wifi_conn_work);
            LOG_INF("WiFi: Connected to SSID; attempts to connect stopped");
            flag_no_wifi = false;
        }
        else
        {
	        flag_no_wifi = true;
            k_work_reschedule(&wifi_conn_work, K_SECONDS(CONFIG_WIFI_CONN_TIMEOUT_SEC));
        }
	}
		break;

	case NET_EVENT_WIFI_DISCONNECT_RESULT:

	    flag_no_wifi = true;
        k_work_reschedule(&wifi_conn_work, K_SECONDS(CONFIG_WIFI_CONN_TIMEOUT_SEC));
		break;

	default:
		break;
	}
}

/* WiFi connection callback */
static struct net_mgmt_event_callback net_mgmt_cb;

static int ziotclock_net_events(void)
{

	net_mgmt_init_event_callback(&net_mgmt_cb, wifi_event_handler, NET_EVENT_WIFI_MASK);
	net_mgmt_add_event_callback(&net_mgmt_cb);

	return 0;
}

#define NETWORK_EVENTS_PRIORITY 0
SYS_INIT(ziotclock_net_events, APPLICATION, NETWORK_EVENTS_PRIORITY);

static int ziotclock_wifi_connect(void)
{
struct net_if *iface;

    if (!(iface = net_if_get_wifi_sta()) ) {
		LOG_INF("WiFi Auto connection: network interface was not initialized");
    }

    int ret = net_mgmt(NET_REQUEST_WIFI_CONNECT_STORED, iface,
                                   NULL, 0);
    if (ret) {
        NET_ERR("WiFi Auto connection: unable to Connect to (%s)", CONFIG_WIFI_CREDENTIALS_STATIC_SSID);
        return -ENETDOWN;
    }

    return 0;
}
/* This init task should run after net_init() ! */
#define WIFI_AUTO_CONNECT_PRIORITY  95
SYS_INIT(ziotclock_wifi_connect, POST_KERNEL, WIFI_AUTO_CONNECT_PRIORITY);

#undef WIFI_CONN

