
# z-iot-clock

(v 1.0 November 2025)

## 1 Overview

### 1.1 User functionality

`z-iot-clock` is a Zephyr application that shows current time and date,
it runs on RPi Pico2 W board with Pimoroni Pico Display 2.8. `z-iot-clock`
reconnects to WiFi access point and syncs wallclock time with
reference time at SNTP server.

The application uses colour code of "Time & Date" text to indicate
the node status. There are three colours assigned to the states:
"Peach" is for 'normal operation', 
"Light Blue" is for 'the recent SNTP sync failed', and "Raspberry" is for
'the node was disconnected from a network'.

There's an option to hide clockface when necessary. Button Y (Bottom Right)
on the display switches a logical screen with the clockface to preloaded
pictures and back. Button B (Bottom Left) allows to try RGB led - it makes
the led to switch between 8 colours.

Button X (Top Right) resets the device.

### 1.2 Admin features

* The application enables shell interface for the console. In the default
application configuration, the following shells are available:
WiFi shell, net shell, kernel shell, device shell, devmem shell, LVGL shell.

* The project configures Zephyr to enable the UART console over
USB Serial. 

* The application receives IP address for the node and DNS servers' IPs
using a DHCPv4 service available in a WiFi network.

## 2 Configurations

There are two configurations of the application: the **default** one
uses Pico Display to show time and date, the **non-display** one doesn't
initializes Display and outputs time and date to the console.

## 3 Building the project

### 3.1 Patching

Before building the project, you have to apply some patches to Zephyr code
(see directory `patches`). Two patches add Pimoroni Pico Display 2.8 support;
`Add-SNTP-sync-status-flag.patch` makes a commit that's meaningful only
for this project. You can use script `apply_patches.sh` to apply all of them;
the script requires a path to Zephyr tree as a parameter.

#### 3.1.1 Credits

Support of Pimoroni Pico Display 2.8 in Zephyr was developed by
Dmitriy Korovkin. His work is based on the code for Waveshare 1.14 inch LCD
Display Module for Raspberry Pi Pico created by TOKITA Hiroshi.

As of now (Nov 18, 2025), the patch
`0004-shields-displays-pimoroni-Added-Pimoroni-Pico-Displa.patch`
hasn't been added to Zephyr.

### 3.2 Configuring

Customer-specific Zephyr configuration options are placed in config file
`prj-private.conf`. All the config parameters listed there are mandatory
and don't have default values.

They include:
```
CONFIG_WIFI_CREDENTIALS_STATIC_SSID="<ssid_name>"
CONFIG_WIFI_CREDENTIALS_STATIC_PASSWORD="<WPA PSK, generated with 'wpa_passphrase' utility>"
CONFIG_NET_CONFIG_SNTP_INIT_SERVER="<preferred SNTP server>"
CONFIG_NET_HOSTNAME="<preferred hostname>"
CONFIG_TIMEZONE_NAME="<your timezone name>"
# the list of timezones is in file utz/zones.c, array 'zone_names'. Example: 'New York'

```

The application uses static WiFi credentials that should be available
at compilation time. See more about use of WiFi credentials in
"Running the Application".

### 3.3 Building and flashing

The project provides build script `build-zi-clock.sh`. File `Non-display-config.md`
has a list of changes that have to be made to choose non-display configuration.

You will find flashing options in documentation on Pico Family by Raspberry Pi Ltd
and on the Zephyr page for RPi Pico2 W.

## 4 Running the Application

If your board is plugged in a host computer with micro-USB cable,
you see the following messages in the console: timestamps every clock tick,
results of periodic SNTP syncs and reconnecitons to a WiFi network.

You can run `wifi disconnect` shell command to see reconnection at work.

For automatic reconnection, the application uses the static credentials.
However, when you have an access to the console, you can manually
connect the node to another network. To do so, set the network reconnection time
`CONFIG_WIFI_CONN_TIMEOUT_SEC` to longer period (default duration is 10s).

In shell, run 
```
wifi disconnect
```
and then reconnect to the other network using:
```
wifi connect -s "<new ssid>" -k 1 -p "<new WPA PSK>"
```
If the connection was successful, all done. In the current version, if the
connection attempt fails, then auto connection routine catches the static
credentials. Also, auto connection can't be switched off.

In the current version, in the console output, timestamp messages interlace
with the output of shell commands and can't be switched on/off.

