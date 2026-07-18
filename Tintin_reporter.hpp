#ifndef TINTIN_REPORTER_HPP
#define TINTIN_REPORTER_HPP

#include <string>

class Tintin_reporter {
public:
    Tintin_reporter();
    Tintin_reporter(const Tintin_reporter& src);
    Tintin_reporter& operator=(const Tintin_reporter& rhs);
    ~Tintin_reporter();

    void log(const std::string& level, const std::string& message) const;
};

#endif
