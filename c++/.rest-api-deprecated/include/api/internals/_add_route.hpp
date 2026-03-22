#pragma once
#include <string>
#include <functional>
#include "../request.hpp"
#include "../response.hpp"
#include "../server.hpp"

inline void _add_route(api::Server server, const std::string& method, const std::string& route,
                std::function<api::Response(api::Request)> callback) {
if (route[0] == '/') route.erase(0, 1);
  server.routes[method + " " + route] = callback;
}
