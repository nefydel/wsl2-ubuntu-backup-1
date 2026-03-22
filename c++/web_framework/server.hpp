#pragma once
// TCP Headers
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

// Routing Headers
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <unordered_map>

// Structs
#include "http_request.hpp"
#include "http_response.hpp"

namespace web {
class Server {
 public:
  int max_clients = 8;
  int server;
  int port;
  std::string static_dir = "./public";
  std::string root_file = "index.html";
  std::unordered_map<std::string,
                     std::function<web::HttpResponse(web::HttpRequest)>>
      dynamic_routes;

  Server(const int port) : port(port) {
    server = socket(AF_INET, SOCK_STREAM, 0);

    int flag = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &flag, sizeof(flag));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&address, sizeof(address));
    listen(server, max_clients);
  }

 private:
  web::HttpRequest parse_http(std::string http) {
    std::istringstream http_stream(http);

    web::HttpRequest http_msg;
    http_stream >> http_msg.method;
    http_stream >> http_msg.request_target;
    http_stream >> http_msg.protocol;

    return http_msg;
  }

  std::string get_content_type(std::string filepath) {
    size_t dot = filepath.find_last_of('.');
    if (dot == std::string::npos) return "text/html";

    std::string ext = filepath.substr(dot + 1);

    if (ext == "html") return "text/html";
    if (ext == "css") return "text/css";
    if (ext == "js") return "text/javascript";
    if (ext == "png") return "image/png";
    if (ext == "jpg" || ext == "jpeg") return "image/jpeg";

    return "application/octet-stream";
  }

 public:
   void add_route(std::string method, std::string route,
                 std::function<web::HttpResponse(web::HttpRequest)> callback) {
    dynamic_routes[method + " " + route] = callback;
  }

  void start() {
    while (true) {
      int client = accept(server, nullptr, nullptr);

      char buffer[4096] = {0};
      ssize_t bytes_received = recv(client, buffer, sizeof(buffer) - 1, 0);
      if (bytes_received <= 0) continue;

      web::HttpRequest http_request = parse_http(buffer);
      web::HttpResponse http_response;

      if (http_request.method == "GET") {
        std::string dynamic_key = http_request.method + " " + http_request.request_target;
        if (dynamic_routes.count(dynamic_key)) {
          // Dynamic Serving
          http_response = dynamic_routes[dynamic_key](http_request);
        } else {
          // Static Serving
          std::string filepath = static_dir + http_request.request_target;

          if (http_request.request_target == "/")
            filepath += root_file;
          else if (http_request.request_target.find('.') == std::string::npos)
            filepath += ".html";

          if (std::filesystem::exists(filepath)) {
            std::ifstream in_file(filepath, std::ios::binary);

            if (in_file.is_open()) {
              std::stringstream file_stringstream;
              file_stringstream << in_file.rdbuf();

              http_response.status_code = 200;
              http_response.content_type = get_content_type(filepath);
              http_response.body = file_stringstream.str();
            } else {
              http_response.status_code = 500;
            }
          } else {
            http_response.status_code = 404;
          }
        }
      }
      std::string http_reponse_packaged = http_response.package();
      write(client, http_reponse_packaged.c_str(), http_reponse_packaged.size());
      close(client);
    }
  }

  ~Server() { close(server); }
};
}  // namespace web
