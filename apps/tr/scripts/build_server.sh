#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
APP_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
SERVER_DIR="$APP_DIR/server"
ROOT_DIR="$(cd "$APP_DIR/../../.." && pwd)"

CIVET_C="$ROOT_DIR/third_party/civetweb/civetweb.c"
CIVET_H="$ROOT_DIR/third_party/civetweb/civetweb.h"

if [[ ! -f "$CIVET_C" || ! -f "$CIVET_H" ]]; then
  echo "Missing CivetWeb sources in $ROOT_DIR/third_party/civetweb" >&2
  echo "Run: $ROOT_DIR/fetch_civetweb.sh" >&2
  exit 1
fi

BUILD_DIR="$SERVER_DIR/build"
mkdir -p "$BUILD_DIR"

needs_rebuild() {
  local target="$1"
  shift
  local dep

  if [[ ! -f "$target" ]]; then
    return 0
  fi

  for dep in "$@"; do
    if [[ -f "$dep" && "$dep" -nt "$target" ]]; then
      return 0
    fi
  done

  return 1
}

echo "[1/3] Building CivetWeb object..."
if needs_rebuild "$BUILD_DIR/civetweb.o" "$CIVET_C" "$CIVET_H"; then
  gcc -O2 -DNDEBUG -DNO_SSL -DUSE_WEBSOCKET -c "$CIVET_C" -o "$BUILD_DIR/civetweb.o"
else
  echo "  civetweb.o up to date"
fi

echo "[2/3] Building TR server objects..."
CPP_FILES=(
  "$SERVER_DIR/common.cpp"
  "$SERVER_DIR/mini_json.cpp"
  "$SERVER_DIR/osc_codec.cpp"
  "$SERVER_DIR/osc_client.cpp"
  "$SERVER_DIR/osc_receiver.cpp"
  "$SERVER_DIR/faust_json_schema.cpp"
  "$SERVER_DIR/route_matcher.cpp"
  "$SERVER_DIR/transport_virtual.cpp"
  "$SERVER_DIR/control_registry.cpp"
  "$SERVER_DIR/http_api.cpp"
  "$SERVER_DIR/main.cpp"
)

HEADER_FILES=(
  "$SERVER_DIR/common.hpp"
  "$SERVER_DIR/control_registry.hpp"
  "$SERVER_DIR/faust_json_schema.hpp"
  "$SERVER_DIR/http_api.hpp"
  "$SERVER_DIR/mini_json.hpp"
  "$SERVER_DIR/osc_client.hpp"
  "$SERVER_DIR/osc_codec.hpp"
  "$SERVER_DIR/osc_receiver.hpp"
  "$SERVER_DIR/route_matcher.hpp"
  "$SERVER_DIR/transport_virtual.hpp"
  "$CIVET_H"
)

OBJS=()
for src in "${CPP_FILES[@]}"; do
  obj="$BUILD_DIR/$(basename "${src%.cpp}").o"
  if needs_rebuild "$obj" "$src" "${HEADER_FILES[@]}"; then
    g++ -std=c++17 -O2 -DNDEBUG -c "$src" -o "$obj"
  else
    echo "  $(basename "$obj") up to date"
  fi
  OBJS+=("$obj")
done

echo "[3/3] Linking..."
if needs_rebuild "$SERVER_DIR/tr_server" "${OBJS[@]}" "$BUILD_DIR/civetweb.o"; then
  g++ "${OBJS[@]}" "$BUILD_DIR/civetweb.o" -o "$SERVER_DIR/tr_server" -lpthread -ldl
else
  echo "  tr_server up to date"
fi

echo "Built: $SERVER_DIR/tr_server"
