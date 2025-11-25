#include "core/log_config.h"

namespace modules {
namespace logger {

void LogConfig::merge(const LogConfig& other) {
    // 如果other的配置项非空/非默认值，则覆盖
    if (!other.log_dir.empty()) {
        log_dir = other.log_dir;
    }
    if (!other.log_file_prefix.empty()) {
        log_file_prefix = other.log_file_prefix;
    }
    if (!other.log_file_suffix.empty()) {
        log_file_suffix = other.log_file_suffix;
    }
    if (other.max_file_size_mb > 0) {
        max_file_size_mb = other.max_file_size_mb;
    }
    if (other.max_file_count > 0) {
        max_file_count = other.max_file_count;
    }
    enable_console_output = other.enable_console_output;
    enable_file_output = other.enable_file_output;
    min_level = other.min_level;
    max_level = other.max_level;
    async_mode = other.async_mode;
    if (other.async_queue_size > 0) {
        async_queue_size = other.async_queue_size;
    }
    if (!other.log_pattern.empty()) {
        log_pattern = other.log_pattern;
    }
    enable_thread_id = other.enable_thread_id;
    enable_file_location = other.enable_file_location;
}

} // namespace logger
} // namespace modules

