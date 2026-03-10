#pragma once

#include "common.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace tr {

struct MatchResult {
  std::map<std::string, std::string> control_to_runtime;
  std::vector<std::string> missing_control_ids;
};

class RouteMatcher {
 public:
  explicit RouteMatcher(const std::vector<ControlDef>& controls);

  MatchResult Match(const std::set<std::string>& runtime_addresses) const;
  std::optional<std::string> TryMatchControlId(const std::string& runtime_address,
                                               const std::set<std::string>& already_bound) const;

 private:
  const std::vector<ControlDef>& controls_;
  std::map<std::string, std::vector<std::string>> variant_to_control_ids_;
  std::map<std::string, std::vector<std::string>> sig_to_control_ids_;
};

}  // namespace tr
