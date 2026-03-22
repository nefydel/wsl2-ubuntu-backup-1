#pragma once
#include <utility>

#include "../request.hpp"
#include "../response.hpp"
#include "../server.hpp"
#include "_send.hpp"

inline api::Response _handle_routing(api::Server& server,
                                     api::Request&& request) {
  const std::string route_key = request.method + " " + request.target.substr(1);

  if (server.routes.count(route_key)) {
    return server.routes[route_key](request);
  }

  return api::Response::error(404);
}

inline void _handle_middleware(api::Server& server, api::Request& request,
                               int client) {
  for (auto& middleware_callback : server.middleware) {
    const std::optional<api::Response> callback_return =
        middleware_callback(request);

    if (callback_return) {
      std::string serialized_response = callback_return->to_string();
      _send(client, std::move(serialized_response));
      return;
    };
  }
}

inline void _handle_client(api::Server& server, int client) {
  char buffer[4096] = {0};
  ssize_t bytes_received = recv(client, buffer, sizeof(buffer), 0);

  if (bytes_received <= 0) close(client);

  api::Request request(buffer);

  _handle_middleware(server, request, client);

  api::Response response = _handle_routing(server, std::move(request));
  std::string serialized_response = response.to_string();

  _send(client, std::move(serialized_response));
}
