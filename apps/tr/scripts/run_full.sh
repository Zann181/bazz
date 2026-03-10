#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APP_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
BAZZ_DIR="$(cd "$APP_DIR/../.." && pwd)"
ROOT_DIR="$(cd "$APP_DIR/../../.." && pwd)"

DSP_SRC="$BAZZ_DIR/bazz-main.dsp"
SERVER_BIN="$APP_DIR/server/tr_server"
CIVET_C="$ROOT_DIR/third_party/civetweb/civetweb.c"
CIVET_H="$ROOT_DIR/third_party/civetweb/civetweb.h"

OSC_PORT="${OSC_PORT:-5510}"
OSC_RECV_PORT="${OSC_RECV_PORT:-7001}"
AUDIO_PROFILE="${AUDIO_PROFILE:-analog_adc}"
AUDIO_PLAYBACK_MODE="${AUDIO_PLAYBACK_MODE:-shared}"
AUDIO_CHAIN_FILE="${AUDIO_CHAIN_FILE:-${XDG_RUNTIME_DIR:-/tmp}/bazz-tr-audio-chain.env}"
DEVICE_PREF_FILE="${BAZZ_DEVICE_PREF_FILE:-$HOME/.bazz-tr-device}"
if [[ -z "${ALSA_DEVICE:-}" ]]; then
  if [[ -f "$DEVICE_PREF_FILE" ]]; then
    ALSA_DEVICE="$(tr -d '\r\n' < "$DEVICE_PREF_FILE")"
  fi
fi
ALSA_DEVICE="${ALSA_DEVICE:-default}"
if [[ "$AUDIO_PLAYBACK_MODE" == "shared" ]]; then
  if [[ "$ALSA_DEVICE" == "default" ]]; then
    ALSA_DEVICE="bazz_pipewire"
  fi
  ALSA_FALLBACK_DEVICE="${ALSA_FALLBACK_DEVICE:-bazz_pipewire}"
else
  ALSA_FALLBACK_DEVICE="${ALSA_FALLBACK_DEVICE:-hw:0}"
fi
SHARED_RETRY_DEVICES="${SHARED_RETRY_DEVICES:-default pipewire}"
if [[ "$AUDIO_PLAYBACK_MODE" == "exclusive" && "$AUDIO_PROFILE" == "analog_adc" && "$ALSA_DEVICE" == "default" ]]; then
  ALSA_DEVICE="$ALSA_FALLBACK_DEVICE"
fi
ALSA_CAPTURE_DEVICE="${ALSA_CAPTURE_DEVICE:-}"
if [[ -n "$ALSA_CAPTURE_DEVICE" ]]; then
  ALSA_CAPTURE_EXPLICIT=1
else
  ALSA_CAPTURE_EXPLICIT=0
fi
ADC_PREFLIGHT_RMS="-1"
ADC_PREFLIGHT_OK="0"

ensure_shared_alsa_aliases() {
  if [[ "$AUDIO_PLAYBACK_MODE" != "shared" ]]; then
    return
  fi

  local rc_file="$HOME/.asoundrc"
  if [[ -f "$rc_file" ]] && grep -q "pcm.bazz_pipewire" "$rc_file"; then
    return
  fi

  cat >> "$rc_file" <<'EOF'

# BEGIN BAZZ shared ALSA aliases
pcm.bazz_pipewire {
    type plug
    slave.pcm "pipewire"
}

pcm.bazz_shared {
    type asym
    playback.pcm "bazz_pipewire"
    capture.pcm "hw:0,0"
}

ctl.bazz_pipewire {
    type hw
    card 0
}

ctl.bazz_shared {
    type hw
    card 0
}
# END BAZZ shared ALSA aliases
EOF
}

ensure_shared_alsa_aliases

normalize_alsa_device_token() {
  local dev="$1"

  # Accept shorthand "<card>:<device>" from UI/device picker.
  if [[ "$dev" =~ ^([0-9]+):([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]},${BASH_REMATCH[2]}"
    return
  fi

  # Keep explicit ALSA nodes untouched so users can target HDMI, etc.
  if [[ "$dev" =~ ^(hw|plughw):[0-9]+(,[0-9]+)?$ ]]; then
    echo "$dev"
    return
  fi

  # Allow shorthand "<card>".
  if [[ "$dev" =~ ^([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]}"
    return
  fi

  echo "$dev"
}

parse_alsa_card_index() {
  local dev="$1"
  if [[ "$dev" =~ ^hw:([0-9]+)$ ]]; then
    echo "${BASH_REMATCH[1]}"
    return
  fi
  if [[ "$dev" =~ ^plughw:([0-9]+)$ ]]; then
    echo "${BASH_REMATCH[1]}"
    return
  fi
  if [[ "$dev" =~ ^hw:([0-9]+),([0-9]+)$ ]]; then
    echo "${BASH_REMATCH[1]}"
    return
  fi
  if [[ "$dev" =~ ^plughw:([0-9]+),([0-9]+)$ ]]; then
    echo "${BASH_REMATCH[1]}"
    return
  fi
  echo "0"
}

default_capture_device_for_playback() {
  local dev="$1"
  if [[ "$dev" =~ ^hw:([0-9]+),([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]},0"
    return
  fi
  if [[ "$dev" =~ ^plughw:([0-9]+),([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]},0"
    return
  fi
  if [[ "$dev" =~ ^hw:([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]},0"
    return
  fi
  if [[ "$dev" =~ ^plughw:([0-9]+)$ ]]; then
    echo "hw:${BASH_REMATCH[1]},0"
    return
  fi
  echo "hw:0,0"
}

prime_alsa_output_path() {
  local card="$1"
  if ! command -v amixer >/dev/null 2>&1; then
    return
  fi

  # Recover from muted outputs after device/profile switches.
  amixer -q -c "$card" sset Master 100% unmute >/dev/null 2>&1 || true
  amixer -q -c "$card" sset PCM 100% >/dev/null 2>&1 || true
  amixer -q -c "$card" sset Speaker 80% unmute >/dev/null 2>&1 || true
  amixer -q -c "$card" sset Headphone 80% unmute >/dev/null 2>&1 || true
}

prime_alsa_input_path() {
  local card="$1"
  if ! command -v amixer >/dev/null 2>&1; then
    return
  fi

  # Prime analog ADC defaults for live input monitoring.
  amixer -q -c "$card" sset Capture cap >/dev/null 2>&1 || true
  amixer -q -c "$card" sset Capture 70% >/dev/null 2>&1 || true
  amixer -q -c "$card" sset "Mic Boost" 0% >/dev/null 2>&1 || true
  amixer -q -c "$card" sset "Internal Mic Boost" 0% >/dev/null 2>&1 || true
}

adc_capture_rms() {
  local dev="$1"
  local tmp_file
  tmp_file="$(mktemp /tmp/bazz-adc-preflight.XXXXXX.wav)"
  if ! arecord -q -D "$dev" -f S16_LE -c2 -r48000 -d 1 "$tmp_file" >/dev/null 2>&1; then
    rm -f "$tmp_file" >/dev/null 2>&1 || true
    return 1
  fi

  python3 - "$tmp_file" <<'PY'
import audioop
import wave
import sys

path = sys.argv[1]
with wave.open(path, "rb") as wf:
    data = wf.readframes(wf.getnframes())
    rms = audioop.rms(data, wf.getsampwidth())
print(rms)
PY
  local py_status=$?
  rm -f "$tmp_file" >/dev/null 2>&1 || true
  return $py_status
}

preflight_analog_adc() {
  local dev="$1"
  if [[ "$AUDIO_PROFILE" != "analog_adc" ]]; then
    ADC_PREFLIGHT_RMS="-1"
    ADC_PREFLIGHT_OK="0"
    return
  fi
  if ! command -v arecord >/dev/null 2>&1; then
    echo "[adc] Warning: arecord no disponible, se omite preflight ADC." >&2
    ADC_PREFLIGHT_RMS="-1"
    ADC_PREFLIGHT_OK="0"
    return
  fi
  if ! command -v python3 >/dev/null 2>&1; then
    echo "[adc] Warning: python3 no disponible, se omite preflight ADC." >&2
    ADC_PREFLIGHT_RMS="-1"
    ADC_PREFLIGHT_OK="0"
    return
  fi

  local rms
  if ! rms="$(adc_capture_rms "$dev" 2>/dev/null)"; then
    echo "[adc] Warning: no se pudo capturar ADC en '$dev' durante preflight." >&2
    ADC_PREFLIGHT_RMS="-1"
    ADC_PREFLIGHT_OK="0"
    return
  fi

  echo "[adc] Preflight capture RMS ($dev): $rms"
  ADC_PREFLIGHT_RMS="$rms"
  ADC_PREFLIGHT_OK="1"
  if [[ "$rms" =~ ^[0-9]+$ ]] && [[ "$rms" -le 0 ]]; then
    echo "[adc] Warning: ADC RMS=0, entrada analógica posiblemente muteada/desconectada." >&2
    ADC_PREFLIGHT_OK="0"
  fi
}

write_audio_chain_runtime() {
  local dir
  dir="$(dirname "$AUDIO_CHAIN_FILE")"
  mkdir -p "$dir" >/dev/null 2>&1 || true
  cat > "$AUDIO_CHAIN_FILE" <<EOF
profile=$AUDIO_PROFILE
playback=$CURRENT_ALSA_DEVICE
capture=$CURRENT_ALSA_CAPTURE_DEVICE
adc_rms=$ADC_PREFLIGHT_RMS
adc_ok=$ADC_PREFLIGHT_OK
timestamp=$(date +%s)
EOF
}

ALSA_DEVICE="$(normalize_alsa_device_token "$ALSA_DEVICE")"
ALSA_FALLBACK_DEVICE="$(normalize_alsa_device_token "$ALSA_FALLBACK_DEVICE")"
if [[ "$ALSA_CAPTURE_EXPLICIT" == "1" ]]; then
  ALSA_CAPTURE_DEVICE="$(normalize_alsa_device_token "$ALSA_CAPTURE_DEVICE")"
else
  ALSA_CAPTURE_DEVICE="$(default_capture_device_for_playback "$ALSA_DEVICE")"
fi
FAUST_TOOL="${FAUST_TOOL:-faust2alsaconsole}"
FAUST_TIMEOUT="${FAUST_TIMEOUT:-300}"
if [[ "$AUDIO_PLAYBACK_MODE" == "shared" ]]; then
  PIPEWIRE_TAKEOVER=0
else
  PIPEWIRE_TAKEOVER="${PIPEWIRE_TAKEOVER:-1}"
fi
BOOTSTRAP_MS="${BOOTSTRAP_MS:-3000}"
DSP_SR="${DSP_SR:-48000}"
DSP_BUFFER="${DSP_BUFFER:-1024}"
DSP_PERIODS="${DSP_PERIODS:-3}"
RT_MODE="${RT_MODE:-1}"
DSP_RTPRIO="${DSP_RTPRIO:-70}"
SERVER_RTPRIO="${SERVER_RTPRIO:-50}"
RT_SET_GOVERNOR="${RT_SET_GOVERNOR:-1}"
RT_GOVERNOR_TARGET="${RT_GOVERNOR_TARGET:-performance}"
RT_SET_SCHED_RUNTIME="${RT_SET_SCHED_RUNTIME:-1}"
RT_RESTORE_ON_EXIT="${RT_RESTORE_ON_EXIT:-1}"

RT_FIFO_AVAILABLE=0
RT_SUDO_AVAILABLE=0
RT_GOV_FILES=()
RT_GOV_OLD=()
RT_SCHED_RUNTIME_OLD=""

LOCK_FILE="${XDG_RUNTIME_DIR:-/tmp}/bazz-tr-run_full.lock"
HAVE_LOCK=0
LOCK_FD=0

acquire_single_instance_lock() {
  if command -v flock >/dev/null 2>&1; then
    exec {LOCK_FD}>"$LOCK_FILE"
    if ! flock -n "$LOCK_FD"; then
      echo "[lock] Otra instancia de Bazz TR ya esta en ejecucion." >&2
      if systemctl --user is-active --quiet bazz-tr.service 2>/dev/null; then
        echo "[lock] bazz-tr.service esta activo. Usa: systemctl --user restart bazz-tr.service" >&2
      else
        echo "[lock] Usa: pgrep -af 'run_full.sh|tr_server|bazz-main' para ver la instancia activa." >&2
      fi
      exit 1
    fi
    HAVE_LOCK=1
    return
  fi

  # Fallback when flock is not available.
  if ! mkdir "$LOCK_FILE.d" 2>/dev/null; then
    echo "[lock] Otra instancia de Bazz TR ya esta en ejecucion (lock dir)." >&2
    exit 1
  fi
  HAVE_LOCK=1
}

release_single_instance_lock() {
  if [[ "$HAVE_LOCK" != "1" ]]; then
    return
  fi
  if command -v flock >/dev/null 2>&1; then
    flock -u "$LOCK_FD" 2>/dev/null || true
    rm -f "$LOCK_FILE" 2>/dev/null || true
  else
    rmdir "$LOCK_FILE.d" 2>/dev/null || true
  fi
}

sanitize_faust_state() {
  local state_file="$HOME/.bazz-mainrc"
  if [[ ! -f "$state_file" ]]; then
    return
  fi

  # Old route names after parameter path refactors can spam recall warnings and slow startup.
  local stale_regex='/v:Instruments/v:(Bubble|Cricket)/Synth/|/v:Sequencer/v:[^/]+/bazz-/v:Transport/|/v:Master/v:Reverb/|/v:Master/v:ReverbSend/|/v:Analyzer/|/v:Instruments/v:[0-9]+:[^/]+/h:Comp/|/v:Master/Comp'
  if ! grep -Eq "$stale_regex" "$state_file"; then
    return
  fi

  local ts backup_file
  ts="$(date +%Y%m%d_%H%M%S)"
  backup_file="${state_file}.bak.${ts}"
  cp "$state_file" "$backup_file"
  grep -Ev "$stale_regex" "$backup_file" > "$state_file" || true
  echo "[state] Cleaned stale Faust state entries in $state_file (backup: $backup_file)"
}

kill_matching() {
  local pattern="$1"
  ps -eo pid,args | awk -v p="$pattern" '$0 ~ p && $0 !~ /awk/ {print $1}' | xargs -r kill -9
}

needs_rebuild() {
  local target="$1"
  shift
  local dep

  if [[ -z "$target" || ! -e "$target" ]]; then
    return 0
  fi

  for dep in "$@"; do
    if [[ -f "$dep" && "$dep" -nt "$target" ]]; then
      return 0
    fi
  done

  return 1
}

resolve_dsp_bin() {
  local candidate
  for candidate in "$BAZZ_DIR/bazz-main" "$BAZZ_DIR/bazz"; do
    if [[ -x "$candidate" ]]; then
      echo "$candidate"
      return 0
    fi
  done
  return 1
}

check_rt_capabilities() {
  if [[ "$RT_MODE" != "1" ]]; then
    return
  fi

  if command -v chrt >/dev/null 2>&1 && chrt -f 2 /bin/true >/dev/null 2>&1; then
    RT_FIFO_AVAILABLE=1
  else
    echo "[rt] SCHED_FIFO no disponible para este usuario (seguira en SCHED_OTHER)."
  fi

  if command -v sudo >/dev/null 2>&1 && sudo -n true >/dev/null 2>&1; then
    RT_SUDO_AVAILABLE=1
  fi

  if [[ "$RT_MODE" == "1" ]]; then
    if [[ "$RT_FIFO_AVAILABLE" == "1" ]]; then
      echo "[rt] Perfil activo: FIFO dsp=$DSP_RTPRIO server=$SERVER_RTPRIO"
    else
      echo "[rt] Perfil parcial: sin FIFO (manteniendo governor/sysctl si se puede)."
    fi
  fi
}

set_sysfs_value() {
  local path="$1"
  local value="$2"
  if [[ -w "$path" ]]; then
    printf "%s" "$value" > "$path"
    return 0
  fi
  if [[ "$RT_SUDO_AVAILABLE" == "1" ]]; then
    printf "%s" "$value" | sudo -n tee "$path" >/dev/null
    return $?
  fi
  return 1
}

apply_governor_tuning() {
  if [[ "$RT_MODE" != "1" || "$RT_SET_GOVERNOR" != "1" ]]; then
    return
  fi

  local applied=0
  local path old
  for path in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do
    [[ -f "$path" ]] || continue
    old="$(cat "$path" 2>/dev/null || true)"
    [[ -n "$old" ]] || continue
    if [[ "$old" == "$RT_GOVERNOR_TARGET" ]]; then
      continue
    fi
    if set_sysfs_value "$path" "$RT_GOVERNOR_TARGET"; then
      RT_GOV_FILES+=("$path")
      RT_GOV_OLD+=("$old")
      applied=1
    fi
  done

  if [[ "$applied" == "1" ]]; then
    echo "[rt] CPU governor -> $RT_GOVERNOR_TARGET"
  else
    echo "[rt] No se pudo ajustar governor (sin permisos o no disponible)."
  fi
}

apply_sched_runtime_tuning() {
  if [[ "$RT_MODE" != "1" || "$RT_SET_SCHED_RUNTIME" != "1" ]]; then
    return
  fi

  local runtime_path="/proc/sys/kernel/sched_rt_runtime_us"
  [[ -f "$runtime_path" ]] || return

  local old_runtime
  old_runtime="$(cat "$runtime_path" 2>/dev/null || true)"
  [[ -n "$old_runtime" ]] || return
  if [[ "$old_runtime" == "-1" ]]; then
    return
  fi

  if sysctl -w kernel.sched_rt_runtime_us=-1 >/dev/null 2>&1; then
    RT_SCHED_RUNTIME_OLD="$old_runtime"
    echo "[rt] kernel.sched_rt_runtime_us -> -1"
    return
  fi

  if [[ "$RT_SUDO_AVAILABLE" == "1" ]] && sudo -n sysctl -w kernel.sched_rt_runtime_us=-1 >/dev/null 2>&1; then
    RT_SCHED_RUNTIME_OLD="$old_runtime"
    echo "[rt] kernel.sched_rt_runtime_us -> -1 (sudo)"
    return
  fi

  echo "[rt] No se pudo ajustar sched_rt_runtime_us (sin permisos)."
}

restore_rt_tuning() {
  if [[ "$RT_RESTORE_ON_EXIT" != "1" ]]; then
    return
  fi

  local i path old
  for ((i=0; i<${#RT_GOV_FILES[@]}; i+=1)); do
    path="${RT_GOV_FILES[$i]}"
    old="${RT_GOV_OLD[$i]}"
    [[ -n "$path" && -n "$old" ]] || continue
    set_sysfs_value "$path" "$old" >/dev/null 2>&1 || true
  done

  if [[ -n "$RT_SCHED_RUNTIME_OLD" ]]; then
    if ! sysctl -w "kernel.sched_rt_runtime_us=$RT_SCHED_RUNTIME_OLD" >/dev/null 2>&1; then
      if [[ "$RT_SUDO_AVAILABLE" == "1" ]]; then
        sudo -n sysctl -w "kernel.sched_rt_runtime_us=$RT_SCHED_RUNTIME_OLD" >/dev/null 2>&1 || true
      fi
    fi
  fi
}

run_with_fifo() {
  local prio="$1"
  shift
  if [[ "$RT_MODE" == "1" && "$RT_FIFO_AVAILABLE" == "1" ]]; then
    chrt -f "$prio" "$@"
    return
  fi
  "$@"
}

server_needs_build() {
  if [[ ! -x "$SERVER_BIN" ]]; then
    return 0
  fi

  local src
  for src in "$APP_DIR"/server/*.cpp "$APP_DIR"/server/*.hpp "$APP_DIR"/scripts/build_server.sh "$CIVET_C" "$CIVET_H"; do
    if [[ -f "$src" && "$src" -nt "$SERVER_BIN" ]]; then
      return 0
    fi
  done

  return 1
}

acquire_single_instance_lock
kill_matching "/sintetizador/bazz/apps/tr/server/tr_server"
kill_matching "/sintetizador/bazz/bazz-main"
kill_matching "/sintetizador/bazz/bazz"

sanitize_faust_state
check_rt_capabilities
apply_governor_tuning
apply_sched_runtime_tuning

DSP_BIN="$(resolve_dsp_bin || true)"

if [[ "${NO_DSP_BUILD:-0}" != "1" ]]; then
  if ! command -v "$FAUST_TOOL" >/dev/null 2>&1; then
    echo "No encontre $FAUST_TOOL en PATH" >&2
    exit 1
  fi

  if [[ -z "$DSP_BIN" ]] || needs_rebuild "$DSP_BIN" "$DSP_SRC"; then
    echo "[1/4] Compiling bazz DSP with $FAUST_TOOL ..."
    "$FAUST_TOOL" -t "$FAUST_TIMEOUT" -osc "$DSP_SRC"
  else
    echo "[1/4] Skipping DSP build (up to date: $DSP_BIN)."
  fi
else
  echo "[1/4] Skipping DSP build (NO_DSP_BUILD=1)."
fi

DSP_BIN="$(resolve_dsp_bin || true)"
if [[ -z "$DSP_BIN" ]]; then
  echo "No encontre binario DSP generado (bazz-main o bazz)." >&2
  exit 1
fi

if [[ "${NO_WEB_BUILD:-0}" != "1" ]]; then
  if server_needs_build; then
    echo "[2/4] Building TR server ..."
    "$SCRIPT_DIR/build_server.sh"
  else
    echo "[2/4] Skipping TR server build (up to date: $SERVER_BIN)."
  fi
else
  echo "[2/4] Skipping TR server build (NO_WEB_BUILD=1)."
fi

if [[ ! -x "$SERVER_BIN" ]]; then
  echo "No encontre servidor TR compilado: $SERVER_BIN" >&2
  exit 1
fi

PIPEWIRE_WAS_STOPPED=0
DSP_PID=0
SERVER_PID=0
CURRENT_ALSA_DEVICE="$ALSA_DEVICE"
CURRENT_ALSA_CAPTURE_DEVICE="$ALSA_CAPTURE_DEVICE"

start_dsp() {
  local alsa_card
  local capture_card
  alsa_card="$(parse_alsa_card_index "$CURRENT_ALSA_DEVICE")"
  prime_alsa_output_path "$alsa_card"
  if [[ "$AUDIO_PROFILE" == "analog_adc" ]]; then
    capture_card="$(parse_alsa_card_index "$CURRENT_ALSA_CAPTURE_DEVICE")"
    prime_alsa_input_path "$capture_card"
    preflight_analog_adc "$CURRENT_ALSA_CAPTURE_DEVICE"
    write_audio_chain_runtime
  fi
  write_audio_chain_runtime
  run_with_fifo "$DSP_RTPRIO" "$DSP_BIN" -d "$CURRENT_ALSA_DEVICE" -f "$DSP_SR" -b "$DSP_BUFFER" -p "$DSP_PERIODS" -port "$OSC_PORT" -xmit 1 -desthost 127.0.0.1 -outport "$OSC_RECV_PORT" &
  DSP_PID=$!
  sleep 1
  kill -0 "$DSP_PID" 2>/dev/null
}

start_server() {
  run_with_fifo "$SERVER_RTPRIO" env \
    NO_BUILD=1 \
    HTTP_PORT="${HTTP_PORT:-8080}" \
    OSC_PORT="$OSC_PORT" \
    OSC_RECV_PORT="$OSC_RECV_PORT" \
    AUDIO_PROFILE="$AUDIO_PROFILE" \
    ALSA_PLAYBACK_DEVICE="$CURRENT_ALSA_DEVICE" \
    ALSA_CAPTURE_DEVICE="$CURRENT_ALSA_CAPTURE_DEVICE" \
    ADC_PREFLIGHT_RMS="$ADC_PREFLIGHT_RMS" \
    ADC_PREFLIGHT_OK="$ADC_PREFLIGHT_OK" \
    AUDIO_CHAIN_FILE="$AUDIO_CHAIN_FILE" \
    BAZZ_DEVICE_PREF_FILE="$DEVICE_PREF_FILE" \
    BOOTSTRAP_MS="$BOOTSTRAP_MS" \
    "$SCRIPT_DIR/run_server.sh" &
  SERVER_PID=$!
}

force_transport_play() {
  if ! command -v curl >/dev/null 2>&1; then
    return
  fi

  local http_port="${HTTP_PORT:-8080}"
  local api_url="http://127.0.0.1:${http_port}/api/set"
  local payload='{"id":"transport.play","value":1}'
  local attempt=0

  while [[ "$attempt" -lt 30 ]]; do
    if curl -fsS --max-time 0.8 -X POST "$api_url" \
      -H 'Content-Type: application/json' \
      -d "$payload" >/dev/null 2>&1; then
      echo "[startup] transport.play -> ON"
      return
    fi
    attempt=$((attempt + 1))
    sleep 0.15
  done

  echo "[startup] Warning: no se pudo forzar transport.play=1 via API"
}

bootstrap_dsp_osc_link() {
  if ! command -v python3 >/dev/null 2>&1; then
    return
  fi

  local osc_port="$OSC_PORT"
  local recv_port="$OSC_RECV_PORT"
  if ! python3 - "$osc_port" "$recv_port" <<'PY'
import socket
import struct
import sys

def pad4(blob: bytes) -> bytes:
    return blob + b"\x00" * ((4 - (len(blob) % 4)) % 4)

def osc_message(address: str, tags: str, *args) -> bytes:
    packet = pad4(address.encode("utf-8") + b"\x00")
    packet += pad4(tags.encode("utf-8") + b"\x00")
    for t, arg in zip(tags[1:], args):
        if t == "i":
            packet += struct.pack(">i", int(arg))
        elif t == "s":
            packet += pad4(str(arg).encode("utf-8") + b"\x00")
    return packet

port = int(sys.argv[1])
recv = int(sys.argv[2])
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
target = ("127.0.0.1", port)

sock.sendto(osc_message("/desthost", ",s", "127.0.0.1"), target)
sock.sendto(osc_message("/destport", ",i", recv), target)
sock.sendto(osc_message("/xmit", ",i", 2), target)
sock.sendto(osc_message("/hello", ",si", "127.0.0.1", recv), target)
sock.sendto(osc_message("/xmit", ",i", 1), target)
sock.close()
PY
  then
    echo "[startup] Warning: no se pudo enviar bootstrap OSC post-DSP"
  fi
}

print_connection_info() {
  local helper="$SCRIPT_DIR/print_connect_endpoints.sh"
  if [[ -x "$helper" ]]; then
    HTTP_PORT="${HTTP_PORT:-8080}" "$helper" || true
    return
  fi

  local ip
  ip="$(hostname -I 2>/dev/null | awk '{print $1}')"
  if [[ -n "$ip" ]]; then
    echo "[net] LAN: http://${ip}:${HTTP_PORT:-8080}"
  fi
}

ensure_shared_audio_stack() {
  if [[ "$AUDIO_PLAYBACK_MODE" != "shared" ]]; then
    return
  fi
  # In shared mode we depend on the desktop audio server being up.
  systemctl --user start \
    pipewire.socket pipewire-pulse.socket \
    wireplumber pipewire pipewire-pulse >/dev/null 2>&1 || true
}

write_audio_chain_runtime
echo "[3/4] Starting TR web server (bootstrap ${BOOTSTRAP_MS}ms)..."
start_server

sleep 0.5
if ! kill -0 "$SERVER_PID" 2>/dev/null; then
  echo "TR server failed to start." >&2
  exit 1
fi

print_connection_info

ensure_shared_audio_stack

echo "[4/4] Starting bazz DSP @ ${DSP_SR}Hz (buf=${DSP_BUFFER}, periods=${DSP_PERIODS}, profile=${AUDIO_PROFILE}, mode=${AUDIO_PLAYBACK_MODE}, playback=${CURRENT_ALSA_DEVICE}, capture=${CURRENT_ALSA_CAPTURE_DEVICE}, OSC in $OSC_PORT, xmit out $OSC_RECV_PORT)..."
if ! start_dsp; then
  echo "DSP failed to start on ALSA device '$CURRENT_ALSA_DEVICE' (probable ALSA busy)." >&2
  if [[ "$AUDIO_PLAYBACK_MODE" == "shared" ]]; then
    shared_retry_ok=0
    seen_devices="|$CURRENT_ALSA_DEVICE|"
    for candidate in "$ALSA_FALLBACK_DEVICE" $SHARED_RETRY_DEVICES; do
      candidate="$(normalize_alsa_device_token "$candidate")"
      if [[ -z "$candidate" ]]; then
        continue
      fi
      if [[ "$seen_devices" == *"|$candidate|"* ]]; then
        continue
      fi
      seen_devices="${seen_devices}${candidate}|"
      CURRENT_ALSA_DEVICE="$candidate"
      if [[ "$ALSA_CAPTURE_EXPLICIT" != "1" ]]; then
        CURRENT_ALSA_CAPTURE_DEVICE="$(default_capture_device_for_playback "$CURRENT_ALSA_DEVICE")"
      fi
      write_audio_chain_runtime
      echo "Retrying DSP on shared ALSA device '$CURRENT_ALSA_DEVICE'..." >&2
      if start_dsp; then
        shared_retry_ok=1
        break
      fi
    done

    if [[ "$shared_retry_ok" != "1" ]]; then
      echo "DSP failed in shared playback mode (default/pipewire/pulse)." >&2
      kill "$SERVER_PID" 2>/dev/null || true
      exit 1
    fi
  elif [[ "$PIPEWIRE_TAKEOVER" == "1" ]]; then
    echo "Stopping PipeWire temporarily and retrying..." >&2
    systemctl --user stop wireplumber pipewire-pulse pipewire pipewire-pulse.socket pipewire.socket 2>/dev/null || true
    PIPEWIRE_WAS_STOPPED=1
    if [[ "$CURRENT_ALSA_DEVICE" == "default" ]]; then
      CURRENT_ALSA_DEVICE="$ALSA_FALLBACK_DEVICE"
      if [[ "$ALSA_CAPTURE_EXPLICIT" != "1" ]]; then
        CURRENT_ALSA_CAPTURE_DEVICE="$(default_capture_device_for_playback "$CURRENT_ALSA_DEVICE")"
      fi
      write_audio_chain_runtime
      echo "Retrying DSP on fallback ALSA device '$CURRENT_ALSA_DEVICE'..." >&2
    fi
    if ! start_dsp; then
      echo "DSP still failed after PipeWire stop." >&2
      kill "$SERVER_PID" 2>/dev/null || true
      exit 1
    fi
  else
    echo "Try with PIPEWIRE_TAKEOVER=1" >&2
    kill "$SERVER_PID" 2>/dev/null || true
    exit 1
  fi
fi

bootstrap_dsp_osc_link
force_transport_play

cleanup() {
  echo
  echo "Stopping processes..."
  if [[ "$DSP_PID" -gt 0 ]]; then
    kill "$DSP_PID" 2>/dev/null || true
  fi
  if [[ "$SERVER_PID" -gt 0 ]]; then
    kill "$SERVER_PID" 2>/dev/null || true
  fi
  if [[ "$PIPEWIRE_WAS_STOPPED" == "1" ]]; then
    systemctl --user start pipewire.socket pipewire-pulse.socket wireplumber pipewire pipewire-pulse 2>/dev/null || true
  fi
  restore_rt_tuning
  release_single_instance_lock
}
trap cleanup EXIT INT TERM

wait "$SERVER_PID"
