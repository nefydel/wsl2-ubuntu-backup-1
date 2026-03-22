#pragma once
#include <sstream>
#include <string_view>
#include <unordered_map>

namespace api {
class Response {
  static constexpr std::string_view _create_status_message(int status_code) {
    switch (status_code) {
      case 100:
        return "Continue";
      case 101:
        return "Switching Protocols";
      case 102:
        return "Processing";
      case 103:
        return "Early Hints";

      case 200:
        return "OK";
      case 201:
        return "Created";
      case 202:
        return "Accepted";
      case 203:
        return "Non-Authoritative Information";
      case 204:
        return "No Content";
      case 205:
        return "Reset Content";
      case 206:
        return "Partial Content";
      case 207:
        return "Multi-Status";
      case 208:
        return "Already Reported";
      case 226:
        return "IM Used";

      case 300:
        return "Multiple Choices";
      case 301:
        return "Moved Permanently";
      case 302:
        return "Found";
      case 303:
        return "See Other";
      case 304:
        return "Not Modified";
      case 305:
        return "Use Proxy";
      case 307:
        return "Temporary Redirect";
      case 308:
        return "Permanent Redirect";

      case 400:
        return "Bad Request";
      case 401:
        return "Unauthorized";
      case 402:
        return "Payment Required";
      case 403:
        return "Forbidden";
      case 404:
        return "Not Found";
      case 405:
        return "Method Not Allowed";
      case 406:
        return "Not Acceptable";
      case 407:
        return "Proxy Authentication Required";
      case 408:
        return "Request Timeout";
      case 409:
        return "Conflict";
      case 410:
        return "Gone";
      case 411:
        return "Length Required";
      case 412:
        return "Precondition Failed";
      case 413:
        return "Payload Too Large";
      case 414:
        return "URI Too Long";
      case 415:
        return "Unsupported Media Type";
      case 416:
        return "Range Not Satisfiable";
      case 417:
        return "Expectation Failed";
      case 418:
        return "I'm a teapot";
      case 421:
        return "Misdirected Request";
      case 422:
        return "Unprocessable Entity";
      case 423:
        return "Locked";
      case 424:
        return "Failed Dependency";
      case 425:
        return "Too Early";
      case 426:
        return "Upgrade Required";
      case 428:
        return "Precondition Required";
      case 429:
        return "Too Many Requests";
      case 431:
        return "Request Header Fields Too Large";
      case 451:
        return "Unavailable For Legal Reasons";

      case 500:
        return "Internal Server Error";
      case 501:
        return "Not Implemented";
      case 502:
        return "Bad Gateway";
      case 503:
        return "Service Unavailable";
      case 504:
        return "Gateway Timeout";
      case 505:
        return "HTTP Version Not Supported";
      case 506:
        return "Variant Also Negotiates";
      case 507:
        return "Insufficient Storage";
      case 508:
        return "Loop Detected";
      case 510:
        return "Not Extended";
      case 511:
        return "Network Authentication Required";

      default:
        return "Unknown";
    }
  }

 public:
  std::string protocol = "HTTP/1.1";
  int status_code;
  std::string status_message;
  std::unordered_map<std::string, std::string> headers = {
      {"Content-Type", "application/json"}};
  std::string body;

  // Constructor
  Response(int _status_code)
      : status_code(_status_code),
        status_message(_create_status_message(_status_code)) {}

  // Instance Methods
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

  // Factory Methods
  static Response ok(const std::string& body) {
    Response response(200);
    response.set_body(body);
    return response;
  }

  static Response error(int error_code) {
    Response response(error_code);
    std::ostringstream response_stream;

    response_stream << R"({"status": )" << error_code << R"(, "error": ")"
                    << response.status_message
                    << R"(", "message": "The resource requested was not found or failed to open")"
                    << R"(})";

    response.set_body(response_stream.str());

    return response;
  }
};
}  // namespace api
