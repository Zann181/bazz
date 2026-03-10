#pragma once

#include <map>
#include <optional>
#include <set>
#include <string>
#include <variant>
#include <vector>

namespace tr {

enum class ControlKind {
  kBool,
  kInt,
  kFloat,
};

using ControlValue = std::variant<bool, double, std::string>;

struct ControlDef {
  std::string id;
  std::string label;
  std::string shortname;
  std::string ui_type;

  ControlKind kind = ControlKind::kFloat;
  bool rw = true;

  double min_value = 0.0;
  double max_value = 1.0;
  double step = 0.0;
  double init = 0.0;

  std::string module;
  std::string track;

  std::string address_json;
  std::string address_runtime;

  std::vector<std::string> signature;
};

struct SyncState {
  std::string status = "degraded";
  std::vector<std::string> missing_routes;
  size_t mapped_controls = 0;
  size_t total_controls = 0;
  uint64_t mapping_revision = 0;
  std::map<std::string, bool> blocked_virtual;
};

struct RuntimeRoutes {
  std::set<std::string> seen_runtime_addresses;
  std::map<std::string, std::string> control_to_runtime;
};

bool ControlValueEquals(const ControlValue& a, const ControlValue& b);
bool SyncStateEquals(const SyncState& a, const SyncState& b);

std::vector<std::string> TokenizeSignature(const std::string& text);
std::vector<std::string> BuildOscAddressVariants(const std::string& path);
std::string JsonEscape(const std::string& text);
std::string ToLower(const std::string& text);

bool IsIntegerLike(double value);

}  // namespace tr
