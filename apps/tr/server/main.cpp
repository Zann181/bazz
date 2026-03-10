#include "control_registry.hpp"
#include "faust_json_schema.hpp"
#include "http_api.hpp"
#include "osc_client.hpp"
#include "osc_receiver.hpp"
#include "route_matcher.hpp"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <optional>
#include <sstream>
#include <set>
#include <string>
#include <thread>
#include <vector>

extern "C" {
#include "../../../../third_party/civetweb/civetweb.h"
}

namespace {

std::atomic<bool> g_running {true};

void HandleSignal(int) {
  g_running = false;
}

struct Config {
  std::string http_host = "0.0.0.0";
  int http_port = 8080;

  std::string osc_host = "127.0.0.1";
  int osc_port = 5510;
  int osc_recv_port = 5511;
  std::string osc_prefix = "/bazz";

  std::string static_dir = "./web";
  std::string schema_path = "./bazz-main.dsp.json";
  int bootstrap_ms = 4000;
  int refresh_ms = 500;
  int refresh_chunk = 24;
  int full_resync_cooldown_ms = 2500;
  int full_resync_interval_ms = 16000;
  int startup_settle_ms = 350;
};

void PrintUsage(const char* prog) {
  std::fprintf(stderr,
               "Usage: %s [--http-host HOST] [--http-port PORT] [--osc-host HOST] [--osc-port PORT] "
               "[--osc-recv-port PORT] [--prefix PREFIX] [--static-dir DIR] [--schema FILE] "
               "[--bootstrap-ms MS] [--refresh-ms MS] [--refresh-chunk N] "
               "[--full-resync-cooldown-ms MS] [--full-resync-interval-ms MS] "
               "[--startup-settle-ms MS]\n",
               prog);
}

std::optional<Config> ParseArgs(int argc, char** argv) {
  Config cfg;

  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    auto need_value = [&](const char* name) -> std::optional<std::string> {
      if (i + 1 >= argc) {
        std::fprintf(stderr, "Missing value for %s\n", name);
        return std::nullopt;
      }
      ++i;
      return std::string(argv[i]);
    };

    if (arg == "--http-host") {
      auto v = need_value("--http-host");
      if (!v) return std::nullopt;
      cfg.http_host = *v;
    } else if (arg == "--http-port") {
      auto v = need_value("--http-port");
      if (!v) return std::nullopt;
      cfg.http_port = std::stoi(*v);
    } else if (arg == "--osc-host") {
      auto v = need_value("--osc-host");
      if (!v) return std::nullopt;
      cfg.osc_host = *v;
    } else if (arg == "--osc-port") {
      auto v = need_value("--osc-port");
      if (!v) return std::nullopt;
      cfg.osc_port = std::stoi(*v);
    } else if (arg == "--osc-recv-port") {
      auto v = need_value("--osc-recv-port");
      if (!v) return std::nullopt;
      cfg.osc_recv_port = std::stoi(*v);
    } else if (arg == "--prefix") {
      auto v = need_value("--prefix");
      if (!v) return std::nullopt;
      cfg.osc_prefix = *v;
    } else if (arg == "--static-dir") {
      auto v = need_value("--static-dir");
      if (!v) return std::nullopt;
      cfg.static_dir = *v;
    } else if (arg == "--schema") {
      auto v = need_value("--schema");
      if (!v) return std::nullopt;
      cfg.schema_path = *v;
    } else if (arg == "--bootstrap-ms") {
      auto v = need_value("--bootstrap-ms");
      if (!v) return std::nullopt;
      cfg.bootstrap_ms = std::stoi(*v);
    } else if (arg == "--refresh-ms") {
      auto v = need_value("--refresh-ms");
      if (!v) return std::nullopt;
      cfg.refresh_ms = std::max(50, std::stoi(*v));
    } else if (arg == "--refresh-chunk") {
      auto v = need_value("--refresh-chunk");
      if (!v) return std::nullopt;
      cfg.refresh_chunk = std::max(1, std::stoi(*v));
    } else if (arg == "--full-resync-cooldown-ms") {
      auto v = need_value("--full-resync-cooldown-ms");
      if (!v) return std::nullopt;
      cfg.full_resync_cooldown_ms = std::max(500, std::stoi(*v));
    } else if (arg == "--full-resync-interval-ms") {
      auto v = need_value("--full-resync-interval-ms");
      if (!v) return std::nullopt;
      cfg.full_resync_interval_ms = std::max(1000, std::stoi(*v));
    } else if (arg == "--startup-settle-ms") {
      auto v = need_value("--startup-settle-ms");
      if (!v) return std::nullopt;
      cfg.startup_settle_ms = std::max(0, std::stoi(*v));
    } else if (arg == "-h" || arg == "--help") {
      PrintUsage(argv[0]);
      return std::nullopt;
    } else {
      std::fprintf(stderr, "Unknown argument: %s\n", arg.c_str());
      PrintUsage(argv[0]);
      return std::nullopt;
    }
  }

  return cfg;
}

void UpdateSyncLocked(tr::ControlRegistry& registry, tr::SyncState* sync) {
  sync->total_controls = registry.Controls().size();
  sync->mapped_controls = registry.BoundControlIds().size();
  sync->missing_routes.clear();
  std::set<std::string> missing_seen;
  for (const auto& id : registry.MissingWritableRouteIds()) {
    if (missing_seen.insert(id).second) {
      sync->missing_routes.push_back(id);
    }
  }

  const auto& targets = registry.Targets();
  bool play_bound = false;
  if (!targets.play_global_id.empty()) {
    for (const auto& c : registry.Controls()) {
      if (c.id == targets.play_global_id && !c.address_runtime.empty()) {
        play_bound = true;
        break;
      }
    }
    if (!play_bound && missing_seen.insert(targets.play_global_id).second) {
      sync->missing_routes.push_back(targets.play_global_id);
    }
  }

  bool step_bound = false;
  if (!targets.step_idx_id.empty()) {
    for (const auto& c : registry.Controls()) {
      if (c.id == targets.step_idx_id && !c.address_runtime.empty()) {
        step_bound = true;
        break;
      }
    }
    if (!step_bound && missing_seen.insert(targets.step_idx_id).second) {
      sync->missing_routes.push_back(targets.step_idx_id);
    }
  }

  bool bpm_bound = false;
  if (!targets.bpm_global_id.empty() && registry.HasMappedRoute(targets.bpm_global_id)) {
    bpm_bound = true;
  }
  if (!bpm_bound) {
    for (const auto& id : targets.bpm_track_ids) {
      if (registry.HasMappedRoute(id)) {
        bpm_bound = true;
        break;
      }
    }
  }

  sync->blocked_virtual.clear();
  sync->blocked_virtual["transport.play"] = !play_bound;
  sync->blocked_virtual["transport.bpm"] = !bpm_bound;
  sync->status = sync->missing_routes.empty() ? "ready" : "degraded";
}

void RefreshControlRouteMapLocked(const tr::ControlRegistry& registry,
                                  std::map<std::string, std::string>* out) {
  out->clear();
  for (const auto& c : registry.Controls()) {
    if (!c.address_runtime.empty()) {
      (*out)[c.id] = c.address_runtime;
    }
  }
}

std::vector<std::string> CollectRefreshQueryAddresses(const tr::ControlRegistry& registry,
                                                      const tr::RuntimeRoutes& routes) {
  std::vector<std::string> out;
  out.reserve(registry.Controls().size() + routes.seen_runtime_addresses.size());
  std::set<std::string> seen;

  auto add_candidate = [&](const std::string& path) {
    if (path.empty()) return;
    if (seen.insert(path).second) {
      out.push_back(path);
    }
  };

  auto add_with_variants = [&](const std::string& base) {
    const auto variants = tr::BuildOscAddressVariants(base);
    for (const auto& variant : variants) {
      add_candidate(variant);
    }
  };

  for (const auto& c : registry.Controls()) {
    if (!c.address_runtime.empty()) {
      add_with_variants(c.address_runtime);
    }

    if (!c.address_json.empty() && c.address_json != c.address_runtime) {
      // Keep JSON addresses in the query set even after mapping in case runtime aliases differ for /get.
      add_with_variants(c.address_json);
    }
  }

  // Query all runtime routes already observed on OSC to recover from stale/partial mappings.
  for (const auto& runtime : routes.seen_runtime_addresses) {
    add_with_variants(runtime);
  }

  return out;
}

std::vector<std::string> CollectGateStepPriorityQueryAddresses(const tr::ControlRegistry& registry) {
  std::vector<std::string> out;
  out.reserve(160);
  std::set<std::string> seen;

  auto add_candidate = [&](const std::string& path) {
    if (path.empty()) return;
    if (seen.insert(path).second) {
      out.push_back(path);
    }
  };

  auto add_with_variants = [&](const std::string& base) {
    const auto variants = tr::BuildOscAddressVariants(base);
    for (const auto& variant : variants) {
      add_candidate(variant);
    }
  };

  for (const auto& c : registry.Controls()) {
    const bool is_step_idx =
        (c.id == "StepIdx") || (c.address_json.find("StepIdx") != std::string::npos);
    const bool is_track_enable = (c.address_json.find("/Track/Enable") != std::string::npos);
    const bool is_track_gate = (c.address_json.find("/Track/Gate/Step") != std::string::npos);
    if (!is_step_idx && !is_track_enable && !is_track_gate) {
      continue;
    }

    if (!c.address_runtime.empty()) {
      add_with_variants(c.address_runtime);
    }
    if (!c.address_json.empty() && c.address_json != c.address_runtime) {
      add_with_variants(c.address_json);
    }
  }

  return out;
}

size_t CountRouteMapChanges(const std::map<std::string, std::string>& before,
                            const std::map<std::string, std::string>& after) {
  std::set<std::string> ids;
  for (const auto& kv : before) ids.insert(kv.first);
  for (const auto& kv : after) ids.insert(kv.first);

  size_t changed = 0;
  for (const auto& id : ids) {
    const auto before_it = before.find(id);
    const auto after_it = after.find(id);

    const std::string before_route = (before_it != before.end()) ? before_it->second : "";
    const std::string after_route = (after_it != after.end()) ? after_it->second : "";
    if (before_route != after_route) {
      ++changed;
    }
  }
  return changed;
}

std::vector<std::string> CollectMappedRuntimeAddresses(const tr::ControlRegistry& registry) {
  std::vector<std::string> out;
  out.reserve(registry.Controls().size());
  for (const auto& c : registry.Controls()) {
    if (!c.address_runtime.empty()) {
      out.push_back(c.address_runtime);
    }
  }
  return out;
}

uint64_t NowMsSteady() {
  return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now().time_since_epoch())
                                   .count());
}

std::string ResolvePeripheralPrefPath() {
  const char* from_env = std::getenv("BAZZ_DEVICE_PREF_FILE");
  if (from_env && *from_env) {
    return from_env;
  }
  const char* home = std::getenv("HOME");
  if (home && *home) {
    return std::string(home) + "/.bazz-tr-device";
  }
  return ".bazz-tr-device";
}

std::string ResolveMidiMapPath() {
  const char* from_env = std::getenv("BAZZ_MIDI_MAP_FILE");
  if (from_env && *from_env) {
    return from_env;
  }
  const char* home = std::getenv("HOME");
  if (home && *home) {
    return std::string(home) + "/.bazz-tr-midi-map.json";
  }
  return ".bazz-tr-midi-map.json";
}

std::string ResolveGenrePresetsPath() {
  const char* from_env = std::getenv("BAZZ_GENRE_PRESETS_FILE");
  if (from_env && *from_env) {
    return from_env;
  }
  const char* home = std::getenv("HOME");
  if (home && *home) {
    return std::string(home) + "/.bazz-tr-genre-presets.json";
  }
  return ".bazz-tr-genre-presets.json";
}

std::string OscArgToString(const tr::OscArg& arg) {
  if (std::holds_alternative<int32_t>(arg)) {
    return std::to_string(std::get<int32_t>(arg));
  }
  if (std::holds_alternative<float>(arg)) {
    std::ostringstream os;
    os << std::get<float>(arg);
    return os.str();
  }
  if (std::holds_alternative<std::string>(arg)) {
    return "\"" + std::get<std::string>(arg) + "\"";
  }
  return std::get<bool>(arg) ? "true" : "false";
}

std::string FormatOscMessage(const tr::OscMessage& msg) {
  std::ostringstream os;
  os << msg.address;
  if (!msg.args.empty()) {
    os << " ";
    for (size_t i = 0; i < msg.args.size(); ++i) {
      if (i > 0) os << ", ";
      os << OscArgToString(msg.args[i]);
    }
  }
  return os.str();
}

bool ControlValueToBool(const tr::ControlValue& value, bool fallback = false) {
  if (std::holds_alternative<bool>(value)) {
    return std::get<bool>(value);
  }
  if (std::holds_alternative<double>(value)) {
    return std::get<double>(value) >= 0.5;
  }
  if (std::holds_alternative<std::string>(value)) {
    const std::string text = tr::ToLower(std::get<std::string>(value));
    if (text == "1" || text == "true" || text == "on") {
      return true;
    }
    if (text == "0" || text == "false" || text == "off") {
      return false;
    }
  }
  return fallback;
}

double ControlValueToDouble(const tr::ControlValue& value, double fallback = 0.0) {
  if (std::holds_alternative<double>(value)) {
    return std::get<double>(value);
  }
  if (std::holds_alternative<bool>(value)) {
    return std::get<bool>(value) ? 1.0 : 0.0;
  }
  if (std::holds_alternative<std::string>(value)) {
    try {
      return std::stod(std::get<std::string>(value));
    } catch (...) {
      return fallback;
    }
  }
  return fallback;
}

bool LookupBool(const std::map<std::string, tr::ControlValue>& state,
                const std::string& key,
                bool fallback = false) {
  const auto it = state.find(key);
  if (it == state.end()) {
    return fallback;
  }
  return ControlValueToBool(it->second, fallback);
}

double LookupDouble(const std::map<std::string, tr::ControlValue>& state,
                    const std::string& key,
                    double fallback = 0.0) {
  const auto it = state.find(key);
  if (it == state.end()) {
    return fallback;
  }
  return ControlValueToDouble(it->second, fallback);
}

bool HasAnyTrackEnabled(const std::map<std::string, tr::ControlValue>& state) {
  for (const auto& kv : state) {
    if (kv.first.find("_Track_Enable") != std::string::npos && ControlValueToBool(kv.second, false)) {
      return true;
    }
  }
  return false;
}

bool HasAnyTrackGateActive(const std::map<std::string, tr::ControlValue>& state) {
  for (const auto& kv : state) {
    if (kv.first.find("_Track_Gate_Step_") != std::string::npos &&
        ControlValueToBool(kv.second, false)) {
      return true;
    }
  }
  return false;
}

double KickEnergyDb(const std::map<std::string, tr::ControlValue>& state) {
  double peak = -120.0;
  bool found = false;
  for (int i = 0; i < 10; ++i) {
    const std::string key = "v_Kick_h_Spectrum_Band_" + std::to_string(i);
    const auto it = state.find(key);
    if (it == state.end()) {
      continue;
    }
    const double db = ControlValueToDouble(it->second, -120.0);
    peak = std::max(peak, db);
    found = true;
  }
  return found ? peak : -120.0;
}

double MasterOutDb(const std::map<std::string, tr::ControlValue>& state) {
  return LookupDouble(state, "h_OutMeter", -120.0);
}

bool ApplyKickFallbackPattern(tr::ControlRegistry& registry,
                              const tr::OscClient& osc_client,
                              std::string* error_log) {
  bool any_ok = false;
  std::string err;
  auto set_bool = [&](const std::string& id, bool value) {
    if (registry.SetValue(id, tr::ControlValue(value), osc_client, &err)) {
      any_ok = true;
      return;
    }
    if (error_log) {
      if (!error_log->empty()) {
        *error_log += "; ";
      }
      *error_log += id + ": " + err;
    }
  };

  set_bool("v_Kick_Track_Enable", true);
  for (int step = 0; step < 16; ++step) {
    const bool on = (step % 4) == 0;
    set_bool("v_Kick_Track_Gate_Step_" + std::to_string(step), on);
  }
  return any_ok;
}

void RequestFullStateSync(const Config& cfg,
                          const std::vector<std::string>& paths,
                          const tr::OscClient& osc_client) {
  if (paths.empty()) {
    return;
  }

  try {
    osc_client.Send("/xmit", {static_cast<int32_t>(2)});
  } catch (...) {
  }

  const size_t chunk = static_cast<size_t>(std::max(1, cfg.refresh_chunk));
  for (size_t i = 0; i < paths.size(); i += chunk) {
    const size_t end = std::min(i + chunk, paths.size());
    for (size_t j = i; j < end; ++j) {
      try {
        osc_client.Send("/get", {paths[j]});
      } catch (...) {
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(3));
  }

  try {
    osc_client.Send("/xmit", {static_cast<int32_t>(1)});
  } catch (...) {
  }
}

}  // namespace

int main(int argc, char** argv) {
  auto cfg_opt = ParseArgs(argc, argv);
  if (!cfg_opt.has_value()) {
    return 1;
  }
  const Config cfg = *cfg_opt;

  std::signal(SIGINT, HandleSignal);
  std::signal(SIGTERM, HandleSignal);

  try {
    tr::FaustSchema schema = tr::FaustJsonSchema::Load(cfg.schema_path);
    tr::ControlRegistry registry(schema);
    tr::RouteMatcher matcher(registry.Controls());

    tr::RuntimeRoutes routes;
    tr::SyncState sync;
    UpdateSyncLocked(registry, &sync);
    uint64_t event_seq = 0;
    std::condition_variable events_cv;
    tr::WsHub ws_hub;
    std::atomic<bool> force_full_resync {false};
    std::atomic<uint64_t> last_full_resync_ms {0};
    std::atomic<bool> mapping_ready {false};
    std::map<std::string, tr::OscMessage> bootstrap_buffer_by_address;
    std::string last_incoming_command;
    std::string last_outgoing_command;

    std::mutex app_mutex;

    tr::AppContext app;
    app.registry = &registry;
    app.mutex = &app_mutex;
    app.sync = &sync;
    app.routes = &routes;
    app.events_cv = &events_cv;
    app.event_seq = &event_seq;
    app.ws_hub = &ws_hub;
    app.force_full_resync = &force_full_resync;
    app.osc_host = cfg.osc_host;
    app.osc_port = cfg.osc_port;
    app.osc_recv_port = cfg.osc_recv_port;
    app.osc_prefix = cfg.osc_prefix;
    app.schema_path = cfg.schema_path;
    app.peripheral_pref_path = ResolvePeripheralPrefPath();
    app.midi_map_path = ResolveMidiMapPath();
    app.genre_presets_path = ResolveGenrePresetsPath();
    app.last_incoming_command = &last_incoming_command;
    app.last_outgoing_command = &last_outgoing_command;

    tr::OscClient osc_client(cfg.osc_host, cfg.osc_port);
    tr::OscReceiver osc_receiver(cfg.osc_recv_port);
    app.osc_client = &osc_client;

    osc_receiver.Start([&](const tr::OscMessage& msg) {
      std::string ws_payload;
      {
        std::lock_guard<std::mutex> lock(app_mutex);
        last_incoming_command = FormatOscMessage(msg);
        routes.seen_runtime_addresses.insert(msg.address);
        if (!mapping_ready.load(std::memory_order_acquire)) {
          // Keep the most recent bootstrap value for each address and replay it once routes are mapped.
          bootstrap_buffer_by_address[msg.address] = msg;
          return;
        }

        const auto before_state = registry.State();
        const auto before_virtual = registry.VirtualState();
        const tr::SyncState before_sync = sync;

        bool changed = registry.OnIncomingOsc(msg);
        bool mapping_changed = false;

        const auto bound = registry.BoundControlIds();
        auto maybe_id = matcher.TryMatchControlId(msg.address, bound);
        if (maybe_id.has_value()) {
          if (registry.TryBindRuntimeAddress(*maybe_id, msg.address)) {
            const auto before_routes = routes.control_to_runtime;
            RefreshControlRouteMapLocked(registry, &routes.control_to_runtime);
            const size_t route_changes =
                CountRouteMapChanges(before_routes, routes.control_to_runtime);
            if (route_changes > 0) {
              sync.mapping_revision += route_changes;
            }
            UpdateSyncLocked(registry, &sync);
            mapping_changed = true;
            force_full_resync.store(true);
            // Apply current OSC message after binding so the first value is not lost.
            changed = registry.OnIncomingOsc(msg) || changed;
          }
        }

        if (changed || mapping_changed) {
          tr::PublishDeltaLocked(app, before_state, before_virtual, before_sync, &ws_payload);
        }
      }

      if (!ws_payload.empty()) {
        tr::BroadcastWsText(app, ws_payload);
      }
    });

    osc_client.Send("/desthost", {std::string("127.0.0.1")});
    osc_client.Send("/destport", {static_cast<int32_t>(cfg.osc_recv_port)});
    // Bootstrap burst: ask Faust OSC to transmit full state so initial UI mirrors DSP.
    osc_client.Send("/xmit", {static_cast<int32_t>(2)});
    osc_client.Send("/hello", {std::string("127.0.0.1"), static_cast<int32_t>(cfg.osc_recv_port)});

    std::string listening = (cfg.http_host == "0.0.0.0")
                                ? std::to_string(cfg.http_port)
                                : (cfg.http_host + ":" + std::to_string(cfg.http_port));

    struct mg_callbacks callbacks;
    std::memset(&callbacks, 0, sizeof(callbacks));

    const std::string threads = "4";
    const std::vector<const char*> options = {
        "listening_ports", listening.c_str(),
        "document_root", cfg.static_dir.c_str(),
        "num_threads", threads.c_str(),
        "static_file_max_age", "0",
        "enable_keep_alive", "yes",
        nullptr};

    struct mg_context* ctx =
        mg_start(&callbacks, &app, const_cast<const char**>(options.data()));
    if (!ctx) {
      std::fprintf(stderr, "Failed to start CivetWeb\n");
      osc_receiver.Stop();
      return 1;
    }

    tr::RegisterApiHandlers(ctx, &app);

    std::thread bootstrap_thread([&]() {
      const auto start = std::chrono::steady_clock::now();
      while (g_running) {
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start);
        if (elapsed.count() >= cfg.bootstrap_ms) {
          break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
      }

      {
        std::lock_guard<std::mutex> lock(app_mutex);
        const auto initial_match = matcher.Match(routes.seen_runtime_addresses);
        const size_t route_changes = registry.ApplyRuntimeMapping(initial_match.control_to_runtime);
        RefreshControlRouteMapLocked(registry, &routes.control_to_runtime);
        if (route_changes > 0) {
          sync.mapping_revision += route_changes;
        }
        UpdateSyncLocked(registry, &sync);

        // Replay bootstrap OSC values after mapping so state reflects DSP values seen during startup.
        {
          const auto before_state = registry.State();
          const auto before_virtual = registry.VirtualState();
          const tr::SyncState before_sync = sync;
          bool changed = false;

          for (const auto& kv : bootstrap_buffer_by_address) {
            changed = registry.OnIncomingOsc(kv.second) || changed;
          }
          bootstrap_buffer_by_address.clear();

          if (changed) {
            std::string ws_bootstrap_delta;
            tr::PublishDeltaLocked(app, before_state, before_virtual, before_sync, &ws_bootstrap_delta);
            if (!ws_bootstrap_delta.empty()) {
              tr::BroadcastWsText(app, ws_bootstrap_delta);
            }
          }
        }

        last_full_resync_ms.store(NowMsSteady());
        mapping_ready.store(true, std::memory_order_release);
        ++event_seq;

        if (sync.mapped_controls == 0) {
          std::fprintf(stderr,
                       "[sync] Warning: mapped_controls=0 after bootstrap. "
                       "DSP may be running with xmit disabled or outport mismatch (expected OSC_RECV_PORT=%d).\n",
                       cfg.osc_recv_port);
        }
      }
      events_cv.notify_all();

      std::vector<std::string> initial_full_sync_paths;
      {
        std::lock_guard<std::mutex> lock(app_mutex);
        initial_full_sync_paths = CollectRefreshQueryAddresses(registry, routes);
      }
      RequestFullStateSync(cfg, initial_full_sync_paths, osc_client);
      if (cfg.startup_settle_ms > 0 && g_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(cfg.startup_settle_ms));
      }

      // Force transport.play ON once at the end of bootstrap to avoid silent startup.
      // This is unconditional to win races with delayed Faust state recall packets.
      std::string ws_autoplay_delta;
      bool autoplay_applied = false;
      {
        std::lock_guard<std::mutex> lock(app_mutex);
        const auto before_state = registry.State();
        const auto before_virtual = registry.VirtualState();
        const tr::SyncState before_sync = sync;

        std::string set_error;
        if (registry.SetValue("transport.play", tr::ControlValue(true), osc_client, &set_error)) {
          last_outgoing_command = "set transport.play=1";
          autoplay_applied = true;
          tr::PublishDeltaLocked(app, before_state, before_virtual, before_sync, &ws_autoplay_delta);
        } else {
          std::fprintf(stderr, "[startup] Could not auto-enable transport.play: %s\n",
                       set_error.empty() ? "unknown error" : set_error.c_str());
        }
      }

      if (autoplay_applied && !ws_autoplay_delta.empty()) {
        tr::BroadcastWsText(app, ws_autoplay_delta);
      }

      // Silent startup guard: if transport is running but no tracks are active and kick energy is silent,
      // seed a minimal kick pattern so users always hear immediate output.
      std::this_thread::sleep_for(std::chrono::seconds(5));
      std::string ws_startup_guard_delta;
      bool startup_guard_applied = false;
      {
        std::lock_guard<std::mutex> lock(app_mutex);
        if (g_running) {
          const auto before_state = registry.State();
          const auto before_virtual = registry.VirtualState();
          const tr::SyncState before_sync = sync;

          const bool engine_play = LookupBool(before_virtual, "transport.play",
                                              LookupBool(before_state, "Play", false));
          const bool any_track_enabled = HasAnyTrackEnabled(before_state);
          const bool any_gate_active = HasAnyTrackGateActive(before_state);
          const double kick_energy_db = KickEnergyDb(before_state);
          const double master_out_db = MasterOutDb(before_state);

          const bool likely_silent_output =
              (kick_energy_db < -60.0) && (master_out_db < -70.0);
          if (engine_play && (likely_silent_output || !any_track_enabled || !any_gate_active)) {
            std::string guard_errors;
            startup_guard_applied = ApplyKickFallbackPattern(registry, osc_client, &guard_errors);
            if (startup_guard_applied) {
              last_outgoing_command = "startup_guard kick 4-on-floor";
              tr::PublishDeltaLocked(app, before_state, before_virtual, before_sync,
                                     &ws_startup_guard_delta);
              std::fprintf(stderr,
                           "[startup] Applied silent-start guard: kick fallback pattern (kick_energy=%.2f dB, master_out=%.2f dB)\n",
                           kick_energy_db, master_out_db);
            } else if (!guard_errors.empty()) {
              std::fprintf(stderr, "[startup] Silent-start guard failed: %s\n", guard_errors.c_str());
            }
          }
        }
      }
      if (startup_guard_applied && !ws_startup_guard_delta.empty()) {
        tr::BroadcastWsText(app, ws_startup_guard_delta);
      }

      std::string ws_snapshot;
      {
        std::lock_guard<std::mutex> lock(app_mutex);
        last_full_resync_ms.store(NowMsSteady());
        force_full_resync.store(false);
        ++event_seq;
        ws_snapshot = tr::BuildWsSnapshotPayloadLocked(app, event_seq);
      }
      events_cv.notify_all();

      if (!ws_snapshot.empty()) {
        tr::BroadcastWsText(app, ws_snapshot);
      }
    });

    std::thread refresh_thread([&]() {
      size_t cursor = 0;
      size_t priority_cursor = 0;
      while (g_running) {
        if (!mapping_ready.load(std::memory_order_acquire)) {
          std::this_thread::sleep_for(std::chrono::milliseconds(50));
          continue;
        }

        bool do_full_resync = false;
        {
          const uint64_t now_ms = NowMsSteady();
          const uint64_t last_ms = last_full_resync_ms.load();
          bool cooldown_ok = (now_ms >= last_ms) && ((now_ms - last_ms) >= static_cast<uint64_t>(cfg.full_resync_cooldown_ms));
          bool periodic_due = (now_ms >= last_ms) &&
                              ((now_ms - last_ms) >= static_cast<uint64_t>(cfg.full_resync_interval_ms));

          bool degraded = false;
          {
            std::lock_guard<std::mutex> lock(app_mutex);
            degraded = (sync.status != "ready");
          }

          if (force_full_resync.exchange(false)) {
            do_full_resync = true;
          } else if (periodic_due) {
            do_full_resync = true;
          } else if (degraded && cooldown_ok) {
            do_full_resync = true;
          }
        }

        if (do_full_resync) {
          std::vector<std::string> paths;
          {
            std::lock_guard<std::mutex> lock(app_mutex);
            paths = CollectRefreshQueryAddresses(registry, routes);
          }
          RequestFullStateSync(cfg, paths, osc_client);
          last_full_resync_ms.store(NowMsSteady());
          std::this_thread::sleep_for(std::chrono::milliseconds(cfg.refresh_ms));
          continue;
        }

        std::vector<std::string> mapped_paths;
        std::vector<std::string> priority_paths;
        {
          std::lock_guard<std::mutex> lock(app_mutex);
          mapped_paths = CollectMappedRuntimeAddresses(registry);
          if (mapped_paths.empty()) {
            mapped_paths = CollectRefreshQueryAddresses(registry, routes);
          }
          priority_paths = CollectGateStepPriorityQueryAddresses(registry);
        }

        // Keep Gate/Step controls fresher than the full control scan to avoid stale button states.
        if (!priority_paths.empty()) {
          const size_t total = priority_paths.size();
          if (priority_cursor >= total) {
            priority_cursor %= total;
          }

          const size_t priority_chunk = std::min(static_cast<size_t>(24), total);
          for (size_t i = 0; i < priority_chunk; ++i) {
            const auto& path = priority_paths[(priority_cursor + i) % total];
            try {
              osc_client.Send("/get", {path});
            } catch (...) {
            }
          }

          priority_cursor = (priority_cursor + priority_chunk) % total;
        } else {
          priority_cursor = 0;
        }

        if (!mapped_paths.empty()) {
          const size_t total = mapped_paths.size();
          if (cursor >= total) {
            cursor %= total;
          }

          const size_t chunk = static_cast<size_t>(std::max(1, cfg.refresh_chunk));
          const size_t count = std::min(chunk, total);

          for (size_t i = 0; i < count; ++i) {
            const auto& path = mapped_paths[(cursor + i) % total];
            try {
              osc_client.Send("/get", {path});
            } catch (...) {
            }
          }

          cursor = (cursor + count) % total;
        } else {
          cursor = 0;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(cfg.refresh_ms));
      }
    });

    std::printf("Bazz TR Server listening: http://%s:%d\n", cfg.http_host.c_str(), cfg.http_port);
    std::printf("OSC out -> %s:%d\n", cfg.osc_host.c_str(), cfg.osc_port);
    std::printf("OSC in  <- 0.0.0.0:%d\n", cfg.osc_recv_port);
    std::printf("OSC refresh -> every %dms, chunk %d\n", cfg.refresh_ms, cfg.refresh_chunk);
    std::printf("Schema: %s\n", cfg.schema_path.c_str());
    std::printf("Static: %s\n", cfg.static_dir.c_str());

    while (g_running) {
      std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    mg_stop(ctx);
    if (refresh_thread.joinable()) {
      refresh_thread.join();
    }
    if (bootstrap_thread.joinable()) {
      bootstrap_thread.join();
    }
    osc_receiver.Stop();
    return 0;
  } catch (const std::exception& ex) {
    std::fprintf(stderr, "Fatal error: %s\n", ex.what());
    return 1;
  }
}
