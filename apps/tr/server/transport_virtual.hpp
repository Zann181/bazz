#pragma once

#include "common.hpp"

#include <string>
#include <vector>

namespace tr {

struct TransportTargets {
  std::string play_global_id;
  std::vector<std::string> play_ids;
  std::string bpm_global_id;
  std::vector<std::string> bpm_track_ids;
  std::string step_idx_id;
};

TransportTargets DiscoverTransportTargets(const std::vector<ControlDef>& controls);

}  // namespace tr
