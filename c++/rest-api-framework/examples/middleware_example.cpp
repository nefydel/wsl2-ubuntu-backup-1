#include <iostream>

#include "../include/api/server.hpp"

int main() {
  api::Server server;

  // to add middleware for all routes
  server.use([](api::Request& req) -> std::optional<api::Response> {
    // this middleware prints the path requested by the client
    std::cout << "A client accessed: " << req.target << std::endl;
    return {};  // returning { } means 'move to the next middleware/route'
  });

  server.use([](api::Request&) -> std::optional<api::Response> {
    // this intercepts all routes and returns a response
    return api::Response::ok(R"({"message": "i will intercept all routes"})");
  });

  server.get("/customers", [](api::Request) -> api::Response {
    // because we returned an api::Response on the last middleware,
    // this GET route will never be reached
    return api::Response::ok(
        R"({"message": "this route will never be reached..."})");
  });

  server.start(8080, []() {
    std::cout << "Server started at localhost:8080" << std::endl;
  });
  return 0;
}
