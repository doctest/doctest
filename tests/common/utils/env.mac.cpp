#include <utils/env.h>

#include <crt_externs.h>

namespace utils {
namespace env {

std::vector<std::string> enumerate() noexcept {
    auto **env = *_NSGetEnviron();
    if (env == nullptr) {
        return result;
    }

    auto begin = env;
    auto end = begin;
    while (*end != nullptr) {
        ++end;
    }

    return {begin, end};
}

} // namespace env
} // namespace utils
