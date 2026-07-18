#ifndef DAEMON_HPP
#define DAEMON_HPP

class Daemon {
private:
    int lock_fd;

public:
    Daemon();
    Daemon(const Daemon& src);
    Daemon& operator=(const Daemon& rhs);
    ~Daemon();

    bool init();
    void daemonize();
};

#endif
