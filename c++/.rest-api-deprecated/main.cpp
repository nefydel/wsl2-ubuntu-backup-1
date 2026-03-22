#include "include/api/server.hpp"
#include "include/api/load_response.hpp"
#include <iostream>

int main() {
  api::Server server;

  server.get("/users/:id", [](api::Request req) -> api::Response {
    return api::Response::ok(R"({"id": )" + req.parameters["id"] + "}");
  });

  server.start(8080, []() -> void {
    std::cout << "Server started @ localhost:8080" << std::endl;
  });
  return 0;
}
