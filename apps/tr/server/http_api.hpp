#pragma once

#include "common.hpp"
#include "control_registry.hpp"
#include "osc_client.hpp"

#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <atomic>
#include <set>
#include <string>

extern "C" {
#include "../../../../third_party/civetweb/civetweb.h"
}

namespace tr {

struct WsHub {
  std::mutex mutex;
  std::set<struct mg_connection*> clients;
};

struct AppContext {
  ControlRegistry* registry = nullptr;
  OscClient* osc_client = nullptr;
  std::mutex* mutex = nullptr;

  SyncState* sync = nullptr;
  RuntimeRoutes* routes = nullptr;
  std::condition_variable* events_cv = nullptr;
  uint64_t* event_seq = nullptr;
  WsHub* ws_hub = nullptr;
  std::atomic<bool>* force_full_resync = nullptr;

  std::string osc_host;
  int osc_port = 0;
  int osc_recv_port = 0;
  std::string osc_prefix;
  std::string schema_path;
  std::string peripheral_pref_path;
  std::string midi_map_path;
  std::string genre_presets_path;
  std::string* last_incoming_command = nullptr;
  std::string* last_outgoing_command = nullptr;
};

bool PublishDeltaLocked(
    const AppContext& app,
    const std::map<std::string, ControlValue>& before_state,
    const std::map<std::string, ControlValue>& before_virtual,
    const SyncState& before_sync,
    std::string* ws_payload,
    uint64_t* out_seq = nullptr);

std::string BuildWsSnapshotPayloadLocked(const AppContext& app, uint64_t seq);

void BroadcastWsText(const AppContext& app, const std::string& payload);

void RegisterApiHandlers(struct mg_context* ctx, AppContext* app);

}  // namespace tr
