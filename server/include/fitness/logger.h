#pragma once
#include <fstream>
#include <string>

namespace fitness {
class LogFile {
    std::ofstream stream_;
public:
    explicit LogFile(const std::string& path) : stream_(path, std::ios::app) {}
    bool isOpen() const noexcept { return stream_.is_open(); }
    void write(const std::string& message) { if (stream_) stream_ << message << '\\n'; }
};
}
