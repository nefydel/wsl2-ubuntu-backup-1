#pragma once
#include <string>

namespace web {
struct HttpRequest {
  std::string method;
  std::string request_target;
  std::string protocol;
};
}  // namespace web
