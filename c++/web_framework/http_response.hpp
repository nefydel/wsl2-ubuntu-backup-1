#pragma once
#include <string>

namespace web {
struct HttpResponse {
  int status_code;
  std::string content_type;
  std::string body;

  std::string package() {
    std::string status_text;
    switch (status_code) {
      case 200:
        status_text = "OK";
        break;
      case 404:
        status_text = "Not Found";
        break;
      case 500:
        status_text = "Internal Server Error";
        break;
      default:
        status_text = "Unknown";
    }

    return "HTTP/1.1 " + std::to_string(status_code) + " " + status_text +
           "\r\n"
           "Content-Type: " +
           content_type +
           "\r\n"
           "Content-Length: " +
           std::to_string(body.size()) +
           "\r\n"
           "Connection: close\r\n"
           "\r\n" +
           body;
  }
};
}  // namespace web
