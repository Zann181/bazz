#pragma once

#include "common.hpp"
#include "mini_json.hpp"

#include <string>
#include <vector>

namespace tr {

struct FaustSchema {
  std::string name;
  std::vector<ControlDef> controls;
  Json groups = Json::MakeObject();
};

class FaustJsonSchema {
 public:
  static FaustSchema Load(const std::string& json_path);
};

}  // namespace tr
