#pragma once
#include <unistd.h>
#include <string>

inline void _send(int client, std::string&& response) {
  write(client, response.c_str(), response.size());
  close(client);
}
