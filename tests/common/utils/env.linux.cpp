#include <utils/env.h>

extern "C" char **environ;

namespace utils {
namespace env {

std::vector<std::string> enumerate() noexcept {
    auto begin = environ;
    auto end = begin;
    while (*end != nullptr) {
        ++end;
    }

    return {begin, end};
}

} // namespace env
} // namespace utils
