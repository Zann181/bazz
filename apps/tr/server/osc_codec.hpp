#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace tr {

using OscArg = std::variant<int32_t, float, std::string, bool>;

struct OscMessage {
  std::string address;
  std::vector<OscArg> args;
};

std::vector<uint8_t> EncodeOscMessage(const std::string& address,
                                      const std::vector<OscArg>& args);

std::vector<OscMessage> DecodeOscPacket(const uint8_t* data, size_t size);

}  // namespace tr
