#include "Tintin_reporter.hpp"
#include <fstream>
#include <ctime>
#include <sys/stat.h>
#include <sys/types.h>

Tintin_reporter::Tintin_reporter() {}

Tintin_reporter::Tintin_reporter(const Tintin_reporter& src) {
    *this = src;
}

Tintin_reporter& Tintin_reporter::operator=(const Tintin_reporter& rhs) {
    (void)rhs;
    return *this;
}

Tintin_reporter::~Tintin_reporter() {}

void Tintin_reporter::log(const std::string& level, const std::string& message) const {
    mkdir("/var/log/matt_daemon", 0755);
    std::ofstream ofs("/var/log/matt_daemon/matt_daemon.log", std::ios_base::app);
    if (!ofs.is_open()) return;
    char timeStr[64];
    std::time_t t = std::time(NULL);
    // [DD/MM/YYYY-HH:MM:SS]
    std::strftime(timeStr, sizeof(timeStr), "[%d/%m/%Y-%H:%M:%S]", std::localtime(&t));
    ofs << timeStr << " [ " << level << " ] - Matt_daemon: " << message << "\n";
    ofs.close();
}
