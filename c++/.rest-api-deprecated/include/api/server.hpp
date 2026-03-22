#pragma once
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdint>
#include <functional>
#include <optional>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include "internals/_add_route.hpp"
#include "internals/_handle_client.hpp"
#include "internals/_send.hpp"
#include "request.hpp"
#include "response.hpp"

namespace api {
struct Server {
  int server, port;
  std::uint8_t max_clients = 8;
  std::unordered_map<std::string, std::function<api::Response(api::Request)>>
      routes;
  std::vector<std::function<std::optional<api::Response>(api::Request&)>>
      middleware;

  Server() {
    server = socket(AF_INET, SOCK_STREAM, 0);
    int flag = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &flag, sizeof(flag));
  }

  void start(int _port, std::function<void()> callback = []() {}) {
    port = _port;
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(_port);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&address, sizeof(address));

    listen(server, max_clients);

    if (callback) callback();

    while (true) {
      int client = accept(server, nullptr, nullptr);
      std::thread(_handle_client, std::ref(*this), client).detach();
    }
  }

  void get(std::string route,
           std::function<api::Response(api::Request)> callback) {
    _add_route(*this, "GET", route, callback);
  }

  void post(std::string route,
            std::function<api::Response(api::Request)> callback) {
    _add_route(*this, "POST", route, callback);
  }

  void put(std::string route,
           std::function<api::Response(api::Request)> callback) {
    _add_route(*this, "PUT", route, callback);
  }

  void del(std::string route,
           std::function<api::Response(api::Request)> callback) {
    _add_route(*this, "DELETE", route, callback);
  }

  void remove_route(std::string method, std::string route) {
    if (route[0] == '/') route.erase(0, 1);
    routes.erase(method + " " + route);
  }

  void use(
      std::function<std::optional<api::Response>(api::Request&)> callback) {
    middleware.push_back(callback);
  }
};
}  // namespace api
