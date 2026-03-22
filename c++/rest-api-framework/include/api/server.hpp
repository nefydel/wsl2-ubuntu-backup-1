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
#include <vector>

#include "request.hpp"
#include "response.hpp"

namespace api {
class Server {
  static void _send(int client, const std::string& response) {
    write(client, response.c_str(), response.size());
    close(client);
  }

  Response _handle_routing(const Request& request) {
    const std::string route_key =
        request.method + " " + request.target;

    if (routes.count(route_key)) return routes[route_key](request);

    return api::Response::error(404, R"(
        {
          "message": "Path not found"
        }
      )");
  }

  void _handle_middleware(Request& request, int client) {
    for (const auto& middleware_callback : middleware) {
      const std::optional<api::Response> callback_return =
          middleware_callback(request);

      if (callback_return) {
        std::string serialized_response = callback_return->to_string();
        _send(client, serialized_response);
        return;
      };
    }
  }

  void _handle_client(int client) {
    char buffer[4096] = {0};
    const ssize_t bytes_received = recv(client, buffer, sizeof(buffer), 0);
    if (bytes_received <= 0) close(client);

    api::Request request(buffer);

    _handle_middleware(request, client);

    api::Response response = _handle_routing(request);
    std::string serialized_response = response.to_string();
    _send(client, serialized_response);
  }

 public:
  std::uint8_t max_clients = 8;
  int server, port;
  std::unordered_map<std::string, std::function<api::Response(api::Request)>>
      routes;
  std::vector<std::function<std::optional<api::Response>(api::Request)>>
      middleware;

  Server() {
    server = socket(AF_INET, SOCK_STREAM, 0);

    int flag = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &flag, sizeof(flag));
  }

 public:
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
      std::thread(&Server::_handle_client, this, client).detach();
    }
  }

  void get(const std::string& route,
           std::function<api::Response(api::Request)> callback) {
    routes["GET " + route] = std::move(callback);
  }

  void post(const std::string& route,
            std::function<api::Response(api::Request)> callback) {
    routes["POST " + route] = std::move(callback);
  }

  void put(const std::string& route,
           std::function<api::Response(api::Request)> callback) {
    routes["PUT " + route] = std::move(callback);
  }

  void del(const std::string& route,
           std::function<api::Response(api::Request)> callback) {
    routes["DELETE " + route] = std::move(callback);
  }

  void use(std::function<std::optional<api::Response>(api::Request)> callback) {
    middleware.emplace_back(std::move(callback));
  }
};
}  // namespace api
