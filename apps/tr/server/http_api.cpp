#include "http_api.hpp"

#include "mini_json.hpp"

#include <array>
#include <cmath>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <fstream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <vector>

namespace tr {
namespace {

std::string HttpReason(int status) {
  switch (status) {
    case 200: return "OK";
    case 400: return "Bad Request";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    case 500: return "Internal Server Error";
    default: return "OK";
  }
}

ControlValue JsonToValue(const Json& v);

std::string Trim(std::string text) {
  while (!text.empty() && (text.back() == '\n' || text.back() == '\r' || text.back() == ' ' || text.back() == '\t')) {
    text.pop_back();
  }
  size_t start = 0;
  while (start < text.size() && (text[start] == ' ' || text[start] == '\t')) {
    ++start;
  }
  return text.substr(start);
}

std::string ShellQuote(const std::string& text) {
  std::string out = "'";
  for (char ch : text) {
    if (ch == '\'') {
      out += "'\\''";
    } else {
      out.push_back(ch);
    }
  }
  out.push_back('\'');
  return out;
}

std::string BaseName(const std::string& path) {
  const size_t slash = path.find_last_of('/');
  if (slash == std::string::npos) {
    return path;
  }
  return path.substr(slash + 1);
}

bool EndsWith(const std::string& value, const std::string& suffix) {
  return value.size() >= suffix.size() &&
         value.compare(value.size() - suffix.size(), suffix.size(), suffix) == 0;
}

std::string ReplaceSuffix(const std::string& value, const std::string& suffix, const std::string& repl) {
  if (EndsWith(value, suffix)) {
    return value.substr(0, value.size() - suffix.size()) + repl;
  }
  return value + repl;
}

bool FileExists(const std::string& path) {
  std::ifstream f(path);
  return f.good();
}

std::string ReadTextFile(const std::string& path) {
  std::ifstream f(path);
  if (!f.good()) {
    return "";
  }
  std::ostringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

bool WriteTextFile(const std::string& path, const std::string& content) {
  std::ofstream f(path, std::ios::out | std::ios::trunc);
  if (!f.good()) {
    return false;
  }
  f << content;
  return f.good();
}

struct ExecResult {
  int exit_code = -1;
  std::string output;
};

ExecResult ExecuteCommandCapture(const std::string& command) {
  ExecResult result;
  std::array<char, 512> buf {};

  FILE* pipe = popen(command.c_str(), "r");
  if (!pipe) {
    result.output = "failed to start command";
    return result;
  }

  while (std::fgets(buf.data(), static_cast<int>(buf.size()), pipe) != nullptr) {
    result.output += buf.data();
    if (result.output.size() > 16000) {
      result.output.resize(16000);
      result.output += "\n...[truncated]";
      break;
    }
  }

  const int status = pclose(pipe);
  if (status == -1) {
    result.exit_code = -1;
  } else if (WIFEXITED(status)) {
    result.exit_code = WEXITSTATUS(status);
  } else {
    result.exit_code = status;
  }

  result.output = Trim(result.output);
  return result;
}

bool HasVcgencmdBinary() {
  static int cached = -1;
  if (cached >= 0) {
    return cached == 1;
  }
  const ExecResult check = ExecuteCommandCapture("command -v vcgencmd >/dev/null 2>&1");
  cached = (check.exit_code == 0) ? 1 : 0;
  return cached == 1;
}

std::string ReadEnvOrDefault(const char* key, const std::string& fallback) {
  const char* value = std::getenv(key);
  if (!value || !*value) {
    return fallback;
  }
  return value;
}

bool ParseBoolText(const std::string& text, bool fallback) {
  const std::string lower = tr::ToLower(Trim(text));
  if (lower == "1" || lower == "true" || lower == "yes" || lower == "on") {
    return true;
  }
  if (lower == "0" || lower == "false" || lower == "no" || lower == "off") {
    return false;
  }
  return fallback;
}

double ParseDoubleText(const std::string& text, double fallback) {
  try {
    return std::stod(Trim(text));
  } catch (...) {
    return fallback;
  }
}

bool ControlValueAsBool(const ControlValue& value, bool fallback = false) {
  if (std::holds_alternative<bool>(value)) {
    return std::get<bool>(value);
  }
  if (std::holds_alternative<double>(value)) {
    return std::get<double>(value) >= 0.5;
  }
  if (std::holds_alternative<std::string>(value)) {
    return ParseBoolText(std::get<std::string>(value), fallback);
  }
  return fallback;
}

double ControlValueAsDouble(const ControlValue& value, double fallback = 0.0) {
  if (std::holds_alternative<double>(value)) {
    return std::get<double>(value);
  }
  if (std::holds_alternative<bool>(value)) {
    return std::get<bool>(value) ? 1.0 : 0.0;
  }
  if (std::holds_alternative<std::string>(value)) {
    return ParseDoubleText(std::get<std::string>(value), fallback);
  }
  return fallback;
}

bool LookupStateBool(const std::map<std::string, ControlValue>& state,
                     const std::string& key,
                     bool fallback = false) {
  const auto it = state.find(key);
  if (it == state.end()) {
    return fallback;
  }
  return ControlValueAsBool(it->second, fallback);
}

double LookupStateDouble(const std::map<std::string, ControlValue>& state,
                         const std::string& key,
                         double fallback = 0.0) {
  const auto it = state.find(key);
  if (it == state.end()) {
    return fallback;
  }
  return ControlValueAsDouble(it->second, fallback);
}

bool IsUnsignedToken(const std::string& token) {
  if (token.empty()) {
    return false;
  }
  for (char ch : token) {
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  return true;
}

struct AlsaPcmAddress {
  bool ok = false;
  int card = 0;
  int device = 0;
};

AlsaPcmAddress ParseAlsaPcmAddress(const std::string& raw_device) {
  std::string text = Trim(raw_device);
  if (text.empty() || text == "default") {
    return {true, 0, 0};
  }

  auto parse_card_device = [](const std::string& payload, AlsaPcmAddress* out) -> bool {
    const size_t comma = payload.find(',');
    if (comma == std::string::npos) {
      if (!IsUnsignedToken(payload)) return false;
      out->ok = true;
      out->card = std::stoi(payload);
      out->device = 0;
      return true;
    }

    const std::string card = payload.substr(0, comma);
    const std::string dev = payload.substr(comma + 1);
    if (!IsUnsignedToken(card) || !IsUnsignedToken(dev)) return false;
    out->ok = true;
    out->card = std::stoi(card);
    out->device = std::stoi(dev);
    return true;
  };

  AlsaPcmAddress out;
  if (text.rfind("hw:", 0) == 0) {
    if (parse_card_device(text.substr(3), &out)) return out;
  }
  if (text.rfind("plughw:", 0) == 0) {
    if (parse_card_device(text.substr(7), &out)) return out;
  }
  const size_t colon = text.find(':');
  if (colon != std::string::npos) {
    const std::string card = text.substr(0, colon);
    const std::string dev = text.substr(colon + 1);
    if (IsUnsignedToken(card) && IsUnsignedToken(dev)) {
      out.ok = true;
      out.card = std::stoi(card);
      out.device = std::stoi(dev);
      return out;
    }
  }
  if (IsUnsignedToken(text)) {
    out.ok = true;
    out.card = std::stoi(text);
    out.device = 0;
    return out;
  }
  return out;
}

bool ReadAlsaPlaybackRunning(const AlsaPcmAddress& addr) {
  if (!addr.ok) {
    return false;
  }
  const std::string status_path = "/proc/asound/card" + std::to_string(addr.card) +
                                  "/pcm" + std::to_string(addr.device) + "p/sub0/status";
  std::ifstream f(status_path);
  if (!f.good()) {
    return false;
  }

  std::string line;
  while (std::getline(f, line)) {
    const std::string trimmed = Trim(line);
    if (trimmed.rfind("state:", 0) == 0) {
      return trimmed.find("RUNNING") != std::string::npos;
    }
  }
  return false;
}

uint64_t ReadAlsaIrqCounter(int card, bool* ok) {
  if (ok) *ok = false;
  std::ifstream f("/proc/interrupts");
  if (!f.good()) {
    return 0;
  }

  const std::string needle = "snd_hda_intel:card" + std::to_string(card);
  std::string line;
  while (std::getline(f, line)) {
    if (line.find(needle) == std::string::npos) {
      continue;
    }
    const size_t colon = line.find(':');
    if (colon == std::string::npos) {
      continue;
    }
    std::istringstream iss(line.substr(colon + 1));
    uint64_t total = 0;
    std::string token;
    while (iss >> token) {
      if (!IsUnsignedToken(token)) {
        break;
      }
      total += static_cast<uint64_t>(std::strtoull(token.c_str(), nullptr, 10));
    }
    if (ok) *ok = true;
    return total;
  }
  return 0;
}

double ReadAlsaIrqDeltaPerSec(int card) {
  struct Cache {
    std::mutex mutex;
    bool has_prev = false;
    int card = -1;
    uint64_t irq_count = 0;
    std::chrono::steady_clock::time_point ts;
    double last_delta = 0.0;
  };
  static Cache* cache = new Cache();

  bool count_ok = false;
  const uint64_t now_count = ReadAlsaIrqCounter(card, &count_ok);
  if (!count_ok) {
    return -1.0;
  }
  const auto now = std::chrono::steady_clock::now();

  std::lock_guard<std::mutex> lock(cache->mutex);
  if (!cache->has_prev || cache->card != card) {
    cache->has_prev = true;
    cache->card = card;
    cache->irq_count = now_count;
    cache->ts = now;
    cache->last_delta = 0.0;
    return cache->last_delta;
  }

  const double elapsed =
      std::chrono::duration_cast<std::chrono::duration<double>>(now - cache->ts).count();
  if (elapsed >= 0.8) {
    const uint64_t diff = (now_count >= cache->irq_count) ? (now_count - cache->irq_count) : 0;
    cache->last_delta = (elapsed > 0.0) ? (static_cast<double>(diff) / elapsed) : 0.0;
    cache->irq_count = now_count;
    cache->ts = now;
  }
  return cache->last_delta;
}

struct AudioRuntimeSnapshot {
  std::string profile;
  std::string playback;
  std::string capture;
  bool has_adc_rms = false;
  double adc_rms = -1.0;
  bool has_adc_ok = false;
  bool adc_ok = false;
};

AudioRuntimeSnapshot ReadAudioRuntimeSnapshot() {
  AudioRuntimeSnapshot snap;
  const std::string path = ReadEnvOrDefault("AUDIO_CHAIN_FILE", "");
  if (path.empty()) {
    return snap;
  }
  const std::string content = ReadTextFile(path);
  if (content.empty()) {
    return snap;
  }

  std::istringstream iss(content);
  std::string line;
  while (std::getline(iss, line)) {
    const std::string trimmed = Trim(line);
    if (trimmed.empty()) continue;
    const size_t eq = trimmed.find('=');
    if (eq == std::string::npos) continue;
    const std::string key = Trim(trimmed.substr(0, eq));
    const std::string val = Trim(trimmed.substr(eq + 1));
    if (key == "profile") {
      snap.profile = val;
    } else if (key == "playback") {
      snap.playback = val;
    } else if (key == "capture") {
      snap.capture = val;
    } else if (key == "adc_rms") {
      snap.has_adc_rms = true;
      snap.adc_rms = ParseDoubleText(val, -1.0);
    } else if (key == "adc_ok") {
      snap.has_adc_ok = true;
      snap.adc_ok = ParseBoolText(val, false);
    }
  }
  return snap;
}

struct CpuTotals {
  uint64_t total = 0;
  uint64_t idle = 0;
  bool ok = false;
};

struct MemInfoSnapshot {
  bool ok = false;
  double mem_total_mb = 0.0;
  double mem_available_mb = 0.0;
  double mem_used_mb = 0.0;
  double mem_used_pct = 0.0;
  double swap_total_mb = 0.0;
  double swap_free_mb = 0.0;
  double swap_used_mb = 0.0;
  double swap_used_pct = 0.0;
};

struct LoadAvgSnapshot {
  bool ok = false;
  double load1 = 0.0;
  double load5 = 0.0;
  double load15 = 0.0;
};

struct ThermalSnapshot {
  bool has_temp = false;
  double temp_c = 0.0;
  bool has_throttled = false;
  uint32_t throttled_bits = 0;
};

CpuTotals ReadCpuTotals() {
  std::ifstream f("/proc/stat");
  if (!f.good()) {
    return {};
  }

  std::string label;
  uint64_t user = 0;
  uint64_t nice = 0;
  uint64_t system = 0;
  uint64_t idle = 0;
  uint64_t iowait = 0;
  uint64_t irq = 0;
  uint64_t softirq = 0;
  uint64_t steal = 0;

  f >> label >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
  if (!f.good() || label != "cpu") {
    return {};
  }

  CpuTotals out;
  out.total = user + nice + system + idle + iowait + irq + softirq + steal;
  out.idle = idle + iowait;
  out.ok = out.total >= out.idle;
  return out;
}

double SampleCpuUsagePct() {
  struct CpuCache {
    std::mutex mutex;
    CpuTotals prev;
    bool has_prev = false;
    double last_pct = 0.0;
  };

  static CpuCache* cache = new CpuCache();
  const CpuTotals now = ReadCpuTotals();
  if (!now.ok) {
    return -1.0;
  }

  std::lock_guard<std::mutex> lock(cache->mutex);
  if (!cache->has_prev) {
    cache->prev = now;
    cache->has_prev = true;
    return -1.0;
  }

  const uint64_t total_delta = (now.total >= cache->prev.total) ? (now.total - cache->prev.total) : 0;
  const uint64_t idle_delta = (now.idle >= cache->prev.idle) ? (now.idle - cache->prev.idle) : 0;
  cache->prev = now;

  if (total_delta == 0 || idle_delta > total_delta) {
    return cache->last_pct;
  }

  double usage = (static_cast<double>(total_delta - idle_delta) * 100.0) /
                 static_cast<double>(total_delta);
  usage = std::max(0.0, std::min(100.0, usage));
  cache->last_pct = usage;
  return usage;
}

MemInfoSnapshot ReadMemInfoSnapshot() {
  std::ifstream f("/proc/meminfo");
  if (!f.good()) {
    return {};
  }

  uint64_t mem_total_kb = 0;
  uint64_t mem_available_kb = 0;
  uint64_t mem_free_kb = 0;
  uint64_t swap_total_kb = 0;
  uint64_t swap_free_kb = 0;

  std::string key;
  uint64_t value = 0;
  std::string unit;
  while (f >> key >> value >> unit) {
    if (key == "MemTotal:") {
      mem_total_kb = value;
    } else if (key == "MemAvailable:") {
      mem_available_kb = value;
    } else if (key == "MemFree:") {
      mem_free_kb = value;
    } else if (key == "SwapTotal:") {
      swap_total_kb = value;
    } else if (key == "SwapFree:") {
      swap_free_kb = value;
    }
  }

  MemInfoSnapshot out;
  if (mem_total_kb == 0) {
    return out;
  }

  if (mem_available_kb == 0) {
    mem_available_kb = mem_free_kb;
  }

  const uint64_t mem_used_kb = (mem_total_kb >= mem_available_kb)
                                   ? (mem_total_kb - mem_available_kb)
                                   : 0;
  const uint64_t swap_used_kb = (swap_total_kb >= swap_free_kb)
                                    ? (swap_total_kb - swap_free_kb)
                                    : 0;

  out.ok = true;
  out.mem_total_mb = static_cast<double>(mem_total_kb) / 1024.0;
  out.mem_available_mb = static_cast<double>(mem_available_kb) / 1024.0;
  out.mem_used_mb = static_cast<double>(mem_used_kb) / 1024.0;
  out.mem_used_pct = out.mem_total_mb > 0.0 ? (out.mem_used_mb * 100.0 / out.mem_total_mb) : 0.0;
  out.swap_total_mb = static_cast<double>(swap_total_kb) / 1024.0;
  out.swap_free_mb = static_cast<double>(swap_free_kb) / 1024.0;
  out.swap_used_mb = static_cast<double>(swap_used_kb) / 1024.0;
  out.swap_used_pct = out.swap_total_mb > 0.0 ? (out.swap_used_mb * 100.0 / out.swap_total_mb) : 0.0;
  return out;
}

LoadAvgSnapshot ReadLoadAvgSnapshot() {
  std::ifstream f("/proc/loadavg");
  if (!f.good()) {
    return {};
  }

  LoadAvgSnapshot out;
  f >> out.load1 >> out.load5 >> out.load15;
  out.ok = f.good();
  return out;
}

double ReadUptimeSeconds() {
  std::ifstream f("/proc/uptime");
  if (!f.good()) {
    return -1.0;
  }
  double uptime = 0.0;
  f >> uptime;
  if (!f.good()) {
    return -1.0;
  }
  return uptime;
}

ThermalSnapshot ReadThermalSnapshot() {
  ThermalSnapshot out;
  if (!HasVcgencmdBinary()) {
    return out;
  }

  const ExecResult temp_cmd = ExecuteCommandCapture("vcgencmd measure_temp 2>/dev/null");
  if (temp_cmd.exit_code == 0 && !temp_cmd.output.empty()) {
    static const std::regex temp_re(R"(temp=([0-9]+(?:\.[0-9]+)?)'C)");
    std::smatch match;
    if (std::regex_search(temp_cmd.output, match, temp_re) && match.size() >= 2) {
      out.has_temp = true;
      out.temp_c = std::stod(match[1].str());
    }
  }

  const ExecResult throttled_cmd = ExecuteCommandCapture("vcgencmd get_throttled 2>/dev/null");
  if (throttled_cmd.exit_code == 0 && !throttled_cmd.output.empty()) {
    const size_t eq = throttled_cmd.output.find('=');
    if (eq != std::string::npos) {
      std::string raw = Trim(throttled_cmd.output.substr(eq + 1));
      if (raw.rfind("0x", 0) == 0 || raw.rfind("0X", 0) == 0) {
        raw = raw.substr(2);
      }
      if (!raw.empty()) {
        char* end = nullptr;
        errno = 0;
        const unsigned long value = std::strtoul(raw.c_str(), &end, 16);
        if (errno == 0 && end && *end == '\0') {
          out.has_throttled = true;
          out.throttled_bits = static_cast<uint32_t>(value);
        }
      }
    }
  }

  return out;
}

Json BuildSystemMetricsJson() {
  Json out = Json::MakeObject();

  const double cpu_pct = SampleCpuUsagePct();
  const MemInfoSnapshot mem = ReadMemInfoSnapshot();
  const LoadAvgSnapshot load = ReadLoadAvgSnapshot();
  const double uptime_sec = ReadUptimeSeconds();
  const ThermalSnapshot thermal = ReadThermalSnapshot();

  out.AsObject()["cpu_pct"] = Json(cpu_pct >= 0.0 ? cpu_pct : 0.0);
  out.AsObject()["cpu_ok"] = Json(cpu_pct >= 0.0);

  out.AsObject()["load1"] = Json(load.ok ? load.load1 : 0.0);
  out.AsObject()["load5"] = Json(load.ok ? load.load5 : 0.0);
  out.AsObject()["load15"] = Json(load.ok ? load.load15 : 0.0);
  out.AsObject()["load_ok"] = Json(load.ok);

  out.AsObject()["uptime_sec"] = Json(uptime_sec >= 0.0 ? uptime_sec : 0.0);
  out.AsObject()["uptime_ok"] = Json(uptime_sec >= 0.0);

  out.AsObject()["mem_total_mb"] = Json(mem.mem_total_mb);
  out.AsObject()["mem_available_mb"] = Json(mem.mem_available_mb);
  out.AsObject()["mem_used_mb"] = Json(mem.mem_used_mb);
  out.AsObject()["mem_used_pct"] = Json(mem.mem_used_pct);
  out.AsObject()["swap_total_mb"] = Json(mem.swap_total_mb);
  out.AsObject()["swap_free_mb"] = Json(mem.swap_free_mb);
  out.AsObject()["swap_used_mb"] = Json(mem.swap_used_mb);
  out.AsObject()["swap_used_pct"] = Json(mem.swap_used_pct);
  out.AsObject()["mem_ok"] = Json(mem.ok);

  out.AsObject()["temp_c"] = Json(thermal.has_temp ? thermal.temp_c : 0.0);
  out.AsObject()["temp_ok"] = Json(thermal.has_temp);
  out.AsObject()["throttled_ok"] = Json(thermal.has_throttled);
  out.AsObject()["throttled_bits"] = Json(static_cast<double>(thermal.throttled_bits));

  const bool throttled_now =
      thermal.has_throttled && ((thermal.throttled_bits & 0x1) || (thermal.throttled_bits & 0x2) ||
                                (thermal.throttled_bits & 0x4) || (thermal.throttled_bits & 0x8));
  const bool throttled_past =
      thermal.has_throttled &&
      ((thermal.throttled_bits & (1u << 16)) || (thermal.throttled_bits & (1u << 17)) ||
       (thermal.throttled_bits & (1u << 18)) || (thermal.throttled_bits & (1u << 19)));
  out.AsObject()["throttled_now"] = Json(throttled_now);
  out.AsObject()["throttled_past"] = Json(throttled_past);

  return out;
}

bool ControlValueToBool(const ControlValue& value, bool* out) {
  if (std::holds_alternative<bool>(value)) {
    *out = std::get<bool>(value);
    return true;
  }
  if (std::holds_alternative<double>(value)) {
    *out = std::get<double>(value) >= 0.5;
    return true;
  }
  if (std::holds_alternative<std::string>(value)) {
    const std::string low = ToLower(std::get<std::string>(value));
    if (low == "1" || low == "true" || low == "on") {
      *out = true;
      return true;
    }
    if (low == "0" || low == "false" || low == "off") {
      *out = false;
      return true;
    }
  }
  return false;
}

bool ControlValueToDouble(const ControlValue& value, double* out) {
  if (std::holds_alternative<double>(value)) {
    *out = std::get<double>(value);
    return true;
  }
  if (std::holds_alternative<bool>(value)) {
    *out = std::get<bool>(value) ? 1.0 : 0.0;
    return true;
  }
  if (std::holds_alternative<std::string>(value)) {
    try {
      *out = std::stod(std::get<std::string>(value));
      return true;
    } catch (...) {
      return false;
    }
  }
  return false;
}

uint64_t MonotonicRawNs() {
  timespec ts {};
  if (clock_gettime(CLOCK_MONOTONIC_RAW, &ts) == 0) {
    return static_cast<uint64_t>(ts.tv_sec) * 1000000000ull +
           static_cast<uint64_t>(ts.tv_nsec);
  }

  if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
    return static_cast<uint64_t>(ts.tv_sec) * 1000000000ull +
           static_cast<uint64_t>(ts.tv_nsec);
  }
  return 0;
}

constexpr double kNsPerMinute = 60.0 * 1000000000.0;

struct SystemClockEngineState {
  std::mutex mutex;
  bool initialized = false;
  bool playing = false;
  double bpm = 138.0;
  double beat_accum = 0.0;
  uint64_t anchor_ns = 0;

  bool has_prev_div = false;
  int64_t prev_quarter = 0;
  int64_t prev_eighth = 0;
  int64_t prev_sixteenth = 0;
  int64_t prev_ppqn24 = 0;
  int64_t prev_ppqn48 = 0;
};

SystemClockEngineState& SystemClockEngine() {
  static SystemClockEngineState* state = new SystemClockEngineState();
  return *state;
}

struct SystemClockSnapshot {
  uint64_t mono_raw_ns = 0;
  bool play = false;
  double bpm = 138.0;
  double beat_pos = 0.0;
  double bar_pos = 0.0;
  double beat_phase = 0.0;
  double bar_phase = 0.0;
  double step16_phase = 0.0;
  int64_t bar_count = 0;
  int64_t step16_index = 0;
  int64_t quarter_count = 0;
  int64_t eighth_count = 0;
  int64_t sixteenth_count = 0;
  int64_t ppqn24_count = 0;
  int64_t ppqn48_count = 0;
  bool quarter_tick = false;
  bool eighth_tick = false;
  bool sixteenth_tick = false;
  bool ppqn24_tick = false;
  bool ppqn48_tick = false;
};

void ReadTransportVirtual(const AppContext& app, bool* play, double* bpm) {
  *play = false;
  *bpm = 138.0;
  if (!app.registry) return;

  const auto& virtual_state = app.registry->VirtualState();
  auto it_play = virtual_state.find("transport.play");
  if (it_play != virtual_state.end()) {
    bool parsed = false;
    if (ControlValueToBool(it_play->second, &parsed)) {
      *play = parsed;
    }
  }

  auto it_bpm = virtual_state.find("transport.bpm");
  if (it_bpm != virtual_state.end()) {
    double parsed = 0.0;
    if (ControlValueToDouble(it_bpm->second, &parsed) && std::isfinite(parsed)) {
      *bpm = std::max(20.0, std::min(260.0, parsed));
    }
  }
}

SystemClockSnapshot SampleSystemClock(const AppContext& app) {
  SystemClockSnapshot out;
  out.mono_raw_ns = MonotonicRawNs();

  bool play = false;
  double bpm = 138.0;
  if (app.mutex) {
    std::lock_guard<std::mutex> lock(*app.mutex);
    ReadTransportVirtual(app, &play, &bpm);
  } else {
    ReadTransportVirtual(app, &play, &bpm);
  }

  auto& engine = SystemClockEngine();
  std::lock_guard<std::mutex> lock(engine.mutex);

  if (!engine.initialized) {
    engine.initialized = true;
    engine.playing = play;
    engine.bpm = bpm;
    engine.beat_accum = 0.0;
    engine.anchor_ns = out.mono_raw_ns;
    engine.has_prev_div = false;
  }

  const auto advance_beats = [&](uint64_t now_ns, double base_beats, double use_bpm, bool running, uint64_t anchor_ns) {
    if (!running || now_ns < anchor_ns) {
      return base_beats;
    }
    const double elapsed_ns = static_cast<double>(now_ns - anchor_ns);
    return base_beats + (elapsed_ns * use_bpm) / kNsPerMinute;
  };

  if (engine.playing != play || std::abs(engine.bpm - bpm) > 1e-9) {
    engine.beat_accum = advance_beats(
        out.mono_raw_ns, engine.beat_accum, engine.bpm, engine.playing, engine.anchor_ns);
    engine.anchor_ns = out.mono_raw_ns;
    engine.playing = play;
    engine.bpm = bpm;
  }

  const double beat_pos = advance_beats(
      out.mono_raw_ns, engine.beat_accum, engine.bpm, engine.playing, engine.anchor_ns);

  const auto floor_i64 = [](double value) -> int64_t {
    if (!std::isfinite(value)) return 0;
    return static_cast<int64_t>(std::floor(value + 1e-12));
  };

  const double bar_pos = beat_pos / 4.0;
  const double beat_floor = std::floor(beat_pos);
  const double bar_floor = std::floor(bar_pos);
  const double step16_abs = beat_pos * 4.0;
  const int64_t step16_abs_i = floor_i64(step16_abs);

  const int64_t quarter_count = floor_i64(beat_pos);
  const int64_t eighth_count = floor_i64(beat_pos * 2.0);
  const int64_t sixteenth_count = floor_i64(step16_abs);
  const int64_t ppqn24_count = floor_i64(beat_pos * 24.0);
  const int64_t ppqn48_count = floor_i64(beat_pos * 48.0);

  bool quarter_tick = false;
  bool eighth_tick = false;
  bool sixteenth_tick = false;
  bool ppqn24_tick = false;
  bool ppqn48_tick = false;
  if (engine.has_prev_div) {
    quarter_tick = quarter_count != engine.prev_quarter;
    eighth_tick = eighth_count != engine.prev_eighth;
    sixteenth_tick = sixteenth_count != engine.prev_sixteenth;
    ppqn24_tick = ppqn24_count != engine.prev_ppqn24;
    ppqn48_tick = ppqn48_count != engine.prev_ppqn48;
  } else {
    engine.has_prev_div = true;
  }

  engine.prev_quarter = quarter_count;
  engine.prev_eighth = eighth_count;
  engine.prev_sixteenth = sixteenth_count;
  engine.prev_ppqn24 = ppqn24_count;
  engine.prev_ppqn48 = ppqn48_count;

  int64_t step16_index = step16_abs_i % 16;
  if (step16_index < 0) step16_index += 16;

  out.play = play;
  out.bpm = bpm;
  out.beat_pos = beat_pos;
  out.bar_pos = bar_pos;
  out.beat_phase = beat_pos - beat_floor;
  out.bar_phase = bar_pos - bar_floor;
  out.step16_phase = step16_abs - std::floor(step16_abs);
  out.bar_count = floor_i64(bar_pos);
  out.step16_index = step16_index;
  out.quarter_count = quarter_count;
  out.eighth_count = eighth_count;
  out.sixteenth_count = sixteenth_count;
  out.ppqn24_count = ppqn24_count;
  out.ppqn48_count = ppqn48_count;
  out.quarter_tick = quarter_tick;
  out.eighth_tick = eighth_tick;
  out.sixteenth_tick = sixteenth_tick;
  out.ppqn24_tick = ppqn24_tick;
  out.ppqn48_tick = ppqn48_tick;
  return out;
}

std::string ResolvePeripheralPrefPath(const AppContext& app) {
  if (!app.peripheral_pref_path.empty()) {
    return app.peripheral_pref_path;
  }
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

std::string ReadPreferredPeripheral(const AppContext& app) {
  const std::string pref = Trim(ReadTextFile(ResolvePeripheralPrefPath(app)));
  if (!pref.empty()) {
    return pref;
  }
  const char* env = std::getenv("ALSA_DEVICE");
  return (env && *env) ? std::string(env) : "";
}

std::string DeriveDspPathFromSchema(const std::string& schema_path) {
  if (schema_path.empty()) {
    return "";
  }
  if (EndsWith(schema_path, ".json")) {
    return schema_path.substr(0, schema_path.size() - 5);
  }
  return schema_path;
}

std::string DefaultCppPathForDsp(const std::string& dsp_path) {
  const std::string base = ReplaceSuffix(BaseName(dsp_path), ".dsp", ".cpp");
  return "/tmp/" + base;
}

std::string ValueForCommandText(const ControlValue& value) {
  if (std::holds_alternative<bool>(value)) {
    return std::get<bool>(value) ? "true" : "false";
  }
  if (std::holds_alternative<double>(value)) {
    std::ostringstream os;
    os << std::get<double>(value);
    return os.str();
  }
  return std::get<std::string>(value);
}

std::string FormatSetCommandText(const std::string& id, const ControlValue& value) {
  return "set " + id + "=" + ValueForCommandText(value);
}

std::string FormatBatchCommandText(const Json::Array& commands) {
  size_t count = 0;
  std::vector<std::string> preview;
  preview.reserve(3);

  for (const auto& cmd : commands) {
    if (!cmd.IsObject() || !cmd.Has("id") || !cmd.At("id").IsString() || !cmd.Has("value")) {
      continue;
    }
    const std::string id = cmd.At("id").AsString();
    const ControlValue value = JsonToValue(cmd.At("value"));
    ++count;
    if (preview.size() < 3) {
      preview.push_back(id + "=" + ValueForCommandText(value));
    }
  }

  std::ostringstream os;
  os << "batch n=" << count;
  if (!preview.empty()) {
    os << " [";
    for (size_t i = 0; i < preview.size(); ++i) {
      if (i > 0) os << ", ";
      os << preview[i];
    }
    if (count > preview.size()) {
      os << ", ...";
    }
    os << "]";
  }
  return os.str();
}

std::string OscArgToString(const OscArg& arg) {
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

Json BuildPeripheralsJson(const AppContext& app) {
  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["selected"] = Json(ReadPreferredPeripheral(app));
  out.AsObject()["pref_path"] = Json(ResolvePeripheralPrefPath(app));

  const ExecResult cmd = ExecuteCommandCapture("aplay -l 2>&1");
  Json devices = Json::MakeArray();
  Json warnings = Json::MakeArray();

  const std::regex device_re(
      R"(^card\s+([0-9]+):\s*([^\[]+)\s*\[([^\]]+)\],\s*device\s+([0-9]+):\s*([^\[]+)\s*\[([^\]]+)\])");
  std::istringstream lines(cmd.output);
  std::string line;
  while (std::getline(lines, line)) {
    std::smatch match;
    if (std::regex_search(line, match, device_re)) {
      const std::string card_num = match[1].str();
      const std::string card_short = Trim(match[2].str());
      const std::string card_label = Trim(match[3].str());
      const std::string dev_num = match[4].str();
      const std::string dev_short = Trim(match[5].str());
      const std::string dev_label = Trim(match[6].str());

      Json item = Json::MakeObject();
      item.AsObject()["id"] = Json("hw:" + card_num + "," + dev_num);
      item.AsObject()["card"] = Json(std::stod(card_num));
      item.AsObject()["device"] = Json(std::stod(dev_num));
      item.AsObject()["name"] = Json(card_label + " / " + dev_label);
      item.AsObject()["card_short"] = Json(card_short);
      item.AsObject()["device_short"] = Json(dev_short);
      item.AsObject()["raw"] = Json(Trim(line));
      devices.PushBack(item);
      continue;
    }
    if (line.find("aplay:") != std::string::npos || line.find("no soundcards") != std::string::npos) {
      warnings.PushBack(Json(Trim(line)));
    }
  }

  out.AsObject()["devices"] = devices;
  out.AsObject()["warnings"] = warnings;
  out.AsObject()["scan_ok"] = Json(cmd.exit_code == 0);
  out.AsObject()["scan_exit_code"] = Json(static_cast<double>(cmd.exit_code));
  return out;
}

struct MidiCcEvent {
  std::string source_port;
  int channel = 0;
  int controller = 0;
  int value = 0;
  std::string source_key;
  std::string text;
};

struct MidiBridgeState {
  struct HidAxisRange {
    int min_value = 127;
    int max_value = 0;
    bool seen = false;
  };

  std::mutex mutex;
  AppContext* app = nullptr;
  pid_t child_pid = -1;
  std::thread reader_thread;
  bool running = false;
  bool config_loaded = false;
  std::string config_path;
  std::string selected_port;
  std::string last_event;
  std::string last_source;
  std::string learning_control_id;
  std::map<std::string, std::string> source_to_control;
  std::map<std::string, int> source_last_value;
  std::map<std::string, HidAxisRange> hid_axis_ranges;
};

MidiBridgeState& MidiBridge() {
  static MidiBridgeState* bridge = new MidiBridgeState();
  return *bridge;
}

std::string ResolveMidiMapPath(const AppContext* app);
bool StartMidiMonitor(AppContext& app, const std::string& port, std::string* error);

void SaveMidiConfigLocked(MidiBridgeState& midi) {
  if (midi.config_path.empty()) {
    return;
  }

  Json root = Json::MakeObject();
  root.AsObject()["selected_port"] = Json(midi.selected_port);
  Json mappings = Json::MakeObject();
  for (const auto& kv : midi.source_to_control) {
    mappings.AsObject()[kv.first] = Json(kv.second);
  }
  root.AsObject()["mappings"] = mappings;
  WriteTextFile(midi.config_path, root.Dump());
}

void EnsureMidiConfigLoaded(AppContext* app) {
  auto& midi = MidiBridge();

  bool should_autostart = false;
  std::string autostart_port;
  AppContext* autostart_app = nullptr;
  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    if (app) {
      midi.app = app;
    }
    if (!midi.config_loaded) {
      midi.config_path = ResolveMidiMapPath(app);
      midi.config_loaded = true;
      const std::string raw = ReadTextFile(midi.config_path);
      if (!raw.empty()) {
        try {
          Json parsed = Json::Parse(raw);
          if (parsed.IsObject()) {
            if (parsed.Has("selected_port") && parsed.At("selected_port").IsString()) {
              midi.selected_port = Trim(parsed.At("selected_port").AsString());
            }
            if (parsed.Has("mappings") && parsed.At("mappings").IsObject()) {
              midi.source_to_control.clear();
              for (const auto& kv : parsed.At("mappings").AsObject()) {
                if (kv.second.IsString()) {
                  midi.source_to_control[kv.first] = kv.second.AsString();
                }
              }
            }
          }
        } catch (...) {
        }
      }
    }

    if (midi.app && !midi.selected_port.empty() && !midi.running) {
      should_autostart = true;
      autostart_port = midi.selected_port;
      autostart_app = midi.app;
    }
  }

  if (should_autostart && autostart_app) {
    std::string error;
    StartMidiMonitor(*autostart_app, autostart_port, &error);
  }
}

std::string ResolveF1BridgeScriptPath() {
  const char* from_env = std::getenv("F1_BRIDGE_SCRIPT");
  if (from_env && *from_env) {
    return from_env;
  }
  return "/home/motaz/Documents/midi_led.py";
}

std::string ResolveHidBridgeScriptPath() {
  const char* from_env = std::getenv("HID_BRIDGE_SCRIPT");
  if (from_env && *from_env) {
    return from_env;
  }
  return "/home/motaz/faust_projects/sintetizador/bazz/apps/tr/server/hid_bridge.py";
}

std::string ResolveMidiMapPath(const AppContext* app) {
  if (app && !app->midi_map_path.empty()) {
    return app->midi_map_path;
  }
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

std::string ResolveGenrePresetsPath(const AppContext* app) {
  if (app && !app->genre_presets_path.empty()) {
    return app->genre_presets_path;
  }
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

std::string FindHidrawByVidPid(const std::string& vid_hex, const std::string& pid_hex) {
  const std::string vid = ToLower(Trim(vid_hex));
  const std::string pid = ToLower(Trim(pid_hex));
  if (vid.empty() || pid.empty()) return "";

  const ExecResult hidraw_cmd = ExecuteCommandCapture("ls -1 /dev/hidraw* 2>/dev/null");
  std::istringstream lines(hidraw_cmd.output);
  std::string line;
  while (std::getline(lines, line)) {
    const std::string device = Trim(line);
    if (device.empty() || device.find("/dev/hidraw") != 0) continue;

    const ExecResult udev_cmd = ExecuteCommandCapture(
        "udevadm info --query=property --name=" + ShellQuote(device) + " 2>/dev/null");
    std::string dev_vid;
    std::string dev_pid;
    std::istringstream props(udev_cmd.output);
    std::string prop_line;
    while (std::getline(props, prop_line)) {
      const std::string t = Trim(prop_line);
      const size_t eq = t.find('=');
      if (eq == std::string::npos) continue;
      const std::string key = t.substr(0, eq);
      const std::string value = ToLower(Trim(t.substr(eq + 1)));
      if (key == "ID_VENDOR_ID") dev_vid = value;
      if (key == "ID_MODEL_ID") dev_pid = value;
    }

    if (dev_vid == vid && dev_pid == pid) {
      return device;
    }
  }
  return "";
}

std::optional<MidiCcEvent> ParseMidiCcEventLine(const std::string& line) {
  static const std::regex cc_re(
      R"(^\s*([0-9]+:[0-9]+)\s+Control change\s+([0-9]+),\s*controller\s+([0-9]+),\s*value\s+([0-9]+).*)",
      std::regex::icase);
  std::smatch m;
  if (!std::regex_search(line, m, cc_re)) {
    return std::nullopt;
  }

  MidiCcEvent ev;
  ev.source_port = m[1].str();
  ev.channel = std::max(0, std::min(15, std::stoi(m[2].str())));
  ev.controller = std::max(0, std::min(127, std::stoi(m[3].str())));
  ev.value = std::max(0, std::min(127, std::stoi(m[4].str())));
  ev.source_key = "cc:" + std::to_string(ev.channel) + ":" + std::to_string(ev.controller);
  ev.text = "MIDI " + ev.source_port + " ch=" + std::to_string(ev.channel) +
            " cc=" + std::to_string(ev.controller) + " value=" + std::to_string(ev.value);
  return ev;
}

std::optional<MidiCcEvent> ParseMidiNoteEventLine(const std::string& line) {
  static const std::regex note_re(
      R"(^\s*([0-9]+:[0-9]+)\s+Note\s+(on|off)\s+([0-9]+),\s*note\s+([0-9]+),\s*velocity\s+([0-9]+).*)",
      std::regex::icase);
  std::smatch m;
  if (!std::regex_search(line, m, note_re)) {
    return std::nullopt;
  }

  MidiCcEvent ev;
  ev.source_port = m[1].str();
  const std::string kind = ToLower(m[2].str());
  ev.channel = std::max(0, std::min(15, std::stoi(m[3].str())));
  const int note = std::max(0, std::min(127, std::stoi(m[4].str())));
  const int velocity = std::max(0, std::min(127, std::stoi(m[5].str())));
  ev.controller = note;
  ev.value = (kind == "off") ? 0 : velocity;
  ev.source_key = "note:" + std::to_string(ev.channel) + ":" + std::to_string(note);
  ev.text = "MIDI " + ev.source_port + " ch=" + std::to_string(ev.channel) +
            " note=" + std::to_string(note) + " value=" + std::to_string(ev.value);
  return ev;
}

std::optional<MidiCcEvent> ParseHidBridgeEventLine(const std::string& line) {
  // HID bridge prints:
  //   "<id> <val>    TX: ..."
  // or
  //   "hid:/dev/hidrawX <id> <val>    TX: ..."
  static const std::regex hid_re(R"(^\s*(?:(hid:[^\s]+)\s+)?([0-9]+)\s+([0-9]+)\s+TX:\s+.*$)");
  std::smatch m;
  if (!std::regex_search(line, m, hid_re)) {
    return std::nullopt;
  }

  MidiCcEvent ev;
  ev.source_port = m[1].matched ? m[1].str() : "hid:bridge";
  ev.channel = 0;
  ev.controller = std::max(0, std::min(127, std::stoi(m[2].str())));
  ev.value = std::max(0, std::min(127, std::stoi(m[3].str())));
  ev.source_key = "cc:" + std::to_string(ev.channel) + ":" + std::to_string(ev.controller);
  ev.text = "HID " + ev.source_port + " cc=" + std::to_string(ev.controller) +
            " value=" + std::to_string(ev.value);
  return ev;
}

const ControlDef* FindControlById(const AppContext& app, const std::string& id) {
  for (const auto& c : app.registry->Controls()) {
    if (c.id == id) {
      return &c;
    }
  }
  return nullptr;
}

bool IsVirtualMidiTarget(const std::string& id) {
  return id == "transport.play" || id == "transport.bpm";
}

bool IsUiActionTarget(const std::string& id) {
  return id.rfind("ui.genre.", 0) == 0 || id.rfind("ui.stage.", 0) == 0;
}

bool IsVocalKeyTarget(const std::string& id) {
  return id == "vocal.key.a" || id == "vocal.key.e" || id == "vocal.key.i" ||
         id == "vocal.key.o" || id == "vocal.key.u";
}

bool IsMixerLevelTarget(const std::string& id) {
  return id == "Kick" || id == "SubBass" || id == "CatSub" || id == "HatClosed" ||
         id == "HatOpen" || id == "Bubble" || id == "Cricket" || id == "Bird" ||
         id == "Vocal" || id == "Master";
}

bool IsHatMixerTarget(const std::string& id) {
  return id == "HatClosed" || id == "HatOpen";
}

double VocalKeyTargetValue(const std::string& id) {
  if (id == "vocal.key.a") return 0.170;
  if (id == "vocal.key.e") return 0.630;
  if (id == "vocal.key.i") return 1.520;
  if (id == "vocal.key.o") return 3.420;
  return 3.930;
}

std::string FindVocalVowelControlId(const AppContext& app) {
  for (const auto& c : app.registry->Controls()) {
    if (!c.rw) continue;
    const std::string blob =
        ToLower(c.id + " " + c.label + " " + c.shortname + " " + c.address_json + " " + c.track);
    const bool looks_vocal = (c.track == "Vocal") || (blob.find("/vocal/") != std::string::npos);
    if (!looks_vocal) continue;
    if (blob.find("vowel") != std::string::npos) {
      return c.id;
    }
  }
  return "";
}

ControlValue ControlValueFromMidi(const ControlDef& c, int midi_value) {
  const int v = std::max(0, std::min(127, midi_value));
  if (c.kind == ControlKind::kBool) {
    return ControlValue(v >= 64);
  }

  const double norm = static_cast<double>(v) / 127.0;
  double mapped = c.min_value + (c.max_value - c.min_value) * norm;
  if (c.kind == ControlKind::kInt) {
    mapped = std::round(mapped);
  }
  return ControlValue(mapped);
}

ControlValue VirtualControlValueFromMidi(const std::string& id, int midi_value) {
  const int v = std::max(0, std::min(127, midi_value));
  if (id == "transport.play") {
    return ControlValue(v >= 64);
  }
  const double norm = static_cast<double>(v) / 127.0;
  return ControlValue(20.0 + 240.0 * norm);
}

void ApplyMidiCcEvent(const MidiCcEvent& ev) {
  auto& midi = MidiBridge();
  AppContext* app = nullptr;
  std::string mapped_control_id;
  bool learned_now = false;
  bool duplicate_hid_value = false;
  bool applied = false;
  int effective_midi_value = std::max(0, std::min(127, ev.value));
  std::string apply_error;
  std::string applied_value;

  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    const bool learning = !midi.learning_control_id.empty();
    const bool is_hid_source = ev.source_port.rfind("hid:", 0) == 0;
    if (is_hid_source && !learning) {
      const auto it_prev = midi.source_last_value.find(ev.source_key);
      if (it_prev != midi.source_last_value.end() && it_prev->second == ev.value) {
        duplicate_hid_value = true;
      } else {
        midi.source_last_value[ev.source_key] = ev.value;
      }
    }

    midi.last_event = ev.text;
    midi.last_source = ev.source_key;
    app = midi.app;

    if (!midi.learning_control_id.empty()) {
      midi.source_to_control[ev.source_key] = midi.learning_control_id;
      mapped_control_id = midi.learning_control_id;
      midi.learning_control_id.clear();
      learned_now = true;
      SaveMidiConfigLocked(midi);
    } else {
      auto it = midi.source_to_control.find(ev.source_key);
      if (it != midi.source_to_control.end()) {
        mapped_control_id = it->second;
      }
    }

    // HID F1 axes can sometimes arrive with truncated ranges (device mode/calibration).
    // Auto-calibrate to observed min/max only for mixer level targets.
    const bool hid_for_calibration = ev.source_port.rfind("hid:", 0) == 0;
    const bool is_hid_axis = ev.controller >= 30 && ev.controller <= 37;
    if (hid_for_calibration && is_hid_axis && IsMixerLevelTarget(mapped_control_id)) {
      auto& range = midi.hid_axis_ranges[ev.source_key];
      if (!range.seen) {
        range.min_value = effective_midi_value;
        range.max_value = effective_midi_value;
        range.seen = true;
      } else {
        range.min_value = std::min(range.min_value, effective_midi_value);
        range.max_value = std::max(range.max_value, effective_midi_value);
      }

      const int span = range.max_value - range.min_value;
      if (span >= 8) {
        const double norm = static_cast<double>(effective_midi_value - range.min_value) /
                            static_cast<double>(span);
        effective_midi_value = static_cast<int>(std::lround(norm * 127.0));
        effective_midi_value = std::max(0, std::min(127, effective_midi_value));
        if (effective_midi_value <= 2) effective_midi_value = 0;
        if (effective_midi_value >= 125) effective_midi_value = 127;
      }
    }

    // Some F1 units report a truncated low-end on hat controls.
    // Force a practical mute zone near the bottom so hats can reach -60 dB reliably.
    if (IsHatMixerTarget(mapped_control_id)) {
      if (effective_midi_value <= 40) effective_midi_value = 0;
      if (effective_midi_value >= 124) effective_midi_value = 127;
    }
  }

  if (duplicate_hid_value) {
    return;
  }

  if (!app || !app->registry || !app->osc_client || !app->mutex) {
    return;
  }

  std::string ws_payload;
  std::string midi_ws_payload;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_incoming_command) {
      *app->last_incoming_command = ev.text;
    }

    if (mapped_control_id.empty()) {
      if (learned_now && app->last_outgoing_command) {
        *app->last_outgoing_command = "midi.learned " + ev.source_key;
      }
    } else {
      const ControlDef* control = FindControlById(*app, mapped_control_id);
      std::string target_id = mapped_control_id;
      ControlValue explicit_value;
      bool has_explicit_value = false;
      const bool is_ui_action = IsUiActionTarget(mapped_control_id);

      if (IsVocalKeyTarget(mapped_control_id)) {
        target_id = FindVocalVowelControlId(*app);
        if (target_id.empty()) {
          apply_error = "vocal-vowel-control-not-found";
        } else {
          control = FindControlById(*app, target_id);
          explicit_value = ControlValue(VocalKeyTargetValue(mapped_control_id));
          has_explicit_value = true;
        }
      }

      if (is_ui_action) {
        applied = true;
        applied_value = std::to_string(ev.value);
        if (app->last_outgoing_command) {
          *app->last_outgoing_command =
              "midi.ui " + ev.source_key + " -> " + mapped_control_id + "=" + applied_value;
        }
      } else if (!control && !IsVirtualMidiTarget(target_id)) {
        if (apply_error.empty()) {
          apply_error = "missing-control";
        }
        if (app->last_outgoing_command) {
          *app->last_outgoing_command = "midi.map missing-control " + mapped_control_id;
        }
      } else {
        const auto before_state = app->registry->State();
        const auto before_virtual = app->registry->VirtualState();
        const SyncState before_sync = *app->sync;

        const ControlValue value = has_explicit_value
                                       ? explicit_value
                                       : (control ? ControlValueFromMidi(*control, effective_midi_value)
                                                  : VirtualControlValueFromMidi(target_id, effective_midi_value));
        std::string error;
        if (app->registry->SetValue(target_id, value, *app->osc_client, &error)) {
          applied = true;
          applied_value = ValueForCommandText(value);
          if (app->last_outgoing_command) {
            *app->last_outgoing_command =
                "midi " + ev.source_key + " -> " + mapped_control_id + "=" + applied_value;
          }
          tr::PublishDeltaLocked(*app, before_state, before_virtual, before_sync, &ws_payload);
        } else {
          apply_error = error;
          if (app->last_outgoing_command) {
            *app->last_outgoing_command = "midi.error " + mapped_control_id + ": " + error;
          }
        }
      }
    }

    Json midi_msg = Json::MakeObject();
    midi_msg.AsObject()["type"] = Json("midi");
    midi_msg.AsObject()["text"] = Json(ev.text);
    midi_msg.AsObject()["source_port"] = Json(ev.source_port);
    midi_msg.AsObject()["source_key"] = Json(ev.source_key);
    midi_msg.AsObject()["controller"] = Json(static_cast<double>(ev.controller));
    midi_msg.AsObject()["value"] = Json(static_cast<double>(ev.value));
    midi_msg.AsObject()["effective_value"] = Json(static_cast<double>(effective_midi_value));
    midi_msg.AsObject()["mapped_control_id"] = Json(mapped_control_id);
    midi_msg.AsObject()["learned"] = Json(learned_now);
    midi_msg.AsObject()["applied"] = Json(applied);
    midi_msg.AsObject()["applied_value"] = Json(applied_value);
    midi_msg.AsObject()["error"] = Json(apply_error);
    midi_ws_payload = midi_msg.Dump();
  }

  if (!ws_payload.empty()) {
    tr::BroadcastWsText(*app, ws_payload);
  }
  if (!midi_ws_payload.empty()) {
    tr::BroadcastWsText(*app, midi_ws_payload);
  }
}

void MidiReaderLoop(int read_fd, pid_t pid) {
  FILE* fp = fdopen(read_fd, "r");
  if (!fp) {
    close(read_fd);
    return;
  }

  std::array<char, 512> buf {};
  while (std::fgets(buf.data(), static_cast<int>(buf.size()), fp) != nullptr) {
    const std::string line = Trim(std::string(buf.data()));
    if (line.empty()) continue;

    auto ev = ParseMidiCcEventLine(line);
    if (!ev.has_value()) {
      ev = ParseMidiNoteEventLine(line);
    }
    if (!ev.has_value()) {
      ev = ParseHidBridgeEventLine(line);
    }
    if (!ev.has_value()) {
      continue;
    }
    ApplyMidiCcEvent(*ev);
  }

  fclose(fp);

  auto& midi = MidiBridge();
  std::lock_guard<std::mutex> lock(midi.mutex);
  if (midi.child_pid == pid) {
    midi.child_pid = -1;
    midi.running = false;
  }
}

void StopMidiMonitor() {
  auto& midi = MidiBridge();
  pid_t pid = -1;
  std::thread reader;

  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    pid = midi.child_pid;
    midi.child_pid = -1;
    midi.running = false;
    if (midi.reader_thread.joinable()) {
      reader = std::move(midi.reader_thread);
    }
  }

  if (pid > 0) {
    kill(pid, SIGTERM);
    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
    }
  }

  if (reader.joinable()) {
    reader.join();
  }
}

bool StartMidiMonitor(AppContext& app, const std::string& port, std::string* error) {
  StopMidiMonitor();

  int pipe_fd[2];
  if (pipe(pipe_fd) != 0) {
    if (error) *error = "failed to create pipe";
    return false;
  }

  const bool use_f1_hid = (port == "hid:f1");
  const bool use_generic_hid = (port.rfind("hid:/dev/hidraw", 0) == 0);
  std::smatch vidpid_match;
  const bool use_vidpid_hid =
      std::regex_match(port, vidpid_match, std::regex(R"(^hid:vidpid:([0-9A-Fa-f]{4}):([0-9A-Fa-f]{4})$)"));
  const std::string vid_hex = use_vidpid_hid ? vidpid_match[1].str() : "";
  const std::string pid_hex = use_vidpid_hid ? vidpid_match[2].str() : "";
  const std::string vidpid_hidraw = use_vidpid_hid ? FindHidrawByVidPid(vid_hex, pid_hex) : "";
  const std::string hid_device = use_generic_hid ? port.substr(4) : vidpid_hidraw;
  const std::string f1_script = ResolveF1BridgeScriptPath();
  const std::string hid_script = ResolveHidBridgeScriptPath();
  if (use_f1_hid && !FileExists(f1_script)) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "F1 bridge script not found: " + f1_script;
    return false;
  }
  if (use_generic_hid && !FileExists(hid_script)) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "HID bridge script not found: " + hid_script;
    return false;
  }
  if (use_vidpid_hid && !FileExists(hid_script)) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "HID bridge script not found: " + hid_script;
    return false;
  }
  if (use_generic_hid && hid_device.empty()) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "invalid HID port";
    return false;
  }
  if ((use_generic_hid || use_vidpid_hid) && !hid_device.empty() && access(hid_device.c_str(), R_OK) != 0) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "no read permission for " + hid_device + " (add user to input group / udev rule)";
    return false;
  }

  const pid_t pid = fork();
  if (pid < 0) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (error) *error = "failed to fork MIDI monitor";
    return false;
  }

  if (pid == 0) {
    dup2(pipe_fd[1], STDOUT_FILENO);
    dup2(pipe_fd[1], STDERR_FILENO);
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    if (use_f1_hid) {
      execlp("python3", "python3", "-u", f1_script.c_str(), static_cast<char*>(nullptr));
    } else if (use_generic_hid || (use_vidpid_hid && !hid_device.empty())) {
      execlp("python3",
             "python3",
             "-u",
             hid_script.c_str(),
             "--device",
             hid_device.c_str(),
             "--source",
             port.c_str(),
             static_cast<char*>(nullptr));
    } else if (use_vidpid_hid) {
      execlp("python3",
             "python3",
             "-u",
             hid_script.c_str(),
             "--vid",
             vid_hex.c_str(),
             "--pid",
             pid_hex.c_str(),
             "--source",
             port.c_str(),
             static_cast<char*>(nullptr));
    } else {
      execlp("stdbuf",
             "stdbuf",
             "-oL",
             "-eL",
             "aseqdump",
             "-p",
             port.c_str(),
             static_cast<char*>(nullptr));
      execlp("aseqdump", "aseqdump", "-p", port.c_str(), static_cast<char*>(nullptr));
    }
    _exit(127);
  }

  close(pipe_fd[1]);
  {
    auto& midi = MidiBridge();
    std::lock_guard<std::mutex> lock(midi.mutex);
    midi.app = &app;
    midi.child_pid = pid;
    midi.running = true;
    midi.source_last_value.clear();
    midi.hid_axis_ranges.clear();
    midi.selected_port = port;
    midi.last_event = "listening on " + port;
    midi.last_source.clear();
    midi.reader_thread = std::thread(MidiReaderLoop, pipe_fd[0], pid);
  }

  return true;
}

Json BuildMidiDevicesJson() {
  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);

  const ExecResult cmd = ExecuteCommandCapture("aseqdump -l 2>&1");
  Json devices = Json::MakeArray();
  Json warnings = Json::MakeArray();

  const std::regex row_re(R"(^\s*([0-9]+:[0-9]+)\s+(.+?)\s{2,}(.+?)\s*$)");
  std::set<std::string> seen_ports;
  auto push_device = [&](const std::string& port,
                         const std::string& client,
                         const std::string& name,
                         const std::string& label) {
    if (port.empty() || seen_ports.count(port)) return;
    seen_ports.insert(port);
    Json item = Json::MakeObject();
    item.AsObject()["port"] = Json(port);
    item.AsObject()["client"] = Json(client);
    item.AsObject()["name"] = Json(name);
    item.AsObject()["label"] = Json(label);
    devices.PushBack(item);
  };

  std::istringstream lines(cmd.output);
  std::string line;
  while (std::getline(lines, line)) {
    const std::string trimmed = Trim(line);
    if (trimmed.empty()) continue;
    if (trimmed.find("Port") != std::string::npos && trimmed.find("Client") != std::string::npos) continue;
    if (trimmed.find("Dir") != std::string::npos && trimmed.find("Port") != std::string::npos) continue;

    std::smatch m;
    if (std::regex_search(trimmed, m, row_re)) {
      const std::string port = m[1].str();
      const std::string client = Trim(m[2].str());
      const std::string name = Trim(m[3].str());
      push_device(port, client, name, client + " / " + name);
    } else if (trimmed.find("not found") != std::string::npos || trimmed.find("cannot") != std::string::npos) {
      warnings.PushBack(Json(trimmed));
    }
  }

  const ExecResult hidraw_cmd = ExecuteCommandCapture("ls -1 /dev/hidraw* 2>/dev/null");
  std::istringstream hidraw_lines(hidraw_cmd.output);
  while (std::getline(hidraw_lines, line)) {
    const std::string device = Trim(line);
    if (device.empty() || device.find("/dev/hidraw") != 0) continue;

    const ExecResult udev_cmd = ExecuteCommandCapture(
        "udevadm info --query=property --name=" + ShellQuote(device) + " 2>/dev/null");
    std::string vendor = "HID";
    std::string model = BaseName(device);
    std::istringstream props(udev_cmd.output);
    std::string prop_line;
    while (std::getline(props, prop_line)) {
      const std::string t = Trim(prop_line);
      const size_t eq = t.find('=');
      if (eq == std::string::npos) continue;
      const std::string key = t.substr(0, eq);
      const std::string value = t.substr(eq + 1);
      if (value.empty()) continue;
      if ((key == "ID_VENDOR_FROM_DATABASE" || key == "ID_VENDOR" || key == "HID_NAME") && vendor == "HID") {
        vendor = value;
      }
      if ((key == "ID_MODEL_FROM_DATABASE" || key == "ID_MODEL" || key == "HID_NAME") &&
          model == BaseName(device)) {
        model = value;
      }
    }
    push_device("hid:" + device, vendor, model, vendor + " / " + model + " (" + device + ")");
  }

  const ExecResult usb_cmd = ExecuteCommandCapture("lsusb 2>&1");
  const std::regex lsusb_re(
      R"(^Bus\s+([0-9]+)\s+Device\s+([0-9]+):\s+ID\s+([0-9A-Fa-f]{4}):([0-9A-Fa-f]{4})\s+(.+)$)");
  std::istringstream usb_lines(usb_cmd.output);
  while (std::getline(usb_lines, line)) {
    std::smatch m;
    if (!std::regex_search(line, m, lsusb_re)) continue;
    const std::string bus = m[1].str();
    const std::string dev = m[2].str();
    const std::string vid = m[3].str();
    const std::string pid = m[4].str();
    const std::string name = Trim(m[5].str());
    const std::string port = "hid:vidpid:" + ToLower(vid) + ":" + ToLower(pid);
    push_device(port,
                "USB",
                name,
                "USB / " + name + " (" + vid + ":" + pid + " bus " + bus + " dev " + dev + ")");

    if (ToLower(vid) == "17cc" && ToLower(pid) == "1120") {
      push_device("hid:f1",
                  "Native Instruments",
                  "Traktor Kontrol F1 (HID bridge)",
                  "Native Instruments / Traktor Kontrol F1 (HID bridge)");
    }
  }

  out.AsObject()["devices"] = devices;
  out.AsObject()["warnings"] = warnings;
  out.AsObject()["scan_ok"] = Json(cmd.exit_code == 0);
  out.AsObject()["scan_exit_code"] = Json(static_cast<double>(cmd.exit_code));
  return out;
}

Json BuildMidiStateJson() {
  auto& midi = MidiBridge();
  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);

  Json mappings = Json::MakeArray();
  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    out.AsObject()["running"] = Json(midi.running);
    out.AsObject()["selected_port"] = Json(midi.selected_port);
    out.AsObject()["last_event"] = Json(midi.last_event);
    out.AsObject()["last_source"] = Json(midi.last_source);
    out.AsObject()["learning_control_id"] = Json(midi.learning_control_id);
    out.AsObject()["mapping_count"] = Json(static_cast<double>(midi.source_to_control.size()));
    for (const auto& kv : midi.source_to_control) {
      Json item = Json::MakeObject();
      item.AsObject()["source"] = Json(kv.first);
      item.AsObject()["control_id"] = Json(kv.second);
      mappings.PushBack(item);
    }
  }
  out.AsObject()["mappings"] = mappings;
  return out;
}

struct MidiBridgeCleanup {
  ~MidiBridgeCleanup() {
    StopMidiMonitor();
  }
};

MidiBridgeCleanup g_midi_cleanup;

void SendJson(struct mg_connection* conn, int status, const Json& json) {
  const std::string body = json.Dump();
  const std::string reason = HttpReason(status);
  mg_printf(conn,
            "HTTP/1.1 %d %s\r\n"
            "Content-Type: application/json; charset=utf-8\r\n"
            "Content-Length: %zu\r\n"
            "Connection: close\r\n\r\n%s",
            status, reason.c_str(), body.size(), body.c_str());
}

bool SendWsText(struct mg_connection* conn, const std::string& body) {
  mg_lock_connection(conn);
  const int n = mg_websocket_write(
      conn, MG_WEBSOCKET_OPCODE_TEXT, body.data(), body.size());
  mg_unlock_connection(conn);
  return n > 0;
}

bool SendWsJson(struct mg_connection* conn, const Json& payload) {
  return SendWsText(conn, payload.Dump());
}

std::string ReadBody(struct mg_connection* conn) {
  const char* len_hdr = mg_get_header(conn, "Content-Length");
  const int len = len_hdr ? std::atoi(len_hdr) : 0;
  if (len <= 0) {
    return "{}";
  }

  std::string body;
  body.resize(static_cast<size_t>(len));

  int read_total = 0;
  while (read_total < len) {
    const int n = mg_read(conn, &body[read_total], static_cast<size_t>(len - read_total));
    if (n <= 0) break;
    read_total += n;
  }

  body.resize(static_cast<size_t>(read_total));
  return body;
}

ControlValue JsonToValue(const Json& v) {
  if (v.IsBool()) return v.AsBool();
  if (v.IsNumber()) return v.AsNumber();
  if (v.IsString()) return v.AsString();
  return std::string();
}

Json ValueToJson(const ControlValue& value) {
  if (std::holds_alternative<bool>(value)) {
    return Json(std::get<bool>(value));
  }
  if (std::holds_alternative<double>(value)) {
    return Json(std::get<double>(value));
  }
  return Json(std::get<std::string>(value));
}

std::string KindToString(ControlKind kind) {
  switch (kind) {
    case ControlKind::kBool: return "bool";
    case ControlKind::kInt: return "int";
    case ControlKind::kFloat: return "float";
  }
  return "float";
}

Json BuildSyncJson(const SyncState& sync) {
  Json obj = Json::MakeObject();
  obj.AsObject()["status"] = Json(sync.status);
  obj.AsObject()["mapped_controls"] = Json(static_cast<double>(sync.mapped_controls));
  obj.AsObject()["total_controls"] = Json(static_cast<double>(sync.total_controls));
  obj.AsObject()["mapping_revision"] = Json(static_cast<double>(sync.mapping_revision));

  Json missing = Json::MakeArray();
  for (const auto& id : sync.missing_routes) {
    missing.PushBack(Json(id));
  }
  obj.AsObject()["missing_routes"] = missing;

  Json blocked_virtual = Json::MakeObject();
  for (const auto& kv : sync.blocked_virtual) {
    blocked_virtual.AsObject()[kv.first] = Json(kv.second);
  }
  obj.AsObject()["blocked_virtual"] = blocked_virtual;
  return obj;
}

Json BuildOscJson(const AppContext& app) {
  Json osc = Json::MakeObject();
  osc.AsObject()["host"] = Json(app.osc_host);
  osc.AsObject()["port"] = Json(static_cast<double>(app.osc_port));
  osc.AsObject()["recv_port"] = Json(static_cast<double>(app.osc_recv_port));
  osc.AsObject()["prefix"] = Json(app.osc_prefix);
  return osc;
}

Json BuildSchemaJson(const AppContext& app) {
  Json root = Json::MakeObject();
  root.AsObject()["ok"] = Json(true);

  Json controls = Json::MakeArray();
  for (const auto& c : app.registry->Controls()) {
    Json item = Json::MakeObject();
    item.AsObject()["id"] = Json(c.id);
    item.AsObject()["label"] = Json(c.label);
    item.AsObject()["kind"] = Json(KindToString(c.kind));
    item.AsObject()["ui_type"] = Json(c.ui_type);
    item.AsObject()["min"] = Json(c.min_value);
    item.AsObject()["max"] = Json(c.max_value);
    item.AsObject()["step"] = Json(c.step);
    item.AsObject()["init"] = Json(c.init);
    item.AsObject()["rw"] = Json(c.rw);
    item.AsObject()["module"] = Json(c.module);
    item.AsObject()["track"] = Json(c.track);
    item.AsObject()["shortname"] = Json(c.shortname);
    item.AsObject()["address_json"] = Json(c.address_json);
    item.AsObject()["osc_in"] = Json(c.address_runtime);
    controls.PushBack(item);
  }
  root.AsObject()["controls"] = controls;

  root.AsObject()["groups"] = app.registry->Schema().groups;

  Json virtual_controls = Json::MakeArray();
  {
    Json play = Json::MakeObject();
    play.AsObject()["id"] = Json("transport.play");
    play.AsObject()["label"] = Json("Play");
    play.AsObject()["kind"] = Json("bool");
    play.AsObject()["rw"] = Json(true);
    virtual_controls.PushBack(play);

    Json bpm = Json::MakeObject();
    bpm.AsObject()["id"] = Json("transport.bpm");
    bpm.AsObject()["label"] = Json("BPM");
    bpm.AsObject()["kind"] = Json("float");
    bpm.AsObject()["min"] = Json(20.0);
    bpm.AsObject()["max"] = Json(260.0);
    bpm.AsObject()["rw"] = Json(true);
    virtual_controls.PushBack(bpm);

    Json step_idx = Json::MakeObject();
    step_idx.AsObject()["id"] = Json("transport.step_idx");
    step_idx.AsObject()["label"] = Json("StepIdx");
    step_idx.AsObject()["kind"] = Json("float");
    step_idx.AsObject()["rw"] = Json(false);
    virtual_controls.PushBack(step_idx);
  }

  root.AsObject()["virtual_controls"] = virtual_controls;

  Json virtual_bindings = Json::MakeObject();
  const auto& targets = app.registry->Targets();

  Json play = Json::MakeObject();
  Json play_targets = Json::MakeArray();
  if (!targets.play_global_id.empty()) {
    play_targets.PushBack(Json(targets.play_global_id));
  }
  play.AsObject()["targets"] = play_targets;
  virtual_bindings.AsObject()["transport.play"] = play;

  Json bpm = Json::MakeObject();
  Json bpm_targets = Json::MakeArray();
  if (!targets.bpm_global_id.empty()) {
    bpm_targets.PushBack(Json(targets.bpm_global_id));
  } else {
    for (const auto& id : targets.bpm_track_ids) {
      bpm_targets.PushBack(Json(id));
    }
  }
  bpm.AsObject()["targets"] = bpm_targets;
  virtual_bindings.AsObject()["transport.bpm"] = bpm;

  Json step_idx_binding = Json::MakeObject();
  step_idx_binding.AsObject()["source"] = Json(targets.step_idx_id);
  virtual_bindings.AsObject()["transport.step_idx"] = step_idx_binding;

  root.AsObject()["virtual_bindings"] = virtual_bindings;
  return root;
}

Json BuildStateJson(const AppContext& app, uint64_t seq) {
  Json root = Json::MakeObject();
  root.AsObject()["ok"] = Json(true);
  root.AsObject()["seq"] = Json(static_cast<double>(seq));

  Json state = Json::MakeObject();
  for (const auto& kv : app.registry->State()) {
    state.AsObject()[kv.first] = ValueToJson(kv.second);
  }
  root.AsObject()["state"] = state;

  Json virt = Json::MakeObject();
  for (const auto& kv : app.registry->VirtualState()) {
    virt.AsObject()[kv.first] = ValueToJson(kv.second);
  }
  root.AsObject()["virtual"] = virt;

  root.AsObject()["sync"] = BuildSyncJson(*app.sync);
  root.AsObject()["osc"] = BuildOscJson(app);

  return root;
}

Json BuildWsSnapshotJson(const AppContext& app, uint64_t seq) {
  Json out = Json::MakeObject();
  out.AsObject()["type"] = Json("snapshot");
  out.AsObject()["seq"] = Json(static_cast<double>(seq));

  Json state = Json::MakeObject();
  for (const auto& kv : app.registry->State()) {
    state.AsObject()[kv.first] = ValueToJson(kv.second);
  }
  out.AsObject()["state"] = state;

  Json virt = Json::MakeObject();
  for (const auto& kv : app.registry->VirtualState()) {
    virt.AsObject()[kv.first] = ValueToJson(kv.second);
  }
  out.AsObject()["virtual"] = virt;

  out.AsObject()["sync"] = BuildSyncJson(*app.sync);
  out.AsObject()["osc"] = BuildOscJson(app);
  return out;
}

Json BuildRoutesJson(const AppContext& app) {
  Json root = Json::MakeObject();
  root.AsObject()["ok"] = Json(true);

  Json map = Json::MakeObject();
  for (const auto& kv : app.routes->control_to_runtime) {
    map.AsObject()[kv.first] = Json(kv.second);
  }
  root.AsObject()["control_to_runtime"] = map;

  Json seen = Json::MakeArray();
  for (const auto& route : app.routes->seen_runtime_addresses) {
    seen.PushBack(Json(route));
  }
  root.AsObject()["seen_runtime_addresses"] = seen;

  root.AsObject()["sync"] = BuildSyncJson(*app.sync);
  return root;
}

Json BuildAudioChainJson(const AppContext& app) {
  const auto& state = app.registry->State();
  const auto& virtual_state = app.registry->VirtualState();
  const AudioRuntimeSnapshot runtime = ReadAudioRuntimeSnapshot();

  const std::string profile = runtime.profile.empty()
                                  ? ReadEnvOrDefault("AUDIO_PROFILE", "unknown")
                                  : runtime.profile;
  const std::string playback_device = runtime.playback.empty()
                                          ? ReadEnvOrDefault("ALSA_PLAYBACK_DEVICE", "hw:0,0")
                                          : runtime.playback;
  const std::string capture_device = runtime.capture.empty()
                                         ? ReadEnvOrDefault("ALSA_CAPTURE_DEVICE", "hw:0,0")
                                         : runtime.capture;

  const bool engine_play =
      LookupStateBool(virtual_state, "transport.play", LookupStateBool(state, "Play", false));
  const double step_idx =
      LookupStateDouble(virtual_state, "transport.step_idx", LookupStateDouble(state, "StepIdx", 0.0));

  double kick_energy_db = -120.0;
  bool kick_found = false;
  for (int i = 0; i < 10; ++i) {
    const std::string id = "v_Kick_h_Spectrum_Band_" + std::to_string(i);
    const auto it = state.find(id);
    if (it == state.end()) {
      continue;
    }
    const double band_db = ControlValueAsDouble(it->second, -120.0);
    kick_energy_db = std::max(kick_energy_db, band_db);
    kick_found = true;
  }
  if (!kick_found) {
    kick_energy_db = -120.0;
  }

  double master_out_db = -120.0;
  bool master_meter_found = false;
  for (const auto& kv : state) {
    if (kv.first.find("OutMeter") == std::string::npos) {
      continue;
    }
    master_out_db = std::max(master_out_db, ControlValueAsDouble(kv.second, -120.0));
    master_meter_found = true;
  }
  if (!master_meter_found) {
    master_out_db = -120.0;
  }

  bool any_track_enabled = false;
  bool any_gate_active = false;
  for (const auto& kv : state) {
    if (kv.first.find("_Track_Enable") != std::string::npos && ControlValueAsBool(kv.second, false)) {
      any_track_enabled = true;
    }
    if (kv.first.find("_Track_Gate_Step_") != std::string::npos && ControlValueAsBool(kv.second, false)) {
      any_gate_active = true;
    }
  }
  const bool analyzer_enabled = LookupStateBool(state, "v_Analyzer_Enable", false);

  double adc_capture_rms = runtime.has_adc_rms
                               ? runtime.adc_rms
                               : ParseDoubleText(ReadEnvOrDefault("ADC_PREFLIGHT_RMS", "-1"), -1.0);
  bool adc_capture_ok = runtime.has_adc_ok
                            ? runtime.adc_ok
                            : ParseBoolText(ReadEnvOrDefault("ADC_PREFLIGHT_OK", "0"), false);

  const AlsaPcmAddress playback_addr = ParseAlsaPcmAddress(playback_device);
  const bool alsa_stream_running =
      playback_addr.ok ? ReadAlsaPlaybackRunning(playback_addr) : true;
  const double alsa_irq_delta_1s =
      playback_addr.ok ? ReadAlsaIrqDeltaPerSec(playback_addr.card) : -1.0;

  const bool profile_requires_adc = tr::ToLower(profile) == "analog_adc";
  const bool sequencer_expected_to_sound = any_track_enabled && any_gate_active;
  bool energy_ok = true;
  if (engine_play) {
    if (analyzer_enabled) {
      energy_ok = kick_energy_db > -60.0;
    } else {
      energy_ok = sequencer_expected_to_sound;
    }
  }
  const bool irq_ok = playback_addr.ok ? (alsa_irq_delta_1s > 0.0) : true;
  const bool adc_required_ok = (!profile_requires_adc) || adc_capture_ok;
  const bool output_ok = alsa_stream_running && irq_ok;

  std::string status = "ready";
  if (!alsa_stream_running || !irq_ok) {
    status = "error";
  } else if (!energy_ok || !adc_required_ok) {
    status = "degraded";
  }

  Json out = Json::MakeObject();
  out.AsObject()["status"] = Json(status);
  out.AsObject()["engine_play"] = Json(engine_play);
  out.AsObject()["step_idx"] = Json(step_idx);
  out.AsObject()["kick_energy_db"] = Json(kick_energy_db);
  out.AsObject()["master_out_db"] = Json(master_out_db);
  out.AsObject()["alsa_stream_running"] = Json(alsa_stream_running);
  out.AsObject()["alsa_irq_delta_1s"] = Json(alsa_irq_delta_1s);
  out.AsObject()["adc_capture_rms"] = Json(adc_capture_rms);
  out.AsObject()["adc_capture_ok"] = Json(adc_capture_ok);
  out.AsObject()["device_playback"] = Json(playback_device);
  out.AsObject()["device_capture"] = Json(capture_device);
  out.AsObject()["profile"] = Json(profile);
  out.AsObject()["output_ok"] = Json(output_ok);
  out.AsObject()["energy_ok"] = Json(energy_ok);
  return out;
}

Json BuildHealthJson(const AppContext& app) {
  const Json audio_chain = BuildAudioChainJson(app);
  const std::string audio_status =
      (audio_chain.IsObject() && audio_chain.Has("status") && audio_chain.At("status").IsString())
          ? audio_chain.At("status").AsString()
          : "degraded";

  std::string overall_status = app.sync->status;
  if (audio_status == "error") {
    overall_status = "error";
  } else if (audio_status == "degraded" && overall_status == "ready") {
    overall_status = "degraded";
  }

  Json root = Json::MakeObject();
  root.AsObject()["ok"] = Json(overall_status == "ready");
  root.AsObject()["status"] = Json(overall_status);
  root.AsObject()["sync_status"] = Json(app.sync->status);
  root.AsObject()["mapped_controls"] = Json(static_cast<double>(app.sync->mapped_controls));
  root.AsObject()["total_controls"] = Json(static_cast<double>(app.sync->total_controls));
  root.AsObject()["missing_routes_count"] = Json(static_cast<double>(app.sync->missing_routes.size()));
  root.AsObject()["mapping_revision"] = Json(static_cast<double>(app.sync->mapping_revision));
  root.AsObject()["latency_ms"] = Json(0.0);
  root.AsObject()["last_incoming_command"] = Json(
      app.last_incoming_command ? *app.last_incoming_command : "");
  root.AsObject()["last_outgoing_command"] = Json(
      app.last_outgoing_command ? *app.last_outgoing_command : "");
  root.AsObject()["system"] = BuildSystemMetricsJson();
  root.AsObject()["audio_chain"] = audio_chain;
  return root;
}

Json BuildClockJson(const AppContext& app) {
  const SystemClockSnapshot snap = SampleSystemClock(app);

  Json root = Json::MakeObject();
  root.AsObject()["ok"] = Json(true);
  root.AsObject()["source"] = Json("CLOCK_MONOTONIC_RAW");
  root.AsObject()["mono_raw_ns"] = Json(std::to_string(snap.mono_raw_ns));
  root.AsObject()["mono_raw_ms"] = Json(static_cast<double>(snap.mono_raw_ns) * 1e-6);
  root.AsObject()["play"] = Json(snap.play);
  root.AsObject()["bpm"] = Json(snap.bpm);
  root.AsObject()["beat_pos"] = Json(snap.beat_pos);
  root.AsObject()["bar_pos"] = Json(snap.bar_pos);
  root.AsObject()["bar_count"] = Json(static_cast<double>(snap.bar_count));
  root.AsObject()["step16_index"] = Json(static_cast<double>(snap.step16_index));
  root.AsObject()["beat_phase"] = Json(snap.beat_phase);
  root.AsObject()["bar_phase"] = Json(snap.bar_phase);
  root.AsObject()["step16_phase"] = Json(snap.step16_phase);

  Json div = Json::MakeObject();
  div.AsObject()["quarter_count"] = Json(static_cast<double>(snap.quarter_count));
  div.AsObject()["eighth_count"] = Json(static_cast<double>(snap.eighth_count));
  div.AsObject()["sixteenth_count"] = Json(static_cast<double>(snap.sixteenth_count));
  div.AsObject()["ppqn24_count"] = Json(static_cast<double>(snap.ppqn24_count));
  div.AsObject()["ppqn48_count"] = Json(static_cast<double>(snap.ppqn48_count));
  div.AsObject()["quarter_tick"] = Json(snap.quarter_tick);
  div.AsObject()["eighth_tick"] = Json(snap.eighth_tick);
  div.AsObject()["sixteenth_tick"] = Json(snap.sixteenth_tick);
  div.AsObject()["ppqn24_tick"] = Json(snap.ppqn24_tick);
  div.AsObject()["ppqn48_tick"] = Json(snap.ppqn48_tick);
  root.AsObject()["div"] = div;
  return root;
}

Json BuildMapDiffJson(const std::map<std::string, ControlValue>& before,
                      const std::map<std::string, ControlValue>& after) {
  Json out = Json::MakeObject();
  for (const auto& kv : after) {
    auto it = before.find(kv.first);
    if (it == before.end() || !ControlValueEquals(it->second, kv.second)) {
      out.AsObject()[kv.first] = ValueToJson(kv.second);
    }
  }
  return out;
}

bool SendSseData(struct mg_connection* conn, const std::string& payload) {
  return mg_printf(conn, "data: %s\n\n", payload.c_str()) > 0;
}

bool SendSsePing(struct mg_connection* conn) {
  return mg_printf(conn, ": ping\n\n") > 0;
}

Json ParseWsMessage(const char* data, size_t len) {
  const std::string raw(data, len);
  return Json::Parse(raw);
}

std::string ErrorCodeFromError(const std::string& error) {
  if (error.find("runtime OSC route") != std::string::npos ||
      error.find("mapped BPM route") != std::string::npos ||
      error.find("global Play route") != std::string::npos) {
    return "unmapped_route";
  }
  if (error.find("unknown control id") != std::string::npos) return "unknown_control";
  if (error.find("read-only") != std::string::npos) return "read_only";
  if (error.find("invalid ") != std::string::npos) return "invalid_value";
  if (error.find("failed to send") != std::string::npos || error.find("sendto failed") != std::string::npos) {
    return "transport_send_failed";
  }
  if (error.find("no global Play control found") != std::string::npos ||
      error.find("global Play control missing") != std::string::npos) {
    return "virtual_binding_missing";
  }
  return "request_failed";
}

Json MakeAck(const std::string& request_id,
             bool ok,
             const std::string& error = "",
             const std::string& error_code = "",
             std::optional<uint64_t> seq = std::nullopt) {
  Json out = Json::MakeObject();
  out.AsObject()["type"] = Json("ack");
  out.AsObject()["request_id"] = Json(request_id);
  out.AsObject()["ok"] = Json(ok);
  if (seq.has_value()) {
    out.AsObject()["seq"] = Json(static_cast<double>(*seq));
  }
  if (!ok) {
    out.AsObject()["error"] = Json(error);
    out.AsObject()["error_code"] = Json(error_code.empty() ? ErrorCodeFromError(error) : error_code);
  }
  return out;
}

int HandleGetSchema(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  std::lock_guard<std::mutex> lock(*app->mutex);
  SendJson(conn, 200, BuildSchemaJson(*app));
  return 200;
}

int HandleGetState(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  std::lock_guard<std::mutex> lock(*app->mutex);
  const uint64_t seq = app->event_seq ? *app->event_seq : 0;
  SendJson(conn, 200, BuildStateJson(*app, seq));
  return 200;
}

int HandleGetRoutes(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  std::lock_guard<std::mutex> lock(*app->mutex);
  SendJson(conn, 200, BuildRoutesJson(*app));
  return 200;
}

int HandleGetHealth(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  std::lock_guard<std::mutex> lock(*app->mutex);
  SendJson(conn, 200, BuildHealthJson(*app));
  return 200;
}

int HandleGetClock(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  SendJson(conn, 200, BuildClockJson(*app));
  return 200;
}

int HandleGetPeripherals(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  SendJson(conn, 200, BuildPeripheralsJson(*app));
  return 200;
}

int HandleGetMidiDevices(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  SendJson(conn, 200, BuildMidiDevicesJson());
  return 200;
}

int HandleGetMidiState(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  SendJson(conn, 200, BuildMidiStateJson());
  return 200;
}

int HandleGetGenrePresets(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  const std::string path = ResolveGenrePresetsPath(app);
  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["path"] = Json(path);
  out.AsObject()["loaded"] = Json(false);
  out.AsObject()["presets"] = Json::MakeArray();

  std::string raw;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    raw = ReadTextFile(path);
  }

  if (!raw.empty()) {
    try {
      Json parsed = Json::Parse(raw);
      if (parsed.IsObject() && parsed.Has("presets") && parsed.At("presets").IsArray()) {
        out.AsObject()["presets"] = parsed.At("presets");
        out.AsObject()["loaded"] = Json(true);
      } else if (parsed.IsArray()) {
        // Backward compatibility with plain-array files.
        out.AsObject()["presets"] = parsed;
        out.AsObject()["loaded"] = Json(true);
      }
    } catch (const std::exception& ex) {
      out.AsObject()["warning"] = Json(std::string("invalid presets file: ") + ex.what());
    }
  }

  SendJson(conn, 200, out);
  return 200;
}

int HandlePostGenrePresets(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("presets") || !body.At("presets").IsArray()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain presets array");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string path = ResolveGenrePresetsPath(app);
  Json root = Json::MakeObject();
  root.AsObject()["presets"] = body.At("presets");
  const std::string dump = root.Dump();

  bool wrote = false;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    wrote = WriteTextFile(path, dump);
    if (wrote && app->last_outgoing_command) {
      *app->last_outgoing_command = "genre.presets.save";
    }
  }

  if (!wrote) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("failed to write genre presets file");
    err.AsObject()["path"] = Json(path);
    SendJson(conn, 500, err);
    return 200;
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["path"] = Json(path);
  out.AsObject()["presets"] = body.At("presets");
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostMidiSelect(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("port") || !body.At("port").IsString()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain string port");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string port = Trim(body.At("port").AsString());
  const bool valid_alsa = std::regex_match(port, std::regex(R"(^[0-9]+:[0-9]+$)"));
  const bool valid_hid = (port == "hid:f1") || (port.rfind("hid:/dev/hidraw", 0) == 0) ||
                         std::regex_match(port, std::regex(R"(^hid:vidpid:[0-9A-Fa-f]{4}:[0-9A-Fa-f]{4}$)"));
  if (port.empty() || (!valid_alsa && !valid_hid)) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] =
        Json("invalid MIDI port, expected client:port, hid:f1, hid:/dev/hidrawN or hid:vidpid:VVVV:PPPP");
    SendJson(conn, 400, err);
    return 200;
  }

  std::string error;
  if (!StartMidiMonitor(*app, port, &error)) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(error.empty() ? "failed to start MIDI monitor" : error);
    SendJson(conn, 500, err);
    return 200;
  }

  {
    auto& midi = MidiBridge();
    std::lock_guard<std::mutex> lock(midi.mutex);
    midi.selected_port = port;
    SaveMidiConfigLocked(midi);
  }

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "midi.select " + port;
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["port"] = Json(port);
  out.AsObject()["running"] = Json(true);
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostMidiLearnStart(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("control_id") || !body.At("control_id").IsString()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain string control_id");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string control_id = Trim(body.At("control_id").AsString());
  const ControlDef* control = FindControlById(*app, control_id);
  const bool valid_virtual =
      IsVirtualMidiTarget(control_id) || IsVocalKeyTarget(control_id) || IsUiActionTarget(control_id);
  if ((!control || !control->rw) && !valid_virtual) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("control_id not found or not writable");
    SendJson(conn, 400, err);
    return 200;
  }

  auto& midi = MidiBridge();
  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    midi.learning_control_id = control_id;
    if (midi.last_event.empty()) {
      midi.last_event = "learning pending: move a MIDI knob";
    }
  }

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "midi.learn.start " + control_id;
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["control_id"] = Json(control_id);
  out.AsObject()["message"] = Json("move a MIDI knob/control now");
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostMidiLearnStop(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  auto& midi = MidiBridge();
  {
    std::lock_guard<std::mutex> lock(midi.mutex);
    midi.learning_control_id.clear();
  }
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "midi.learn.stop";
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostMidiMappingSet(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("source") || !body.At("source").IsString() ||
      !body.Has("control_id") || !body.At("control_id").IsString()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain source and control_id");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string source = Trim(body.At("source").AsString());
  const std::string control_id = Trim(body.At("control_id").AsString());
  if (!std::regex_match(source, std::regex(R"(^(cc|note):[0-9]+:[0-9]+$)"))) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] =
        Json("invalid source format, expected cc:channel:controller or note:channel:note");
    SendJson(conn, 400, err);
    return 200;
  }

  const ControlDef* control = FindControlById(*app, control_id);
  const bool valid_virtual =
      IsVirtualMidiTarget(control_id) || IsVocalKeyTarget(control_id) || IsUiActionTarget(control_id);
  if ((!control || !control->rw) && !valid_virtual) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("control_id not found or not writable");
    SendJson(conn, 400, err);
    return 200;
  }

  {
    auto& midi = MidiBridge();
    std::lock_guard<std::mutex> lock(midi.mutex);
    midi.source_to_control[source] = control_id;
    SaveMidiConfigLocked(midi);
  }

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "midi.mapping.set " + source + " -> " + control_id;
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["source"] = Json(source);
  out.AsObject()["control_id"] = Json(control_id);
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostMidiMappingDelete(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  EnsureMidiConfigLoaded(app);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("source") || !body.At("source").IsString()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain source");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string source = Trim(body.At("source").AsString());
  bool erased = false;
  {
    auto& midi = MidiBridge();
    std::lock_guard<std::mutex> lock(midi.mutex);
    erased = midi.source_to_control.erase(source) > 0;
    SaveMidiConfigLocked(midi);
  }

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "midi.mapping.delete " + source;
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["source"] = Json(source);
  out.AsObject()["deleted"] = Json(erased);
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostPeripheralSelect(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("device") || !body.At("device").IsString()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain string device");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string device = Trim(body.At("device").AsString());
  if (device.empty() || device.size() > 96 || !std::regex_match(device, std::regex(R"(^[A-Za-z0-9:_.,/\-]+$)"))) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("invalid device format");
    SendJson(conn, 400, err);
    return 200;
  }

  bool apply_now = false;
  if (body.Has("apply_now")) {
    const Json& raw = body.At("apply_now");
    if (raw.IsBool()) {
      apply_now = raw.AsBool();
    } else if (raw.IsNumber()) {
      apply_now = std::abs(raw.AsNumber()) > 0.5;
    }
  }

  const std::string pref_path = ResolvePeripheralPrefPath(*app);
  if (!WriteTextFile(pref_path, device + "\n")) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("failed to write peripheral preference file");
    err.AsObject()["pref_path"] = Json(pref_path);
    SendJson(conn, 500, err);
    return 200;
  }

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = std::string("peripheral.select ") + device + (apply_now ? " apply_now=1" : "");
    }
  }

  bool restart_scheduled = false;
  std::string restart_error;
  if (apply_now) {
    const ExecResult restart_cmd = ExecuteCommandCapture(
        "sh -lc 'nohup sh -c \"sleep 0.35; systemctl --user restart bazz-tr.service\" >/dev/null 2>&1 &'");
    restart_scheduled = (restart_cmd.exit_code == 0);
    if (!restart_scheduled) {
      restart_error = restart_cmd.output.empty() ? "failed to schedule restart" : restart_cmd.output;
    }
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["device"] = Json(device);
  out.AsObject()["pref_path"] = Json(pref_path);
  out.AsObject()["apply_now"] = Json(apply_now);
  out.AsObject()["restart_scheduled"] = Json(restart_scheduled);
  out.AsObject()["requires_restart"] = Json(!restart_scheduled);
  if (!restart_error.empty()) {
    out.AsObject()["restart_error"] = Json(restart_error);
  }
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostExportCpp(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  std::string dsp_path = DeriveDspPathFromSchema(app->schema_path);
  std::string out_cpp_path;

  if (body.IsObject() && body.Has("dsp_path") && body.At("dsp_path").IsString()) {
    dsp_path = Trim(body.At("dsp_path").AsString());
  }
  if (body.IsObject() && body.Has("out_cpp_path") && body.At("out_cpp_path").IsString()) {
    out_cpp_path = Trim(body.At("out_cpp_path").AsString());
  }

  if (dsp_path.empty()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("dsp path is empty");
    SendJson(conn, 400, err);
    return 200;
  }
  if (!FileExists(dsp_path)) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("dsp file not found");
    err.AsObject()["dsp_path"] = Json(dsp_path);
    SendJson(conn, 400, err);
    return 200;
  }

  if (out_cpp_path.empty()) {
    out_cpp_path = DefaultCppPathForDsp(dsp_path);
  }

  const std::string command = "faust -lang cpp -o " + ShellQuote(out_cpp_path) + " " +
                              ShellQuote(dsp_path) + " 2>&1";
  const ExecResult result = ExecuteCommandCapture(command);

  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = "dsp.export_cpp " + dsp_path + " -> " + out_cpp_path;
    }
  }

  if (result.exit_code != 0) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("faust export failed");
    err.AsObject()["exit_code"] = Json(static_cast<double>(result.exit_code));
    err.AsObject()["dsp_path"] = Json(dsp_path);
    err.AsObject()["out_cpp_path"] = Json(out_cpp_path);
    err.AsObject()["command"] = Json(command);
    err.AsObject()["output"] = Json(result.output);
    SendJson(conn, 500, err);
    return 200;
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["dsp_path"] = Json(dsp_path);
  out.AsObject()["out_cpp_path"] = Json(out_cpp_path);
  out.AsObject()["command"] = Json(command);
  out.AsObject()["output"] = Json(result.output);
  SendJson(conn, 200, out);
  return 200;
}

int HandleGetEvents(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "GET") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  mg_printf(conn,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/event-stream\r\n"
            "Cache-Control: no-cache\r\n"
            "Connection: keep-alive\r\n"
            "X-Accel-Buffering: no\r\n\r\n");

  uint64_t last_seq = 0;
  std::string initial_payload;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    last_seq = app->event_seq ? *app->event_seq : 0;
    initial_payload = BuildStateJson(*app, last_seq).Dump();
  }

  if (!SendSseData(conn, initial_payload)) {
    return 200;
  }

  while (true) {
    bool changed = false;
    std::string payload;

    {
      std::unique_lock<std::mutex> lock(*app->mutex);
      if (app->events_cv && app->event_seq) {
        app->events_cv->wait_for(lock, std::chrono::milliseconds(1500), [&]() {
          return *app->event_seq != last_seq;
        });
      } else {
        return 200;
      }

      if (*app->event_seq != last_seq) {
        last_seq = *app->event_seq;
        payload = BuildStateJson(*app, last_seq).Dump();
        changed = true;
      }
    }

    if (changed) {
      if (!SendSseData(conn, payload)) {
        break;
      }
    } else if (!SendSsePing(conn)) {
      break;
    }
  }

  return 200;
}

int HandlePostSet(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("id") || !body.At("id").IsString() || !body.Has("value")) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("body must contain id and value");
    SendJson(conn, 400, err);
    return 200;
  }

  const std::string id = body.At("id").AsString();
  const ControlValue value = JsonToValue(body.At("value"));

  std::string ws_payload;
  std::string error;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    const auto before_state = app->registry->State();
    const auto before_virtual = app->registry->VirtualState();
    const SyncState before_sync = *app->sync;
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = FormatSetCommandText(id, value);
    }

    if (!app->registry->SetValue(id, value, *app->osc_client, &error)) {
      Json err = Json::MakeObject();
      err.AsObject()["ok"] = Json(false);
      err.AsObject()["error"] = Json(error);
      SendJson(conn, 400, err);
      return 200;
    }

    PublishDeltaLocked(*app, before_state, before_virtual, before_sync, &ws_payload);
  }

  if (!ws_payload.empty()) {
    BroadcastWsText(*app, ws_payload);
  }

  Json ok = Json::MakeObject();
  ok.AsObject()["ok"] = Json(true);
  ok.AsObject()["id"] = Json(id);
  ok.AsObject()["value"] = ValueToJson(value);
  SendJson(conn, 200, ok);
  return 200;
}

int HandlePostBatch(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  Json body;
  try {
    body = Json::Parse(ReadBody(conn));
  } catch (const std::exception& ex) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json(std::string("invalid json: ") + ex.what());
    SendJson(conn, 400, err);
    return 200;
  }

  if (!body.IsObject() || !body.Has("commands") || !body.At("commands").IsArray()) {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("commands must be array");
    SendJson(conn, 400, err);
    return 200;
  }

  Json results = Json::MakeArray();
  bool any_ok = false;
  std::string ws_payload;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);

    const auto before_state = app->registry->State();
    const auto before_virtual = app->registry->VirtualState();
    const SyncState before_sync = *app->sync;
    if (app->last_outgoing_command) {
      *app->last_outgoing_command = FormatBatchCommandText(body.At("commands").AsArray());
    }

    for (const auto& cmd : body.At("commands").AsArray()) {
      if (!cmd.IsObject() || !cmd.Has("id") || !cmd.At("id").IsString() || !cmd.Has("value")) {
        continue;
      }

      const std::string id = cmd.At("id").AsString();
      const ControlValue value = JsonToValue(cmd.At("value"));

      std::string error;
      Json row = Json::MakeObject();
      row.AsObject()["id"] = Json(id);

      if (app->registry->SetValue(id, value, *app->osc_client, &error)) {
        row.AsObject()["ok"] = Json(true);
        any_ok = true;
      } else {
        row.AsObject()["ok"] = Json(false);
        row.AsObject()["error"] = Json(error);
      }
      results.PushBack(row);
    }

    if (any_ok) {
      PublishDeltaLocked(*app, before_state, before_virtual, before_sync, &ws_payload);
    }
  }

  if (!ws_payload.empty()) {
    BroadcastWsText(*app, ws_payload);
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["results"] = results;
  SendJson(conn, 200, out);
  return 200;
}

int HandlePostResync(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  const auto* req = mg_get_request_info(conn);
  if (std::string(req->request_method) != "POST") {
    Json err = Json::MakeObject();
    err.AsObject()["ok"] = Json(false);
    err.AsObject()["error"] = Json("method not allowed");
    SendJson(conn, 405, err);
    return 200;
  }

  if (app && app->force_full_resync) {
    app->force_full_resync->store(true);
  }

  Json out = Json::MakeObject();
  out.AsObject()["ok"] = Json(true);
  out.AsObject()["scheduled"] = Json(true);
  SendJson(conn, 200, out);
  return 200;
}

int HandleApiNotFound(struct mg_connection* conn, void*) {
  Json err = Json::MakeObject();
  err.AsObject()["ok"] = Json(false);
  err.AsObject()["error"] = Json("not found");
  SendJson(conn, 404, err);
  return 200;
}

int HandleWsConnect(const struct mg_connection*, void*) {
  return 0;
}

void HandleWsReady(struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  if (!app || !app->ws_hub) return;

  {
    std::lock_guard<std::mutex> ws_lock(app->ws_hub->mutex);
    app->ws_hub->clients.insert(conn);
  }

  std::string snapshot_payload;
  {
    std::lock_guard<std::mutex> lock(*app->mutex);
    const uint64_t seq = app->event_seq ? *app->event_seq : 0;
    snapshot_payload = BuildWsSnapshotPayloadLocked(*app, seq);
  }

  if (!SendWsText(conn, snapshot_payload)) {
    std::lock_guard<std::mutex> ws_lock(app->ws_hub->mutex);
    app->ws_hub->clients.erase(conn);
  }
}

int HandleWsData(struct mg_connection* conn,
                 int bits,
                 char* data,
                 size_t data_len,
                 void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  if (!app) return 0;

  const int opcode = bits & 0x0f;
  if (opcode != MG_WEBSOCKET_OPCODE_TEXT) {
    return 1;
  }

  Json msg;
  try {
    msg = ParseWsMessage(data, data_len);
  } catch (const std::exception& ex) {
    Json ack = MakeAck("", false, std::string("invalid json: ") + ex.what(), "invalid_json");
    SendWsJson(conn, ack);
    return 1;
  }

  if (!msg.IsObject() || !msg.Has("type") || !msg.At("type").IsString()) {
    Json ack = MakeAck("", false, "message must contain string type", "invalid_message");
    SendWsJson(conn, ack);
    return 1;
  }

  const std::string type = msg.At("type").AsString();
  const std::string request_id =
      (msg.Has("request_id") && msg.At("request_id").IsString()) ? msg.At("request_id").AsString() : "";

  if (type == "set") {
    if (!msg.Has("id") || !msg.At("id").IsString() || !msg.Has("value")) {
      SendWsJson(conn, MakeAck(request_id, false, "set requires id and value", "missing_fields"));
      return 1;
    }

    const std::string id = msg.At("id").AsString();
    const ControlValue value = JsonToValue(msg.At("value"));

    std::string ws_payload;
    std::string error;
    uint64_t changed_seq = 0;
    {
      std::lock_guard<std::mutex> lock(*app->mutex);
      const auto before_state = app->registry->State();
      const auto before_virtual = app->registry->VirtualState();
      const SyncState before_sync = *app->sync;
      if (app->last_outgoing_command) {
        *app->last_outgoing_command = FormatSetCommandText(id, value);
      }

      if (!app->registry->SetValue(id, value, *app->osc_client, &error)) {
        SendWsJson(conn, MakeAck(request_id, false, error, ErrorCodeFromError(error)));
        return 1;
      }

      PublishDeltaLocked(*app, before_state, before_virtual, before_sync, &ws_payload, &changed_seq);
    }

    Json ack = MakeAck(request_id, true, "", "", changed_seq > 0 ? std::optional<uint64_t>(changed_seq) : std::nullopt);
    ack.AsObject()["id"] = Json(id);
    SendWsJson(conn, ack);

    if (!ws_payload.empty()) {
      BroadcastWsText(*app, ws_payload);
    }
    return 1;
  }

  if (type == "batch") {
    if (!msg.Has("commands") || !msg.At("commands").IsArray()) {
      SendWsJson(conn, MakeAck(request_id, false, "batch requires commands array", "missing_fields"));
      return 1;
    }

    Json results = Json::MakeArray();
    bool any_ok = false;
    std::string ws_payload;
    uint64_t changed_seq = 0;
    {
      std::lock_guard<std::mutex> lock(*app->mutex);

      const auto before_state = app->registry->State();
      const auto before_virtual = app->registry->VirtualState();
      const SyncState before_sync = *app->sync;
      if (app->last_outgoing_command) {
        *app->last_outgoing_command = FormatBatchCommandText(msg.At("commands").AsArray());
      }

      for (const auto& cmd : msg.At("commands").AsArray()) {
        if (!cmd.IsObject() || !cmd.Has("id") || !cmd.At("id").IsString() || !cmd.Has("value")) {
          continue;
        }

        const std::string id = cmd.At("id").AsString();
        const ControlValue value = JsonToValue(cmd.At("value"));

        std::string error;
        Json row = Json::MakeObject();
        row.AsObject()["id"] = Json(id);

        if (app->registry->SetValue(id, value, *app->osc_client, &error)) {
          row.AsObject()["ok"] = Json(true);
          any_ok = true;
        } else {
          row.AsObject()["ok"] = Json(false);
          row.AsObject()["error"] = Json(error);
          row.AsObject()["error_code"] = Json(ErrorCodeFromError(error));
        }

        results.PushBack(row);
      }

      if (any_ok) {
        PublishDeltaLocked(*app, before_state, before_virtual, before_sync, &ws_payload, &changed_seq);
      }
    }

    Json ack = MakeAck(request_id, true, "", "", changed_seq > 0 ? std::optional<uint64_t>(changed_seq) : std::nullopt);
    ack.AsObject()["results"] = results;
    SendWsJson(conn, ack);

    if (!ws_payload.empty()) {
      BroadcastWsText(*app, ws_payload);
    }
    return 1;
  }

  SendWsJson(conn, MakeAck(request_id, false, "unknown ws message type", "unknown_type"));
  return 1;
}

void HandleWsClose(const struct mg_connection* conn, void* cbdata) {
  auto* app = static_cast<AppContext*>(cbdata);
  if (!app || !app->ws_hub) return;

  std::lock_guard<std::mutex> ws_lock(app->ws_hub->mutex);
  app->ws_hub->clients.erase(const_cast<struct mg_connection*>(conn));
}

}  // namespace

bool PublishDeltaLocked(
    const AppContext& app,
    const std::map<std::string, ControlValue>& before_state,
    const std::map<std::string, ControlValue>& before_virtual,
    const SyncState& before_sync,
    std::string* ws_payload,
    uint64_t* out_seq) {
  Json delta = Json::MakeObject();

  const Json state_delta = BuildMapDiffJson(before_state, app.registry->State());
  if (state_delta.Size() > 0) {
    delta.AsObject()["state"] = state_delta;
  }

  const Json virtual_delta = BuildMapDiffJson(before_virtual, app.registry->VirtualState());
  if (virtual_delta.Size() > 0) {
    delta.AsObject()["virtual"] = virtual_delta;
  }

  if (!SyncStateEquals(before_sync, *app.sync)) {
    delta.AsObject()["sync"] = BuildSyncJson(*app.sync);
  }

  if (delta.Size() == 0) {
    return false;
  }

  uint64_t seq = 0;
  if (app.event_seq) {
    *app.event_seq += 1;
    seq = *app.event_seq;
  }
  if (app.events_cv) {
    app.events_cv->notify_all();
  }

  Json msg = Json::MakeObject();
  msg.AsObject()["type"] = Json("delta");
  msg.AsObject()["seq"] = Json(static_cast<double>(seq));
  msg.AsObject()["delta"] = delta;

  if (ws_payload) {
    *ws_payload = msg.Dump();
  }
  if (out_seq) {
    *out_seq = seq;
  }

  return true;
}

std::string BuildWsSnapshotPayloadLocked(const AppContext& app, uint64_t seq) {
  return BuildWsSnapshotJson(app, seq).Dump();
}

void BroadcastWsText(const AppContext& app, const std::string& payload) {
  if (!app.ws_hub || payload.empty()) {
    return;
  }

  std::vector<struct mg_connection*> clients;
  {
    std::lock_guard<std::mutex> ws_lock(app.ws_hub->mutex);
    clients.assign(app.ws_hub->clients.begin(), app.ws_hub->clients.end());
  }

  if (clients.empty()) {
    return;
  }

  std::vector<struct mg_connection*> dead;
  for (auto* conn : clients) {
    mg_lock_connection(conn);
    const int n = mg_websocket_write(conn, MG_WEBSOCKET_OPCODE_TEXT, payload.data(), payload.size());
    mg_unlock_connection(conn);
    if (n <= 0) {
      dead.push_back(conn);
    }
  }

  if (!dead.empty()) {
    std::lock_guard<std::mutex> ws_lock(app.ws_hub->mutex);
    for (auto* conn : dead) {
      app.ws_hub->clients.erase(conn);
    }
  }
}

void RegisterApiHandlers(struct mg_context* ctx, AppContext* app) {
  mg_set_request_handler(ctx, "/api/schema", HandleGetSchema, app);
  mg_set_request_handler(ctx, "/api/state", HandleGetState, app);
  mg_set_request_handler(ctx, "/api/routes", HandleGetRoutes, app);
  mg_set_request_handler(ctx, "/api/health", HandleGetHealth, app);
  mg_set_request_handler(ctx, "/api/clock", HandleGetClock, app);
  mg_set_request_handler(ctx, "/api/peripherals", HandleGetPeripherals, app);
  mg_set_request_handler(ctx, "/api/midi/devices", HandleGetMidiDevices, app);
  mg_set_request_handler(ctx, "/api/midi/state", HandleGetMidiState, app);
  mg_set_request_handler(ctx, "/api/genre-presets", HandleGetGenrePresets, app);
  mg_set_request_handler(ctx, "/api/events", HandleGetEvents, app);
  mg_set_request_handler(ctx, "/api/peripherals/select", HandlePostPeripheralSelect, app);
  mg_set_request_handler(ctx, "/api/genre-presets/save", HandlePostGenrePresets, app);
  mg_set_request_handler(ctx, "/api/midi/select", HandlePostMidiSelect, app);
  mg_set_request_handler(ctx, "/api/midi/learn/start", HandlePostMidiLearnStart, app);
  mg_set_request_handler(ctx, "/api/midi/learn/stop", HandlePostMidiLearnStop, app);
  mg_set_request_handler(ctx, "/api/midi/mapping/set", HandlePostMidiMappingSet, app);
  mg_set_request_handler(ctx, "/api/midi/mapping/delete", HandlePostMidiMappingDelete, app);
  mg_set_request_handler(ctx, "/api/dsp/export-cpp", HandlePostExportCpp, app);
  mg_set_request_handler(ctx, "/api/set", HandlePostSet, app);
  mg_set_request_handler(ctx, "/api/batch", HandlePostBatch, app);
  mg_set_request_handler(ctx, "/api/resync", HandlePostResync, app);
  mg_set_request_handler(ctx, "/api", HandleApiNotFound, nullptr);

  mg_set_websocket_handler(ctx,
                           "/api/ws",
                           HandleWsConnect,
                           HandleWsReady,
                           HandleWsData,
                           HandleWsClose,
                           app);
}

}  // namespace tr
