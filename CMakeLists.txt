# SPDX-License-Identifier: Apache-2.0

option(DISPLAY_TIME_TO_CONSOLE "Display Time to Console" OFF)

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(z-iot-clock)

FILE(GLOB app_sources src/*.c)
FILE(GLOB utz_sources src/utz/*.c)

target_sources(app PRIVATE ${app_sources})
target_sources(app PRIVATE ${utz_sources})

if (NOT DISPLAY_TIME_TO_CONSOLE)

FILE(GLOB experimental src/experimental/*.c)
FILE(GLOB pico_display28 src/pico_display28/*.c)

target_sources(app PRIVATE ${experimental})
target_sources(app PRIVATE ${pico_display28})
else()
message("DISPLAY_TIME_TO_CONSOLE is ON")
endif()
