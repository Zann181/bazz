#include "route_matcher.hpp"

#include <algorithm>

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

}  // namespace

RouteMatcher::RouteMatcher(const std::vector<ControlDef>& controls) : controls_(controls) {
  for (const auto& control : controls_) {
    const auto variants = BuildOscAddressVariants(control.address_json);
    for (const auto& variant : variants) {
      auto& exact_bucket = variant_to_control_ids_[variant];
      if (std::find(exact_bucket.begin(), exact_bucket.end(), control.id) == exact_bucket.end()) {
        exact_bucket.push_back(control.id);
      }

      const std::string key = SigKey(TokenizeSignature(variant));
      auto& bucket = sig_to_control_ids_[key];
      if (std::find(bucket.begin(), bucket.end(), control.id) == bucket.end()) {
        bucket.push_back(control.id);
      }
    }
  }
}

MatchResult RouteMatcher::Match(const std::set<std::string>& runtime_addresses) const {
  MatchResult out;
  std::set<std::string> bound_ids;

  for (const std::string& runtime : runtime_addresses) {
    const auto runtime_variants = BuildOscAddressVariants(runtime);

    std::vector<std::string> exact_candidates;
    for (const auto& runtime_variant : runtime_variants) {
      auto it = variant_to_control_ids_.find(runtime_variant);
      if (it == variant_to_control_ids_.end()) continue;
      for (const auto& id : it->second) {
        if (std::find(exact_candidates.begin(), exact_candidates.end(), id) == exact_candidates.end()) {
          exact_candidates.push_back(id);
        }
      }
    }

    std::vector<std::string> exact_unbound;
    for (const auto& id : exact_candidates) {
      if (bound_ids.find(id) == bound_ids.end()) {
        exact_unbound.push_back(id);
      }
    }

    if (exact_unbound.size() == 1) {
      out.control_to_runtime.emplace(exact_unbound.front(), runtime);
      bound_ids.insert(exact_unbound.front());
      continue;
    }

    if (exact_unbound.size() > 1) {
      // Ambiguous exact match: skip auto-binding to avoid cross-wiring controls.
      continue;
    }

    std::vector<std::string> sig_candidates;
    for (const auto& runtime_variant : runtime_variants) {
      const std::string key = SigKey(TokenizeSignature(runtime_variant));
      auto it = sig_to_control_ids_.find(key);
      if (it == sig_to_control_ids_.end()) continue;
      for (const auto& id : it->second) {
        if (std::find(sig_candidates.begin(), sig_candidates.end(), id) == sig_candidates.end()) {
          sig_candidates.push_back(id);
        }
      }
    }

    std::vector<std::string> sig_unbound;
    for (const auto& id : sig_candidates) {
      if (bound_ids.find(id) == bound_ids.end()) {
        sig_unbound.push_back(id);
      }
    }

    if (sig_unbound.size() == 1) {
      out.control_to_runtime.emplace(sig_unbound.front(), runtime);
      bound_ids.insert(sig_unbound.front());
    }
  }

  for (const auto& control : controls_) {
    if (out.control_to_runtime.find(control.id) == out.control_to_runtime.end()) {
      out.missing_control_ids.push_back(control.id);
    }
  }

  return out;
}

std::optional<std::string> RouteMatcher::TryMatchControlId(
    const std::string& runtime_address,
    const std::set<std::string>& already_bound) const {
  const auto runtime_variants = BuildOscAddressVariants(runtime_address);

  std::vector<std::string> exact_candidates;
  for (const auto& runtime_variant : runtime_variants) {
    auto it = variant_to_control_ids_.find(runtime_variant);
    if (it == variant_to_control_ids_.end()) continue;
    for (const auto& id : it->second) {
      if (std::find(exact_candidates.begin(), exact_candidates.end(), id) == exact_candidates.end()) {
        exact_candidates.push_back(id);
      }
    }
  }

  std::vector<std::string> exact_unbound;
  for (const auto& id : exact_candidates) {
    if (already_bound.find(id) == already_bound.end()) {
      exact_unbound.push_back(id);
    }
  }

  if (exact_unbound.size() == 1) {
    return exact_unbound.front();
  }

  if (exact_unbound.size() > 1) {
    return std::nullopt;
  }

  std::vector<std::string> sig_candidates;
  for (const auto& runtime_variant : runtime_variants) {
    const std::string key = SigKey(TokenizeSignature(runtime_variant));
    auto it = sig_to_control_ids_.find(key);
    if (it == sig_to_control_ids_.end()) {
      continue;
    }

    for (const std::string& id : it->second) {
      if (std::find(sig_candidates.begin(), sig_candidates.end(), id) == sig_candidates.end()) {
        sig_candidates.push_back(id);
      }
    }
  }

  std::vector<std::string> sig_unbound;
  for (const auto& id : sig_candidates) {
    if (already_bound.find(id) == already_bound.end()) {
      sig_unbound.push_back(id);
    }
  }

  if (sig_unbound.size() == 1) {
    return sig_unbound.front();
  }

  return std::nullopt;
}

}  // namespace tr
