#!/bin/sh
# Mi 6: one short vibrate pulse when wlan0 is actually online,
# so you can tell Wi-Fi connected without looking at the screen.
if [ "$1" = "wlan0" ] && [ "$2" = "up" ]; then
    /usr/local/bin/mi6-vibrate 120 >/dev/null 2>&1 &
fi
