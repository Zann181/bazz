#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APP_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
SERVER_BIN="$APP_DIR/server/tr_server"
BAZZ_DIR="$(cd "$APP_DIR/../.." && pwd)"

HTTP_HOST="${HTTP_HOST:-0.0.0.0}"
HTTP_PORT="${HTTP_PORT:-8080}"
OSC_HOST="${OSC_HOST:-127.0.0.1}"
OSC_PORT="${OSC_PORT:-5510}"
OSC_RECV_PORT="${OSC_RECV_PORT:-7001}"
OSC_PREFIX="${OSC_PREFIX:-/bazz}"
SCHEMA_FILE="${SCHEMA_FILE:-$BAZZ_DIR/bazz-main.dsp.json}"
STATIC_DIR="${STATIC_DIR:-$APP_DIR/web}"
BOOTSTRAP_MS="${BOOTSTRAP_MS:-3000}"
REFRESH_MS="${REFRESH_MS:-500}"
REFRESH_CHUNK="${REFRESH_CHUNK:-24}"
FULL_RESYNC_COOLDOWN_MS="${FULL_RESYNC_COOLDOWN_MS:-2500}"
FULL_RESYNC_INTERVAL_MS="${FULL_RESYNC_INTERVAL_MS:-16000}"
STARTUP_SETTLE_MS="${STARTUP_SETTLE_MS:-350}"

if [[ "${NO_BUILD:-0}" != "1" ]]; then
  "$SCRIPT_DIR/build_server.sh"
fi

"$SERVER_BIN" \
  --http-host "$HTTP_HOST" \
  --http-port "$HTTP_PORT" \
  --osc-host "$OSC_HOST" \
  --osc-port "$OSC_PORT" \
  --osc-recv-port "$OSC_RECV_PORT" \
  --prefix "$OSC_PREFIX" \
  --schema "$SCHEMA_FILE" \
  --static-dir "$STATIC_DIR" \
  --bootstrap-ms "$BOOTSTRAP_MS" \
  --refresh-ms "$REFRESH_MS" \
  --refresh-chunk "$REFRESH_CHUNK" \
  --full-resync-cooldown-ms "$FULL_RESYNC_COOLDOWN_MS" \
  --full-resync-interval-ms "$FULL_RESYNC_INTERVAL_MS" \
  --startup-settle-ms "$STARTUP_SETTLE_MS"
