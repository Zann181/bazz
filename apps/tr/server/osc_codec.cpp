#include "osc_codec.hpp"

#include <arpa/inet.h>

#include <cstring>
#include <stdexcept>

namespace tr {
namespace {

void Pad4(std::vector<uint8_t>& out) {
  const size_t rem = out.size() % 4;
  if (rem != 0) {
    out.insert(out.end(), 4 - rem, 0);
  }
}

void AppendOscString(std::vector<uint8_t>& out, const std::string& value) {
  out.insert(out.end(), value.begin(), value.end());
  out.push_back(0);
  Pad4(out);
}

void AppendInt(std::vector<uint8_t>& out, int32_t value) {
  const int32_t net = htonl(value);
  const auto* ptr = reinterpret_cast<const uint8_t*>(&net);
  out.insert(out.end(), ptr, ptr + sizeof(net));
}

void AppendFloat(std::vector<uint8_t>& out, float value) {
  uint32_t bits = 0;
  static_assert(sizeof(bits) == sizeof(value), "float size mismatch");
  std::memcpy(&bits, &value, sizeof(bits));
  bits = htonl(bits);
  const auto* ptr = reinterpret_cast<const uint8_t*>(&bits);
  out.insert(out.end(), ptr, ptr + sizeof(bits));
}

bool ReadOscString(const uint8_t* data, size_t size, size_t* offset, std::string* out) {
  if (*offset >= size) return false;
  size_t end = *offset;
  while (end < size && data[end] != 0) {
    ++end;
  }
  if (end >= size) return false;

  out->assign(reinterpret_cast<const char*>(data + *offset), end - *offset);
  end += 1;
  *offset = (end + 3) & ~static_cast<size_t>(3);
  return *offset <= size;
}

bool DecodeMessage(const uint8_t* data, size_t size, OscMessage* message) {
  size_t offset = 0;
  if (!ReadOscString(data, size, &offset, &message->address)) {
    return false;
  }

  std::string tags;
  if (!ReadOscString(data, size, &offset, &tags)) {
    return false;
  }

  if (tags.empty() || tags[0] != ',') {
    return true;
  }

  for (size_t i = 1; i < tags.size(); ++i) {
    const char t = tags[i];
    switch (t) {
      case 'i': {
        if (offset + 4 > size) return false;
        int32_t net = 0;
        std::memcpy(&net, data + offset, sizeof(net));
        offset += 4;
        message->args.emplace_back(static_cast<int32_t>(ntohl(net)));
        break;
      }
      case 'f': {
        if (offset + 4 > size) return false;
        uint32_t net = 0;
        std::memcpy(&net, data + offset, sizeof(net));
        offset += 4;
        net = ntohl(net);
        float value = 0.0f;
        std::memcpy(&value, &net, sizeof(value));
        message->args.emplace_back(value);
        break;
      }
      case 's': {
        std::string value;
        if (!ReadOscString(data, size, &offset, &value)) return false;
        message->args.emplace_back(value);
        break;
      }
      case 'T':
        message->args.emplace_back(true);
        break;
      case 'F':
        message->args.emplace_back(false);
        break;
      default:
        return false;
    }
  }

  return true;
}

void DecodeBundle(const uint8_t* data, size_t size, std::vector<OscMessage>* out) {
  if (size < 16) return;
  size_t offset = 16;  // '#bundle\0' + timetag

  while (offset + 4 <= size) {
    int32_t net_size = 0;
    std::memcpy(&net_size, data + offset, sizeof(net_size));
    offset += 4;
    const int32_t elem_size = ntohl(net_size);
    if (elem_size <= 0 || offset + static_cast<size_t>(elem_size) > size) {
      return;
    }

    const uint8_t* elem_data = data + offset;
    if (elem_size >= 8 && std::memcmp(elem_data, "#bundle\0", 8) == 0) {
      DecodeBundle(elem_data, static_cast<size_t>(elem_size), out);
    } else {
      OscMessage msg;
      if (DecodeMessage(elem_data, static_cast<size_t>(elem_size), &msg)) {
        out->push_back(std::move(msg));
      }
    }

    offset += static_cast<size_t>(elem_size);
  }
}

}  // namespace

std::vector<uint8_t> EncodeOscMessage(const std::string& address,
                                      const std::vector<OscArg>& args) {
  if (address.empty() || address.front() != '/') {
    throw std::runtime_error("OSC address must start with '/'");
  }

  std::vector<uint8_t> packet;
  packet.reserve(128);

  AppendOscString(packet, address);

  std::string tags = ",";
  std::vector<uint8_t> payload;

  for (const auto& arg : args) {
    if (std::holds_alternative<int32_t>(arg)) {
      tags.push_back('i');
      AppendInt(payload, std::get<int32_t>(arg));
    } else if (std::holds_alternative<float>(arg)) {
      tags.push_back('f');
      AppendFloat(payload, std::get<float>(arg));
    } else if (std::holds_alternative<std::string>(arg)) {
      tags.push_back('s');
      AppendOscString(payload, std::get<std::string>(arg));
    } else {
      tags.push_back(std::get<bool>(arg) ? 'T' : 'F');
    }
  }

  AppendOscString(packet, tags);
  packet.insert(packet.end(), payload.begin(), payload.end());
  return packet;
}

std::vector<OscMessage> DecodeOscPacket(const uint8_t* data, size_t size) {
  std::vector<OscMessage> out;
  if (!data || size == 0) return out;

  if (size >= 8 && std::memcmp(data, "#bundle\0", 8) == 0) {
    DecodeBundle(data, size, &out);
    return out;
  }

  OscMessage msg;
  if (DecodeMessage(data, size, &msg)) {
    out.push_back(std::move(msg));
  }
  return out;
}

}  // namespace tr
