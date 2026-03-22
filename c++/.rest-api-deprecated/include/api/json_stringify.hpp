#pragma once
#include <fstream>
#include <sstream>

namespace api {
inline std::string json_stringify(const std::ifstream& json) {
  std::stringstream buffer;
  buffer << json.rdbuf();
  return buffer.str();
}
}  // namespace api
