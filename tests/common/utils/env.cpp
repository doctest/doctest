#include <utils/env.h>

#include <cstdlib>

namespace utils {
namespace env {

bool is_set(const std::string &key) noexcept {
    return std::getenv(key.c_str()) != nullptr; // NOLINT(concurrency-mt-unsafe)
}

std::string get(const std::string &key, const std::string &value_if_missing) noexcept {
    auto *value = std::getenv(key.c_str()); // NOLINT(concurrency-mt-unsafe)
    return (value == nullptr) ? value_if_missing : value;
}

} // namespace env
} // namespace utils
