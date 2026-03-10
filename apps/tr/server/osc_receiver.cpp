#include "osc_receiver.hpp"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <stdexcept>

namespace tr {

OscReceiver::OscReceiver(int port) : port_(port) {}

OscReceiver::~OscReceiver() {
  Stop();
}

void OscReceiver::Start(MessageCallback callback) {
  if (running_) return;
  callback_ = std::move(callback);

  sock_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
  if (sock_fd_ < 0) {
    throw std::runtime_error("Cannot create OSC receiver socket");
  }

  int opt = 1;
  setsockopt(sock_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  struct timeval tv {};
  tv.tv_sec = 0;
  tv.tv_usec = 200000;
  setsockopt(sock_fd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  struct sockaddr_in addr {};
  std::memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(static_cast<uint16_t>(port_));
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sock_fd_, reinterpret_cast<const struct sockaddr*>(&addr), sizeof(addr)) != 0) {
    close(sock_fd_);
    sock_fd_ = -1;
    throw std::runtime_error("Failed to bind OSC receiver port");
  }

  running_ = true;
  thread_ = std::thread([this]() {
    uint8_t buffer[65535];
    while (running_) {
      struct sockaddr_in from {};
      socklen_t from_len = sizeof(from);
      const ssize_t n = recvfrom(sock_fd_, buffer, sizeof(buffer), 0,
                                 reinterpret_cast<struct sockaddr*>(&from), &from_len);
      if (n <= 0) {
        continue;
      }

      const auto messages = DecodeOscPacket(buffer, static_cast<size_t>(n));
      for (const auto& msg : messages) {
        if (callback_) {
          callback_(msg);
        }
      }
    }
  });
}

void OscReceiver::Stop() {
  if (!running_) return;
  running_ = false;

  if (sock_fd_ >= 0) {
    close(sock_fd_);
    sock_fd_ = -1;
  }

  if (thread_.joinable()) {
    thread_.join();
  }
}

}  // namespace tr
