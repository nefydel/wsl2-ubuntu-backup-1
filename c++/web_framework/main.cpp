#include <iostream>

#include "server.hpp"
#include "http_response.hpp"
#include "http_request.hpp"

int main() {
  web::Server server(8080);

  // Routes
  server.add_route("GET", "/hi", [](web::HttpRequest req) -> web::HttpResponse {
    web::HttpResponse res;
    res.status_code = 200;
    res.content_type = "text/html";
    res.body = "<h1>HELLO!!</h1>";
    return res;
  });

  server.add_route("GET", "/about", [](web::HttpRequest req) -> web::HttpResponse {
    web::HttpResponse res;
    res.status_code = 200;
    res.content_type = "text/html";
    res.body = "<h1>THIS IS THE ABOUT PAGE...</h1>";
    return res;
  });

  // Server Information
  std::cout << "Server started at localhost:" << server.port << std::endl;
  std::cout << "Max Clients: " << server.max_clients << std::endl;
  std::cout << "Static Directory: " << server.static_dir << std::endl;
  std::cout << "Root File: " << server.root_file << std::endl;

  std::cout << "Dynamic Routes:" << std::endl;
  for (auto& route : server.dynamic_routes) {
    std::cout << "-> " << route.first << std::endl;
  }

  server.start();
  return 0;
}
