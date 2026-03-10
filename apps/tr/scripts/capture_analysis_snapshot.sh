#!/usr/bin/env bash
set -euo pipefail

BAZZ_SERVICE_NAME="${BAZZ_SERVICE_NAME:-bazz-tr.service}"
BAZZ_ANALYSIS_DIR="${BAZZ_ANALYSIS_DIR:-$HOME/faust_projects/sintetizador/bazz/apps/tr/runtime/analysis}"

mkdir -p "$BAZZ_ANALYSIS_DIR"
TMP_FILE="$BAZZ_ANALYSIS_DIR/latest.txt.tmp"
OUT_FILE="$BAZZ_ANALYSIS_DIR/latest.txt"

{
  echo "# bazz-tr analysis snapshot"
  echo "timestamp_utc=$(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "host=$(hostname)"
  echo "service=$BAZZ_SERVICE_NAME"
  echo

  echo "## systemctl status"
  systemctl status "$BAZZ_SERVICE_NAME" --no-pager 2>/dev/null \
    || systemctl --user status "$BAZZ_SERVICE_NAME" --no-pager 2>/dev/null \
    || echo "service status unavailable"
  echo

  echo "## systemctl show"
  systemctl show "$BAZZ_SERVICE_NAME" --no-pager \
    -p ActiveState -p SubState -p MainPID -p TasksCurrent -p MemoryCurrent -p CPUUsageNSec 2>/dev/null \
    || systemctl --user show "$BAZZ_SERVICE_NAME" --no-pager \
      -p ActiveState -p SubState -p MainPID -p TasksCurrent -p MemoryCurrent -p CPUUsageNSec 2>/dev/null \
    || echo "service metadata unavailable"
  echo

  echo "## vmstat 1 2 (latest sample)"
  if command -v vmstat >/dev/null 2>&1; then
    vmstat 1 2 2>/dev/null | tail -n 1
  else
    echo "vmstat not found"
  fi
  echo

  echo "## free -h"
  free -h 2>/dev/null || echo "free not available"
  echo

  echo "## ps top cpu threads"
  ps -eLo pid,tid,cls,rtprio,pri,ni,pcpu,pmem,comm --sort=-pcpu 2>/dev/null | head -n 20 \
    || echo "ps view unavailable"
  echo

  echo "## systemd-cgtop snapshot"
  if command -v systemd-cgtop >/dev/null 2>&1; then
    systemd-cgtop -b -n 1 2>/dev/null | head -n 30 || true
  else
    echo "systemd-cgtop not found"
  fi
  echo

  echo "## raspberry thermal/throttle"
  if command -v vcgencmd >/dev/null 2>&1; then
    vcgencmd measure_temp 2>/dev/null || true
    vcgencmd get_throttled 2>/dev/null || true
  else
    echo "vcgencmd not found"
  fi
} > "$TMP_FILE"

mv "$TMP_FILE" "$OUT_FILE"
