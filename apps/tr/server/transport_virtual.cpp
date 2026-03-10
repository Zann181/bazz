#include "transport_virtual.hpp"

namespace tr {

TransportTargets DiscoverTransportTargets(const std::vector<ControlDef>& controls) {
  TransportTargets out;

  for (const auto& c : controls) {
    if (c.address_json.find("Transport/Play") != std::string::npos && c.kind == ControlKind::kBool) {
      out.play_ids.push_back(c.id);
      if (c.module == "Transport") {
        out.play_global_id = c.id;
      }
    }

    if (c.address_json.find("Transport/BPM") != std::string::npos) {
      if (c.module == "Transport") {
        out.bpm_global_id = c.id;
      } else if (c.module == "Sequencer") {
        out.bpm_track_ids.push_back(c.id);
      }
    }

    if (c.module == "Transport" && c.address_json.find("StepIdx") != std::string::npos) {
      out.step_idx_id = c.id;
    }
  }

  return out;
}

}  // namespace tr
