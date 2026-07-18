#include "Daemon.hpp"
#include "Server.hpp"
#include "Tintin_reporter.hpp"
#include <iostream>
#include <unistd.h>

bool g_running = true;

int main() {
    if (getuid() != 0) {
        std::cerr << "Matt_daemon needs to run as root." << std::endl;
        return 1;
    }

    Daemon daemon;
    if (!daemon.init()) {
        return 1;
    }

    daemon.daemonize();

    Tintin_reporter reporter;
    reporter.log("INFO", "Started.");

    Server server;
    if (!server.start()) {
        reporter.log("ERROR", "Failed to start server.");
        return 1;
    }

    server.run();

    return 0;
}
