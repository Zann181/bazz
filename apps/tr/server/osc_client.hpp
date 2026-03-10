#pragma once

#include "osc_codec.hpp"

#include <netinet/in.h>

#include <string>
#include <vector>

namespace tr {

class OscClient {
 public:
  OscClient(const std::string& host, int port);
  ~OscClient();

  OscClient(const OscClient&) = delete;
  OscClient& operator=(const OscClient&) = delete;

  void Send(const std::string& address, const std::vector<OscArg>& args) const;

 private:
  int sock_fd_ = -1;
  struct sockaddr_in target_ {};
};

}  // namespace tr
