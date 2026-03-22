#include <iostream>

#include "../include/api/load_response.hpp"
#include "../include/api/server.hpp"

int main() {
  api::Server server;

  // to add a GET route
  server.get("/customers", [](api::Request) -> api::Response {
    // build and return a response
    api::Response response(200);
    response.set_body(R"({"customers": ["jerry", "peter", "dennis"]})");
    return response;
  });

  // to add a GET route and responding with ok(body)
  server.get("/customers", [](api::Request) -> api::Response {
    // api::Response::ok(body) is a convenient shortcut
    return api::Response::ok(R"({"customers": ["jerry", "peter", "dennis"]})");
  });

  // to add a another GET route
  server.get("/patrons", [](api::Request) -> api::Response {
    // optionally use load_response(filepath) to return .json as api::Response
    return api::load_response("examples/database/patrons.json");
  });

  // to add a POST route that might return an error
  server.post("/notes", [](api::Request) -> api::Response {
    // if something can go wrong, return an error response this way
    return api::Response::error(404);
  });

  server.start(8080, []() {
    std::cout << "Server started at localhost:8080" << std::endl;
  });
  return 0;
}
