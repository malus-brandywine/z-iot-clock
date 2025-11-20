#!/bin/sh

west build \
-p always \
-b rpi_pico2/rp2350a/m33/w \
--extra-conf  prj-private.conf \
-- \
-DSHIELD=pimoroni_pico_display28

#-DDISPLAY_TIME_TO_CONSOLE=ON
#-DSHIELD=pimoroni_pico_display28
