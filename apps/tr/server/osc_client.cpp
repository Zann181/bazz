#include "osc_client.hpp"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <stdexcept>

namespace tr {

OscClient::OscClient(const std::string& host, int port) {
  sock_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock_fd_ < 0) {
    throw std::runtime_error("Cannot create OSC UDP socket");
  }

  std::memset(&target_, 0, sizeof(target_));
  target_.sin_family = AF_INET;
  target_.sin_port = htons(static_cast<uint16_t>(port));

  if (inet_pton(AF_INET, host.c_str(), &target_.sin_addr) != 1) {
    close(sock_fd_);
    sock_fd_ = -1;
    throw std::runtime_error("Invalid OSC host: " + host);
  }
}

OscClient::~OscClient() {
  if (sock_fd_ >= 0) {
    close(sock_fd_);
  }
}

void OscClient::Send(const std::string& address, const std::vector<OscArg>& args) const {
  const std::vector<uint8_t> packet = EncodeOscMessage(address, args);

  const ssize_t sent = sendto(sock_fd_, packet.data(), packet.size(), 0,
                              reinterpret_cast<const struct sockaddr*>(&target_),
                              sizeof(target_));
  if (sent < 0) {
    throw std::runtime_error("sendto failed");
  }
}

}  // namespace tr
