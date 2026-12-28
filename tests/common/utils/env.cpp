#include <utils/env.h>
#include <doctest/parts/public/warnings.h>

#include <cstdlib>

namespace utils {
namespace env {

DOCTEST_MSVC_SUPPRESS_WARNING_WITH_PUSH(4996)

bool is_set(std::string key) noexcept {
    return std::getenv(key.c_str()) != nullptr; // NOLINT(concurrency-mt-unsafe)
}

std::string get(std::string key, std::string value_if_missing) noexcept {
    auto *value = std::getenv(key.c_str()); // NOLINT(concurrency-mt-unsafe)
    return (value == nullptr) ? value_if_missing : value;
}

DOCTEST_MSVC_SUPPRESS_WARNING_POP

} // namespace env
} // namespace utils
