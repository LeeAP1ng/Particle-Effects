#ifndef MODULES_LOGGER_INCLUDE_LOGGER_H
#define MODULES_LOGGER_INCLUDE_LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <ctime>

namespace modules {
namespace logger {

class Logger {
    public:
        Logger();
        ~Logger();
    private:
        std::string log_file_path_;
        std::ofstream log_file_;
        std::mutex log_mutex_;
        std::time_t last_log_time_;
        std::string log_level_;
        std::string log_message_;
};
} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_LOGGER_H