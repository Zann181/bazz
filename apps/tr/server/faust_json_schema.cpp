#include "faust_json_schema.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

namespace tr {
namespace {

std::string ReadFile(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    throw std::runtime_error("Cannot open schema file: " + path);
  }
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

std::vector<std::string> Split(const std::string& text, char delim) {
  std::vector<std::string> parts;
  std::string cur;
  for (char c : text) {
    if (c == delim) {
      parts.push_back(cur);
      cur.clear();
    } else {
      cur.push_back(c);
    }
  }
  parts.push_back(cur);
  return parts;
}

std::string StripPrefix(const std::string& value, const std::string& prefix) {
  if (value.rfind(prefix, 0) == 0) {
    return value.substr(prefix.size());
  }
  return value;
}

std::string NormalizedIdFromAddress(const std::string& address) {
  const auto tokens = TokenizeSignature(address);
  std::string id;
  for (size_t i = 0; i < tokens.size(); ++i) {
    if (i > 0) id.push_back('_');
    id += tokens[i];
  }
  return id;
}

std::optional<double> OptNumber(const Json& node, const std::string& key) {
  if (!node.IsObject() || !node.Has(key) || !node.At(key).IsNumber()) {
    return std::nullopt;
  }
  return node.At(key).AsNumber();
}

std::optional<double> ParseMetaNumberValue(const Json& value) {
  if (value.IsNumber()) {
    return value.AsNumber();
  }
  if (value.IsString()) {
    try {
      return std::stod(value.AsString());
    } catch (...) {
      return std::nullopt;
    }
  }
  return std::nullopt;
}

std::optional<double> OptMetaNumber(const Json& node, const std::string& key) {
  if (!node.IsObject() || !node.Has("meta") || !node.At("meta").IsArray()) {
    return std::nullopt;
  }

  for (const auto& meta : node.At("meta").AsArray()) {
    if (!meta.IsObject() || !meta.Has(key)) {
      continue;
    }

    auto parsed = ParseMetaNumberValue(meta.At(key));
    if (parsed.has_value()) {
      return parsed;
    }
  }

  return std::nullopt;
}

std::string OptString(const Json& node, const std::string& key, const std::string& fallback = "") {
  if (!node.IsObject() || !node.Has(key) || !node.At(key).IsString()) {
    return fallback;
  }
  return node.At(key).AsString();
}

bool IsGraphType(const std::string& type) {
  return type.find("graph") != std::string::npos;
}

ControlKind ResolveKind(const std::string& ui_type,
                        double min_value,
                        double max_value,
                        double step,
                        double init) {
  if (ui_type == "checkbox" || ui_type == "button") {
    return ControlKind::kBool;
  }

  const bool maybe_int = step >= 1.0 && IsIntegerLike(min_value) && IsIntegerLike(max_value) &&
                         IsIntegerLike(init);
  if (maybe_int) {
    return ControlKind::kInt;
  }
  return ControlKind::kFloat;
}

void ExtractModuleTrack(const std::string& address, std::string* module, std::string* track) {
  const auto parts = Split(address, '/');
  if (parts.size() > 3) {
    *module = StripPrefix(parts[3], "v:");
  }

  if (parts.size() > 4) {
    const std::string part4 = parts[4];
    if (part4.rfind("v:", 0) == 0) {
      *track = StripPrefix(part4, "v:");
      return;
    }

    // Newer Faust labels can expose mixer tracks as "/v:Mixer/Kick" (without "v:" on part 4).
    if (*module == "Mixer") {
      *track = part4;
    }
  }
}

void TraverseUi(const Json& node,
                std::vector<ControlDef>* controls,
                std::unordered_set<std::string>* used_ids,
                std::map<std::string, std::map<std::string, std::vector<std::string>>>* groups) {
  if (!node.IsObject()) {
    return;
  }

  if (node.Has("items") && node.At("items").IsArray()) {
    for (const auto& child : node.At("items").AsArray()) {
      TraverseUi(child, controls, used_ids, groups);
    }
  }

  if (!node.Has("address") || !node.At("address").IsString()) {
    return;
  }

  ControlDef c;
  c.label = OptString(node, "label", "");
  c.shortname = OptString(node, "shortname", "");
  c.ui_type = OptString(node, "type", "");
  c.address_json = node.At("address").AsString();

  const auto min_value = OptNumber(node, "min").value_or(OptMetaNumber(node, "min").value_or(0.0));
  const auto max_value = OptNumber(node, "max").value_or(OptMetaNumber(node, "max").value_or(1.0));
  const auto step_value = OptNumber(node, "step").value_or(OptMetaNumber(node, "step").value_or(0.0));
  const auto init_value = OptNumber(node, "init").value_or(OptMetaNumber(node, "init").value_or(min_value));

  c.min_value = min_value;
  c.max_value = max_value;
  c.step = step_value;
  c.init = init_value;

  c.rw = !IsGraphType(c.ui_type);
  c.kind = ResolveKind(c.ui_type, c.min_value, c.max_value, c.step, c.init);

  ExtractModuleTrack(c.address_json, &c.module, &c.track);
  if (c.module == "Sequencer" && c.address_json.find("Transport/Play") != std::string::npos) {
    return;
  }
  c.signature = TokenizeSignature(c.address_json);

  std::string id = c.shortname.empty() ? NormalizedIdFromAddress(c.address_json) : c.shortname;
  if (used_ids->find(id) != used_ids->end()) {
    id = id + "_" + std::to_string(controls->size());
  }
  used_ids->insert(id);
  c.id = id;

  controls->push_back(c);
  (*groups)[c.module][c.track].push_back(c.id);
}

Json BuildGroupsJson(const std::map<std::string, std::map<std::string, std::vector<std::string>>>& grouped) {
  Json root = Json::MakeObject();

  for (const auto& mod : grouped) {
    Json mod_obj = Json::MakeObject();
    Json tracks = Json::MakeObject();

    for (const auto& tr : mod.second) {
      Json ids = Json::MakeArray();
      for (const auto& id : tr.second) {
        ids.PushBack(Json(id));
      }

      const std::string track_name = tr.first.empty() ? "_global" : tr.first;
      tracks.AsObject()[track_name] = ids;
    }

    mod_obj.AsObject()["tracks"] = tracks;
    root.AsObject()[mod.first] = mod_obj;
  }

  return root;
}

}  // namespace

FaustSchema FaustJsonSchema::Load(const std::string& json_path) {
  const std::string raw = ReadFile(json_path);
  const Json root = Json::Parse(raw);

  if (!root.IsObject()) {
    throw std::runtime_error("Invalid Faust JSON root");
  }

  FaustSchema out;
  out.name = OptString(root, "name", "bazz");

  std::map<std::string, std::map<std::string, std::vector<std::string>>> grouped;
  std::unordered_set<std::string> used_ids;

  if (root.Has("ui") && root.At("ui").IsArray()) {
    for (const auto& node : root.At("ui").AsArray()) {
      TraverseUi(node, &out.controls, &used_ids, &grouped);
    }
  }

  out.groups = BuildGroupsJson(grouped);
  return out;
}

}  // namespace tr
