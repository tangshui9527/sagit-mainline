#!/bin/sh
if [ "$1" = "wlan0" ] && [ "$2" = "up" ]; then
    /usr/sbin/iw dev wlan0 set power_save off
fi
