#!/bin/sh
OUT=/boot/usb_debug.txt
exec > /dev/tty1 2>&1
{
  echo "=== BEFORE (UNPLUGGED) ==="
  cat /sys/kernel/debug/gpio 2>/dev/null
  echo "--- extcon ---"
  grep . /sys/class/extcon/*/state 2>/dev/null
  echo "--- power_supply ---"
  grep . /sys/class/power_supply/axp20x-usb/* 2>/dev/null
  echo "--- musb mode ---"
  cat /sys/bus/platform/devices/musb-hdrc.*/mode 2>/dev/null
} > "$OUT"

/usr/local/sbin/gpio-id-scan | tee -a "$OUT"

{
  echo "=== AFTER (OTG PLUGGED IN) ==="
  cat /sys/kernel/debug/gpio 2>/dev/null
  echo "--- extcon ---"
  grep . /sys/class/extcon/*/state 2>/dev/null
  echo "--- power_supply ---"
  grep . /sys/class/power_supply/axp20x-usb/* 2>/dev/null
  echo "--- musb mode ---"
  cat /sys/bus/platform/devices/musb-hdrc.*/mode 2>/dev/null
} >> "$OUT"
sync
