#!/bin/sh
# Mi 6 (WCN3990 / ath10k_snoc): pin TX power at 23 dBm on wlan0 events.
# Default 18 dBm -> 23 dBm measured +25~30% uplink throughput (iperf3 18 vs 23 dBm).
if [ "$1" = "wlan0" ]; then
    /usr/sbin/iw dev wlan0 set txpower fixed 2300 2>/dev/null || true
fi
