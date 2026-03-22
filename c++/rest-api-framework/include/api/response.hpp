#pragma once
#include <sstream>
#include <string_view>
#include <unordered_map>
#include "create_status_message.hpp"

namespace api {
struct Response {
  std::string protocol = "HTTP/1.1";
  int status_code;
  std::string status_message;
  std::unordered_map<std::string, std::string> headers = {
      {"Content-Type", "application/json"}};
  std::string body;

  /* Constructor */
  Response(int _status_code)
      : status_code(_status_code),
        status_message(create_status_message(_status_code)) {}

  /* Instance Methods */
  Response& add_header(std::string header_key, std::string header_value) {
    headers[std::move(header_key)] = std::move(header_value);
    return *this;
  }

  Response& set_body(std::string _body) {
    body = std::move(_body);
    return *this;
  }

  std::string to_string() const {
    std::ostringstream response_stream;

    response_stream << protocol << " " << status_code << " " << status_message
                    << "\r\n";

    for (const auto& [header_key, header_value] : headers) {
      if (header_key != "Content-Length")
        response_stream << header_key << ": " << header_value << "\r\n";
    }

    response_stream << "Content-Length: " << std::to_string(body.size())
                    << "\r\n";
    response_stream << "\r\n" << body;

    return response_stream.str();
  }

  /* Factory Methods */
  static Response send(int status_code, std::string body) {
    Response response(status_code);
    response.body = std::move(body);
    return response;
  };

  static Response ok(std::string body) {
    return send(200, std::move(body));
  }

  static Response error(int error_code, std::string error_message) {
    return send(error_code, std::move(error_message));
  }
};
}  // namespace api
