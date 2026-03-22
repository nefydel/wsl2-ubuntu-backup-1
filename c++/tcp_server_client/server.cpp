// Foundational Headers
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// For Asynchronicity
#include <poll.h>
#include <vector>

// For std::string and printing
#include <iostream>

// For file handling
#include <fstream>
#include <sstream>

std::string extract_path(const char req[]) {
    std::string method, path;
    std::stringstream str_stream(req);
    str_stream >> method >> path;
    return path;
}

std::string parse(const char buffer[]) {
    std::ifstream in_file;

    // Extracting Path
    std::string path = extract_path(buffer);

    // Selecting Routes
    if (path == "/") in_file.open("index.html");
    else in_file.open(path.substr(1) + ".html");

    // Writing HTML
    std::stringstream html_buffer;
    html_buffer << in_file.rdbuf();

    std::string body;

    if (in_file.is_open()) body = html_buffer.str();
    else body = "<h1>ERR404: Route not found...<h1>";

    std::string header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " + std::to_string(body.size()) + "\r\n\r\n";
    std::string html = header + body;

    return html;
}

int main() {
    // Configuration Constants
    const in_addr_t ADDRESS = INADDR_ANY;
    const int PORT = 8080;
    const int MAX_CONNECTIONS = 128;

    // Socket Initialization
    int server = socket(AF_INET, SOCK_STREAM, 0);

    // Address Configuration
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = ADDRESS;
    address.sin_port = htons(PORT);

    // Socket-Address Binding
    bind(server, (struct sockaddr*)&address, sizeof(address));

    // Socket Listening State
    listen(server, MAX_CONNECTIONS);

    // Polling Initialization
    std::vector<pollfd> pollfds;
    pollfds.push_back({server, POLLIN, 0});

    std::cout << "Server is now accepting connections!" << std::endl;

    // Accepting Connections
    while (true) {
        poll(pollfds.data(), pollfds.size(), -1);

        for (int i = 0; i < pollfds.size(); i++) {

            if (pollfds[i].revents & POLLIN) {

                if (pollfds[i].fd == server) {

                    int client = accept(server, nullptr, nullptr);
                    pollfds.push_back({client, POLLIN, 0});

                } else {
                    // Handling Data
                    char buffer[65536];
                    ssize_t data = read(pollfds[i].fd, buffer, sizeof(buffer));

                    if (data < 0) {
                        std::cerr << "Client write failure (disturbance)" << std::endl;
                        break;
                    }
                    
                    if (data == 0) {
                        std::cerr << "Client write failure (disconnected)" << std::endl;
                        break;
                    }

                    // Routing
                    std::string html = parse(buffer);
                    write(pollfds[i].fd, html.c_str(), html.size());
                    
                    close(pollfds[i].fd);
                    pollfds.erase(pollfds.begin() + i);
                    i--;
                }
            }
        }
    }
    return 0;
}
