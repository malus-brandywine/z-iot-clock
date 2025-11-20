
# Non-display CONFIG parameters

With the default configuration, the project outputs
timestamps to Pimoromi Pico Display 2.8 and
uses LVGL library for it.

To remove usage of the Display and the library do the following:

1) In build script remove the line 
`-DSHIELD=pimoroni_pico_display28`

and add the line:
`-DDISPLAY_TIME_TO_CONSOLE=ON` after double dash


2) In prj.conf file:

Comment the following options:
```
#CONFIG_GPIO=y
#CONFIG_LVGL=y
```
and add:
```
CONFIG_DISPLAY_TIME_TO_CONSOLE=y
```

