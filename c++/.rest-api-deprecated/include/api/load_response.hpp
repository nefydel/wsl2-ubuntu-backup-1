#pragma once
#include <fstream>

#include "json_stringify.hpp"
#include "response.hpp"

namespace api {
inline Response load_response(std::string filepath) {
  std::ifstream json(std::move(filepath));
  if (!json) return Response::error(500);
  return Response::ok(api::json_stringify(json));
}
}  // namespace api
