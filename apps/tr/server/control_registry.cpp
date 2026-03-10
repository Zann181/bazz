#include "control_registry.hpp"

#include <algorithm>
#include <cmath>

namespace tr {
namespace {

std::string SigKey(const std::vector<std::string>& tokens) {
  std::string key;
  for (size_t i = 0; i < tokens.size(); ++i) {
    if (i > 0) key.push_back('|');
    key += tokens[i];
  }
  return key;
}

std::string SigKeyFromAddress(const std::string& address) {
  return SigKey(TokenizeSignature(address));
}

std::string NormalizeTransportRuntimeAliases(const std::string& in) {
  std::string out = in;
  const std::vector<std::pair<std::string, std::string>> aliases = {
      {"/Transport/Play", "/Transport_Play"},
      {"/Transport/BPM", "/Transport_BPM"},
      {"/Transport/StepIdx", "/Transport_StepIdx"},
      {":Transport/Play", ":Transport_Play"},
      {":Transport/BPM", ":Transport_BPM"},
      {":Transport/StepIdx", ":Transport_StepIdx"},
  };
  for (const auto& alias : aliases) {
    size_t pos = out.find(alias.first);
    if (pos != std::string::npos) {
      out.replace(pos, alias.first.size(), alias.second);
    }
  }
  return out;
}

bool ParseBool(const ControlValue& value, bool* out) {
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
    return false;
  }

  return false;
}

bool ParseDouble(const ControlValue& value, double* out) {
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

ControlValue FromOscArg(const OscArg& arg) {
  if (std::holds_alternative<int32_t>(arg)) {
    return static_cast<double>(std::get<int32_t>(arg));
  }
  if (std::holds_alternative<float>(arg)) {
    return static_cast<double>(std::get<float>(arg));
  }
  if (std::holds_alternative<bool>(arg)) {
    return std::get<bool>(arg);
  }
  return std::get<std::string>(arg);
}

std::string PreferredRuntimeAddressFromJson(const std::string& address_json) {
  if (address_json.empty()) {
    return "";
  }

  const auto variants = BuildOscAddressVariants(address_json);
  if (variants.empty()) {
    return NormalizeTransportRuntimeAliases(address_json);
  }

  // Prefer the canonical Faust runtime style seen in practice:
  // "/bazz-_v1/bazz-_v:Module_v:Track/..."
  for (const auto& variant : variants) {
    if (variant.rfind("/bazz-_v1/", 0) == 0 &&
        variant.find("_v:") != std::string::npos) {
      return NormalizeTransportRuntimeAliases(variant);
    }
  }

  // Fall back to any route variant using "_v:" aliases.
  for (const auto& variant : variants) {
    if (variant.find("_v:") != std::string::npos) {
      return NormalizeTransportRuntimeAliases(variant);
    }
  }

  // Otherwise keep the first normalized variant.
  return NormalizeTransportRuntimeAliases(variants.front());
}

}  // namespace

ControlRegistry::ControlRegistry(const FaustSchema& schema) : schema_(schema) {
  targets_ = DiscoverTransportTargets(schema_.controls);

  for (size_t i = 0; i < schema_.controls.size(); ++i) {
    auto& c = schema_.controls[i];
    id_to_index_[c.id] = i;

    if (c.address_runtime.empty()) {
      c.address_runtime = PreferredRuntimeAddressFromJson(c.address_json);
    } else {
      c.address_runtime = NormalizeTransportRuntimeAliases(c.address_runtime);
    }
    if (!c.address_runtime.empty()) {
      RegisterRuntimeAddressAliases(c.id, c.address_runtime);
    }

    if (c.kind == ControlKind::kBool) {
      state_[c.id] = (c.init >= 0.5);
    } else {
      state_[c.id] = c.init;
    }
  }

  bool play_init = false;
  if (!targets_.play_global_id.empty() && state_.count(targets_.play_global_id) > 0) {
    const auto& value = state_[targets_.play_global_id];
    if (std::holds_alternative<bool>(value)) {
      play_init = std::get<bool>(value);
    } else if (std::holds_alternative<double>(value)) {
      play_init = std::get<double>(value) >= 0.5;
    }
  }
  virtual_state_["transport.play"] = play_init;

  double bpm_init = 138.0;
  if (!targets_.bpm_global_id.empty() && state_.count(targets_.bpm_global_id) > 0 &&
      std::holds_alternative<double>(state_[targets_.bpm_global_id])) {
    bpm_init = std::get<double>(state_[targets_.bpm_global_id]);
  }
  virtual_state_["transport.bpm"] = bpm_init;
  virtual_state_["transport.step_idx"] = 0.0;
}

const std::vector<ControlDef>& ControlRegistry::Controls() const { return schema_.controls; }
const FaustSchema& ControlRegistry::Schema() const { return schema_; }
const TransportTargets& ControlRegistry::Targets() const { return targets_; }

const std::map<std::string, ControlValue>& ControlRegistry::State() const { return state_; }
const std::map<std::string, ControlValue>& ControlRegistry::VirtualState() const {
  return virtual_state_;
}

void ControlRegistry::RegisterRuntimeAddressAliases(const std::string& control_id,
                                                    const std::string& runtime_address) {
  const auto variants = BuildOscAddressVariants(runtime_address);
  for (const auto& variant : variants) {
    auto it = runtime_to_id_.find(variant);
    if (it == runtime_to_id_.end() || it->second == control_id) {
      runtime_to_id_[variant] = control_id;
    }

    const std::string sig_key = SigKeyFromAddress(variant);
    if (sig_key.empty()) {
      continue;
    }
    auto sig_it = sig_to_id_.find(sig_key);
    if (sig_it == sig_to_id_.end()) {
      sig_to_id_[sig_key] = control_id;
    } else if (sig_it->second != control_id) {
      // Mark as ambiguous so signature fallback does not pick the wrong control.
      sig_it->second.clear();
    }
  }
}

size_t ControlRegistry::ApplyRuntimeMapping(const std::map<std::string, std::string>& control_to_runtime) {
  size_t changed_count = 0;
  runtime_to_id_.clear();
  sig_to_id_.clear();

  for (auto& control : schema_.controls) {
    std::string next_runtime = control.address_runtime;
    auto it = control_to_runtime.find(control.id);
    if (it != control_to_runtime.end() && !it->second.empty()) {
      next_runtime = it->second;
    }
    if (next_runtime.empty()) {
      next_runtime = PreferredRuntimeAddressFromJson(control.address_json);
    }

    if (control.address_runtime != next_runtime) {
      ++changed_count;
    }
    control.address_runtime = next_runtime;
    if (!control.address_runtime.empty()) {
      RegisterRuntimeAddressAliases(control.id, control.address_runtime);
    }
  }

  return changed_count;
}

bool ControlRegistry::TryBindRuntimeAddress(const std::string& control_id,
                                            const std::string& runtime_address) {
  auto id_it = id_to_index_.find(control_id);
  if (id_it == id_to_index_.end()) return false;

  auto& control = schema_.controls[id_it->second];
  if (runtime_address.empty()) return false;
  if (control.address_runtime == runtime_address) {
    RegisterRuntimeAddressAliases(control.id, runtime_address);
    return false;
  }

  control.address_runtime = runtime_address;
  runtime_to_id_.clear();
  sig_to_id_.clear();
  for (const auto& c : schema_.controls) {
    if (!c.address_runtime.empty()) {
      RegisterRuntimeAddressAliases(c.id, c.address_runtime);
    }
  }
  return true;
}

bool ControlRegistry::HasMappedRoute(const std::string& control_id) const {
  auto it = id_to_index_.find(control_id);
  if (it == id_to_index_.end()) return false;
  return !schema_.controls[it->second].address_runtime.empty();
}

std::optional<ControlValue> ControlRegistry::CoerceForControl(const ControlDef& control,
                                                              const ControlValue& raw,
                                                              std::string* error) const {
  if (control.kind == ControlKind::kBool) {
    bool b = false;
    if (!ParseBool(raw, &b)) {
      *error = "invalid bool value";
      return std::nullopt;
    }
    return ControlValue(b);
  }

  double value = 0.0;
  if (!ParseDouble(raw, &value)) {
    *error = "invalid numeric value";
    return std::nullopt;
  }

  value = std::max(control.min_value, std::min(control.max_value, value));

  if (control.kind == ControlKind::kInt) {
    value = std::round(value);
  }

  return ControlValue(value);
}

bool ControlRegistry::SendControlValue(const ControlDef& control,
                                       const ControlValue& value,
                                       const OscClient& client,
                                       std::string* error) {
  if (control.address_runtime.empty()) {
    *error = "control has no runtime OSC route";
    return false;
  }

  std::vector<OscArg> args;
  if (control.kind == ControlKind::kBool) {
    const bool b = std::holds_alternative<bool>(value) ? std::get<bool>(value) : false;
    args.emplace_back(static_cast<int32_t>(b ? 1 : 0));
  } else if (control.kind == ControlKind::kInt) {
    const double n = std::holds_alternative<double>(value) ? std::get<double>(value) : 0.0;
    args.emplace_back(static_cast<int32_t>(std::llround(n)));
  } else {
    const double n = std::holds_alternative<double>(value) ? std::get<double>(value) : 0.0;
    args.emplace_back(static_cast<float>(n));
  }

  try {
    client.Send(control.address_runtime, args);
  } catch (const std::exception& ex) {
    *error = ex.what();
    return false;
  }

  state_[control.id] = value;
  UpdateVirtualFromControl(control.id);
  return true;
}

bool ControlRegistry::SetVirtualPlay(const ControlValue& raw_value,
                                     const OscClient& client,
                                     std::string* error) {
  bool play = false;
  if (!ParseBool(raw_value, &play)) {
    *error = "invalid play value";
    return false;
  }

  if (targets_.play_global_id.empty()) {
    *error = "no global Play control found";
    return false;
  }

  auto it = id_to_index_.find(targets_.play_global_id);
  if (it == id_to_index_.end()) {
    *error = "global Play control missing in registry";
    return false;
  }

  const ControlDef& control = schema_.controls[it->second];
  if (control.address_runtime.empty()) {
    *error = "global Play route is not mapped";
    return false;
  }

  std::string local_error;
  if (!SendControlValue(control, ControlValue(play), client, &local_error)) {
    *error = local_error.empty() ? "failed to send global Play" : local_error;
    return false;
  }

  virtual_state_["transport.play"] = play;
  return true;
}

bool ControlRegistry::SetVirtualBpm(const ControlValue& raw_value,
                                    const OscClient& client,
                                    std::string* error) {
  double bpm = 0.0;
  if (!ParseDouble(raw_value, &bpm)) {
    *error = "invalid bpm value";
    return false;
  }

  bpm = std::max(20.0, std::min(260.0, bpm));

  std::vector<std::string> target_ids;
  if (!targets_.bpm_global_id.empty()) {
    auto it = id_to_index_.find(targets_.bpm_global_id);
    if (it != id_to_index_.end() && !schema_.controls[it->second].address_runtime.empty()) {
      target_ids.push_back(targets_.bpm_global_id);
    }
  }

  if (target_ids.empty()) {
    for (const auto& id : targets_.bpm_track_ids) {
      auto it = id_to_index_.find(id);
      if (it != id_to_index_.end() && !schema_.controls[it->second].address_runtime.empty()) {
        target_ids.push_back(id);
      }
    }
  }

  if (target_ids.empty()) {
    *error = "no mapped BPM route found";
    return false;
  }

  size_t sent = 0;
  for (const auto& id : target_ids) {
    auto it = id_to_index_.find(id);
    if (it == id_to_index_.end()) continue;

    std::string local_error;
    if (SendControlValue(schema_.controls[it->second], ControlValue(bpm), client, &local_error)) {
      ++sent;
    }
  }

  if (sent == 0) {
    *error = "failed to send bpm";
    return false;
  }

  virtual_state_["transport.bpm"] = bpm;
  return true;
}

bool ControlRegistry::SetValue(const std::string& id,
                               const ControlValue& raw_value,
                               const OscClient& client,
                               std::string* error) {
  if (id == "transport.play") {
    return SetVirtualPlay(raw_value, client, error);
  }
  if (id == "transport.bpm") {
    return SetVirtualBpm(raw_value, client, error);
  }

  auto it = id_to_index_.find(id);
  if (it == id_to_index_.end()) {
    *error = "unknown control id";
    return false;
  }

  const ControlDef& control = schema_.controls[it->second];
  if (!control.rw) {
    *error = "control is read-only";
    return false;
  }

  auto coerced = CoerceForControl(control, raw_value, error);
  if (!coerced.has_value()) {
    return false;
  }

  return SendControlValue(control, *coerced, client, error);
}

void ControlRegistry::UpdateVirtualFromControl(const std::string& control_id) {
  if (control_id == targets_.step_idx_id) {
    const auto it = state_.find(control_id);
    if (it != state_.end()) {
      if (std::holds_alternative<double>(it->second)) {
        virtual_state_["transport.step_idx"] = std::get<double>(it->second);
      }
    }
    return;
  }

  if (control_id == targets_.play_global_id) {
    const auto it = state_.find(control_id);
    if (it != state_.end()) {
      if (std::holds_alternative<bool>(it->second)) {
        virtual_state_["transport.play"] = std::get<bool>(it->second);
      } else if (std::holds_alternative<double>(it->second)) {
        virtual_state_["transport.play"] = std::get<double>(it->second) >= 0.5;
      }
    }
    return;
  }

  if (control_id == targets_.bpm_global_id) {
    const auto it = state_.find(control_id);
    if (it != state_.end() && std::holds_alternative<double>(it->second)) {
      virtual_state_["transport.bpm"] = std::get<double>(it->second);
    }
  }
}

bool ControlRegistry::OnIncomingOsc(const OscMessage& message) {
  std::string id;
  auto it = runtime_to_id_.find(message.address);
  if (it != runtime_to_id_.end()) {
    id = it->second;
  } else {
    const auto variants = BuildOscAddressVariants(message.address);
    for (const auto& variant : variants) {
      it = runtime_to_id_.find(variant);
      if (it != runtime_to_id_.end()) {
        id = it->second;
        break;
      }
    }

    if (id.empty()) {
      for (const auto& variant : variants) {
        const std::string sig_key = SigKeyFromAddress(variant);
        if (sig_key.empty()) {
          continue;
        }
        auto sig_it = sig_to_id_.find(sig_key);
        if (sig_it != sig_to_id_.end() && !sig_it->second.empty()) {
          id = sig_it->second;
          RegisterRuntimeAddressAliases(id, message.address);
          break;
        }
      }
    }

    if (id.empty()) {
      return false;
    }
  }

  auto idx_it = id_to_index_.find(id);
  if (idx_it == id_to_index_.end()) {
    return false;
  }

  const ControlDef& control = schema_.controls[idx_it->second];
  if (message.args.empty()) {
    return false;
  }

  ControlValue incoming = FromOscArg(message.args.front());
  std::string error;
  auto coerced = CoerceForControl(control, incoming, &error);
  if (!coerced.has_value()) {
    return false;
  }

  auto state_it = state_.find(id);
  if (state_it != state_.end() && ControlValueEquals(state_it->second, *coerced)) {
    return false;
  }

  state_[id] = *coerced;
  UpdateVirtualFromControl(id);
  return true;
}

std::set<std::string> ControlRegistry::BoundControlIds() const {
  std::set<std::string> out;
  for (const auto& c : schema_.controls) {
    if (!c.address_runtime.empty()) {
      out.insert(c.id);
    }
  }
  return out;
}

std::vector<std::string> ControlRegistry::MissingWritableRouteIds() const {
  std::vector<std::string> missing;
  for (const auto& c : schema_.controls) {
    if (c.rw && c.address_runtime.empty()) {
      missing.push_back(c.id);
    }
  }
  return missing;
}

}  // namespace tr
