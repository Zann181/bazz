#pragma once

#include "osc_codec.hpp"

#include <atomic>
#include <functional>
#include <thread>

namespace tr {

class OscReceiver {
 public:
  using MessageCallback = std::function<void(const OscMessage&)>;

  explicit OscReceiver(int port);
  ~OscReceiver();

  OscReceiver(const OscReceiver&) = delete;
  OscReceiver& operator=(const OscReceiver&) = delete;

  void Start(MessageCallback callback);
  void Stop();

 private:
  int port_ = 0;
  int sock_fd_ = -1;
  std::atomic<bool> running_ {false};
  std::thread thread_;
  MessageCallback callback_;
};

}  // namespace tr
