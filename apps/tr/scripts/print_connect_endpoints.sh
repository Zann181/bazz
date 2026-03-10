#!/usr/bin/env bash
set -euo pipefail

HTTP_PORT="${HTTP_PORT:-8080}"
WIFI_IFACE="${WIFI_IFACE:-wlan0}"
WIFI_AP_IP="${WIFI_AP_IP:-192.168.50.1}"

print_url() {
  local label="$1"
  local ip="$2"
  [[ -n "$ip" ]] || return 0
  echo "[net] ${label}: http://${ip}:${HTTP_PORT}"
}

iface_ipv4() {
  local iface="$1"
  ip -o -4 addr show dev "$iface" scope global 2>/dev/null \
    | awk '{split($4, a, "/"); print a[1]}' \
    | head -n 1
}

all_ipv4() {
  hostname -I 2>/dev/null | tr -s ' ' '\n' | grep -E '^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$' || true
}

WIFI_IP="$(iface_ipv4 "$WIFI_IFACE" || true)"
if [[ -n "$WIFI_IP" ]]; then
  print_url "Wi-Fi ${WIFI_IFACE}" "$WIFI_IP"
else
  # If AP is configured but iface has no current lease yet, show fallback AP IP.
  print_url "Wi-Fi AP (fallback)" "$WIFI_AP_IP"
fi

LOCAL_IPS="$(all_ipv4)"
if [[ -n "$LOCAL_IPS" ]]; then
  while IFS= read -r ip; do
    [[ -n "$ip" ]] || continue
    print_url "LAN" "$ip"
  done <<< "$LOCAL_IPS"
fi

