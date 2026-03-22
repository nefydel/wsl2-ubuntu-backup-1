#pragma once
#include <sstream>
#include <unordered_map>
#include <vector>
#include <string_view>

namespace api {
struct Request {
  std::string method;
  std::string target;
  std::string protocol;
  std::unordered_map<std::string, std::string> headers;
  std::string body;

  std::unordered_map<std::string, std::string> parameters;

  Request(const std::string& raw_request) {
    std::istringstream request_stream(raw_request);

    request_stream >> method;
    request_stream >> target;
    request_stream >> protocol;

    std::string header_line;
    std::getline(request_stream, header_line);
    while (std::getline(request_stream, header_line)) {
      if (header_line == "\r") break;

      std::istringstream line_stream(header_line);

      std::string key;
      std::string value;

      line_stream >> key;

      getline(line_stream, value);
      value = value.substr(1, value.size() - 1);

      key.pop_back();

      headers.insert({key, value});
    }

    std::string body_line;
    while (std::getline(request_stream, body_line)) {
      body += body_line;
    }
  }
};
}  // namespace api
