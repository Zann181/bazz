#include "common.hpp"

#include <algorithm>
#include <cmath>
#include <cctype>

namespace tr {

bool ControlValueEquals(const ControlValue& a, const ControlValue& b) {
  if (a.index() != b.index()) {
    return false;
  }

  if (std::holds_alternative<bool>(a)) {
    return std::get<bool>(a) == std::get<bool>(b);
  }
  if (std::holds_alternative<double>(a)) {
    return std::abs(std::get<double>(a) - std::get<double>(b)) < 1e-6;
  }
  return std::get<std::string>(a) == std::get<std::string>(b);
}

bool SyncStateEquals(const SyncState& a, const SyncState& b) {
  if (a.status != b.status) return false;
  if (a.mapped_controls != b.mapped_controls) return false;
  if (a.total_controls != b.total_controls) return false;
  if (a.mapping_revision != b.mapping_revision) return false;
  if (a.missing_routes.size() != b.missing_routes.size()) return false;
  for (size_t i = 0; i < a.missing_routes.size(); ++i) {
    if (a.missing_routes[i] != b.missing_routes[i]) return false;
  }
  if (a.blocked_virtual != b.blocked_virtual) return false;
  return true;
}

std::vector<std::string> TokenizeSignature(const std::string& text) {
  std::vector<std::string> tokens;
  std::string cur;

  for (char ch : text) {
    const unsigned char c = static_cast<unsigned char>(ch);
    if (std::isalnum(c)) {
      cur.push_back(static_cast<char>(std::tolower(c)));
    } else if (!cur.empty()) {
      tokens.push_back(cur);
      cur.clear();
    }
  }

  if (!cur.empty()) {
    tokens.push_back(cur);
  }

  return tokens;
}

std::vector<std::string> BuildOscAddressVariants(const std::string& path) {
  std::vector<std::string> out;
  if (path.empty()) return out;

  auto collapse_underscores = [](const std::string& s) {
    std::string collapsed;
    collapsed.reserve(s.size());
    bool prev_us = false;
    for (char ch : s) {
      if (ch == '_') {
        if (!prev_us) {
          collapsed.push_back(ch);
        }
        prev_us = true;
      } else {
        collapsed.push_back(ch);
        prev_us = false;
      }
    }
    return collapsed;
  };

  auto push_unique = [&](const std::string& candidate) {
    if (candidate.empty()) return;
    if (std::find(out.begin(), out.end(), candidate) == out.end()) {
      out.push_back(candidate);
    }
  };

  auto strip_first_segment = [](const std::string& s) -> std::string {
    if (s.empty() || s.front() != '/') return "";
    const size_t pos = s.find('/', 1);
    if (pos == std::string::npos || pos + 1 >= s.size()) return "";
    return "/" + s.substr(pos + 1);
  };

  auto replace_all = [](const std::string& s,
                        const std::string& from,
                        const std::string& to) -> std::string {
    if (from.empty()) return s;
    std::string out_s = s;
    size_t pos = 0;
    while ((pos = out_s.find(from, pos)) != std::string::npos) {
      out_s.replace(pos, from.size(), to);
      pos += to.size();
    }
    return out_s;
  };

  auto push_family = [&](const std::string& candidate) {
    if (candidate.empty()) return;
    push_unique(candidate);
    push_unique(collapse_underscores(candidate));

    const std::string stripped = strip_first_segment(candidate);
    if (!stripped.empty()) {
      push_unique(stripped);
      push_unique(collapse_underscores(stripped));
    }
  };

  auto push_transport_aliases = [&](const std::string& candidate) {
    if (candidate.empty()) return;
    const std::vector<std::string> params = {"Play", "BPM", "StepIdx"};
    const std::vector<std::string> prefixes = {"/Transport", ":Transport"};
    for (const auto& prefix : prefixes) {
      for (const auto& param : params) {
        const std::string slash_pat = prefix + "/" + param;
        const std::string us_pat = prefix + "_" + param;

        size_t pos = candidate.find(slash_pat);
        if (pos != std::string::npos) {
          std::string swapped = candidate;
          swapped.replace(pos, slash_pat.size(), us_pat);
          push_family(swapped);
        }

        pos = candidate.find(us_pat);
        if (pos != std::string::npos) {
          std::string swapped = candidate;
          swapped.replace(pos, us_pat.size(), slash_pat);
          push_family(swapped);
        }
      }
    }
  };

  // Original family.
  push_family(path);
  push_transport_aliases(path);

  // Faust OSC can expose both '/v:' and '_v:' route forms; keep both as aliases.
  const std::string slash_to_us = replace_all(path, "/v:", "_v:");
  if (slash_to_us != path) {
    push_family(slash_to_us);
    push_transport_aliases(slash_to_us);
  }

  const std::string us_to_slash = replace_all(path, "_v:", "/v:");
  if (us_to_slash != path) {
    push_family(us_to_slash);
    push_transport_aliases(us_to_slash);
  }

  return out;
}

std::string JsonEscape(const std::string& text) {
  std::string out;
  out.reserve(text.size() + 8);

  for (char c : text) {
    switch (c) {
      case '\\': out += "\\\\"; break;
      case '"': out += "\\\""; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default: out.push_back(c); break;
    }
  }

  return out;
}

std::string ToLower(const std::string& text) {
  std::string out = text;
  std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return out;
}

bool IsIntegerLike(double value) {
  const double rounded = std::round(value);
  return std::abs(value - rounded) < 1e-9;
}

}  // namespace tr
