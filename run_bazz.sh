#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FAUST_TOOL="${FAUST_TOOL:-faust2alqt}"
ALSA_DEVICE="${ALSA_DEVICE:-hw:0}"
OSC_PORT="${OSC_PORT:-5510}"
XMIT_MODE="${XMIT_MODE:-1}"
OSC_RECV_HOST="${OSC_RECV_HOST:-127.0.0.1}"
OSC_RECV_PORT="${OSC_RECV_PORT:-7001}"
DSP_BUFFER="${DSP_BUFFER:-1024}"
DSP_PERIODS="${DSP_PERIODS:-3}"
DSP_FILE="$SCRIPT_DIR/bazz-main.dsp"

if ! command -v "$FAUST_TOOL" >/dev/null 2>&1; then
  echo "No encontre $FAUST_TOOL en PATH." >&2
  echo "Prueba con: FAUST_TOOL=faust2alsa ./sintetizador/bazz/run_bazz.sh" >&2
  exit 1
fi

echo "[1/2] Compilando bazz con $FAUST_TOOL ..."
"$FAUST_TOOL" -osc "$DSP_FILE"

APP_BIN=""
for candidate in "$SCRIPT_DIR/bazz" "$SCRIPT_DIR/bazz-main"; do
  if [[ -x "$candidate" ]]; then
    APP_BIN="$candidate"
    break
  fi
done

if [[ -z "$APP_BIN" ]]; then
  echo "No encontre binario generado (esperaba bazz o bazz-main)." >&2
  exit 1
fi

echo "[2/2] Ejecutando bazz (ALSA: $ALSA_DEVICE, SR default binario, buf: $DSP_BUFFER, periods: $DSP_PERIODS, OSC in: $OSC_PORT, xmit: $XMIT_MODE, out: $OSC_RECV_HOST:$OSC_RECV_PORT)"
echo "      Tip: para interfaz TR sincronizada (gate/step), usa ./sintetizador/bazz/apps/tr/scripts/run_full.sh"
"$APP_BIN" \
  -d "$ALSA_DEVICE" \
  -b "$DSP_BUFFER" \
  -p "$DSP_PERIODS" \
  -port "$OSC_PORT" \
  -xmit "$XMIT_MODE" \
  -desthost "$OSC_RECV_HOST" \
  -outport "$OSC_RECV_PORT"
