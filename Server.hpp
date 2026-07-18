#ifndef SERVER_HPP
#define SERVER_HPP

#include <vector>

class Server {
private:
    int listen_fd;
    std::vector<int> clients;

public:
    Server();
    Server(const Server& src);
    Server& operator=(const Server& rhs);
    ~Server();

    bool start();
    void run();
    void stop();
};
#endif
