#include <utils/env.h>

#include <cstdlib>

namespace utils {
namespace env {

bool is_set(std::string key) noexcept {
    return std::getenv(key.c_str()) != nullptr;
}

std::string get(std::string key, std::string value_if_missing) noexcept {
    auto *value = std::getenv(key.c_str());
    return (value == nullptr) ? value_if_missing : value;
}

} // namespace env
} // namespace utils
