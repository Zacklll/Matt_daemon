#include "Server.hpp"
#include "Tintin_reporter.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <cstdio>

extern bool g_running;

Server::Server() : listen_fd(-1) {}

Server::Server(const Server& src) { *this = src; }

Server& Server::operator=(const Server& rhs) { 
    if (this != &rhs) {
        this->listen_fd = rhs.listen_fd;
        this->clients = rhs.clients;
    }
    return *this; 
}

Server::~Server() { stop(); }

bool Server::start() {
    Tintin_reporter reporter;
    reporter.log("INFO", "Creating server.");
    
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) return false;

    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(4242);

    if (bind(listen_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        return false;
    }

    if (listen(listen_fd, 3) < 0) {
        return false;
    }

    reporter.log("INFO", "Server created.");
    return true;
}

void Server::run() {
    Tintin_reporter reporter;
    reporter.log("INFO", "Entering Daemon mode.");
    
    char pidStr[32];
    sprintf(pidStr, "%d", getpid());
    reporter.log("INFO", std::string("started. PID: ") + pidStr + ".");

    fd_set readfds;
    while (g_running) {
        FD_ZERO(&readfds);
        FD_SET(listen_fd, &readfds);
        int max_sd = listen_fd;

        for (size_t i = 0; i < clients.size(); i++) {
            int sd = clients[i];
            if (sd > 0) FD_SET(sd, &readfds);
            if (sd > max_sd) max_sd = sd;
        }

        struct timeval timeout;
        timeout.tv_sec = 1; 
        timeout.tv_usec = 0;

        int activity = select(max_sd + 1, &readfds, NULL, NULL, &timeout);

        if ((activity < 0) && (errno != EINTR)) {
            break;
        }

        if (!g_running) break;

        if (activity > 0 && FD_ISSET(listen_fd, &readfds)) {
            struct sockaddr_in client_addr;
            socklen_t addrlen = sizeof(client_addr);
            int new_socket = accept(listen_fd, (struct sockaddr*)&client_addr, &addrlen);
            if (new_socket >= 0) {
                if (clients.size() < 3) {
                    clients.push_back(new_socket);
                } else {
                    close(new_socket);
                }
            }
        }

        for (std::vector<int>::iterator it = clients.begin(); it != clients.end(); ) {
            int sd = *it;
            if (FD_ISSET(sd, &readfds)) {
                char buffer[1024];
                memset(buffer, 0, 1024);
                int valread = read(sd, buffer, 1024);
                if (valread == 0) {
                    close(sd);
                    it = clients.erase(it);
                    continue;
                } else if (valread > 0) {
                    std::string msg(buffer);
                    size_t pos = msg.find('\n');
                    if (pos != std::string::npos) msg = msg.substr(0, pos);
                    if (!msg.empty() && msg[msg.length()-1] == '\r') msg = msg.substr(0, msg.length()-1);
                    
                    if (msg == "quit") {
                        reporter.log("INFO", "Request quit.");
                        g_running = false;
                    } else {
                        reporter.log("LOG", "User input: " + msg);
                    }
                }
            }
            ++it;
        }
    }

    reporter.log("INFO", "Quitting.");
}

void Server::stop() {
    for (size_t i = 0; i < clients.size(); i++) {
        close(clients[i]);
    }
    clients.clear();
    if (listen_fd >= 0) {
        close(listen_fd);
        listen_fd = -1;
    }
}
