#pragma once

#include "common.hpp"
#include "faust_json_schema.hpp"
#include "osc_client.hpp"
#include "osc_codec.hpp"
#include "transport_virtual.hpp"

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace tr {

class ControlRegistry {
 public:
  explicit ControlRegistry(const FaustSchema& schema);

  const std::vector<ControlDef>& Controls() const;
  const FaustSchema& Schema() const;
  const TransportTargets& Targets() const;

  const std::map<std::string, ControlValue>& State() const;
  const std::map<std::string, ControlValue>& VirtualState() const;

  size_t ApplyRuntimeMapping(const std::map<std::string, std::string>& control_to_runtime);
  bool TryBindRuntimeAddress(const std::string& control_id, const std::string& runtime_address);
  bool HasMappedRoute(const std::string& control_id) const;

  bool OnIncomingOsc(const OscMessage& message);

  bool SetValue(const std::string& id,
                const ControlValue& raw_value,
                const OscClient& client,
                std::string* error);

  std::set<std::string> BoundControlIds() const;
  std::vector<std::string> MissingWritableRouteIds() const;

 private:
  std::optional<ControlValue> CoerceForControl(const ControlDef& control,
                                               const ControlValue& raw,
                                               std::string* error) const;

  bool SendControlValue(const ControlDef& control,
                        const ControlValue& value,
                        const OscClient& client,
                        std::string* error);

  bool SetVirtualPlay(const ControlValue& raw_value,
                      const OscClient& client,
                      std::string* error);

  bool SetVirtualBpm(const ControlValue& raw_value,
                     const OscClient& client,
                     std::string* error);

  void UpdateVirtualFromControl(const std::string& control_id);
  void RegisterRuntimeAddressAliases(const std::string& control_id, const std::string& runtime_address);

  FaustSchema schema_;
  TransportTargets targets_;

  std::map<std::string, size_t> id_to_index_;
  std::map<std::string, std::string> runtime_to_id_;
  std::map<std::string, std::string> sig_to_id_;

  std::map<std::string, ControlValue> state_;
  std::map<std::string, ControlValue> virtual_state_;
};

}  // namespace tr
