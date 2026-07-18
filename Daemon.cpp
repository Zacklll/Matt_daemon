#include "Daemon.hpp"
#include "Tintin_reporter.hpp"
#include <unistd.h>
#include <cstdlib>
#include <sys/file.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <iostream>

extern bool g_running;

static void signal_handler(int sig) {
    (void)sig;
    Tintin_reporter reporter;
    reporter.log("INFO", "Signal handler.");
    g_running = false;
}

Daemon::Daemon() : lock_fd(-1) {}

Daemon::Daemon(const Daemon& src) { *this = src; }

Daemon& Daemon::operator=(const Daemon& rhs) { 
    if (this != &rhs) this->lock_fd = rhs.lock_fd;
    return *this; 
}

Daemon::~Daemon() {
    if (lock_fd >= 0) {
        close(lock_fd);
        unlink("/var/lock/matt_daemon.lock");
    }
}

bool Daemon::init() {
    int fd = open("/var/lock/matt_daemon.lock", O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        std::cerr << "Can't open :/var/lock/matt_daemon.lock" << std::endl;
        return false;
    }
    if (flock(fd, LOCK_EX | LOCK_NB) < 0) {
        std::cerr << "Can't open :/var/lock/matt_daemon.lock" << std::endl;
        close(fd);
        return false;
    }
    this->lock_fd = fd;
    return true;
}

void Daemon::daemonize() {
    pid_t pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    if (setsid() < 0) exit(EXIT_FAILURE);

    pid = fork();
    if (pid < 0) exit(EXIT_FAILURE);
    if (pid > 0) exit(EXIT_SUCCESS);

    umask(0);
    chdir("/");
    
    for (int x = sysconf(_SC_OPEN_MAX); x >= 0; x--) {
        if (x != this->lock_fd) close(x);
    }
    
    int fd_null = open("/dev/null", O_RDWR);
    if (fd_null != 0) { dup2(fd_null, 0); close(fd_null); }
    dup2(0, 1);
    dup2(0, 2);

    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);
}
