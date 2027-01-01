#include <utils/env.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace utils {
namespace env {

std::vector<std::string> enumerate() noexcept {
    auto env = GetEnvironmentStringsA();
    if (env == nullptr) {
        return {};
    }

    // GetEnvironmentStringsA stores the ENV as a \0-delimited list
    auto result = std::vector<std::string>{};
    for (auto iter = env; *iter != '\0'; iter += std::strlen(iter) + 1) {
        result.push_back(iter);
    }

    FreeEnvironmentStringsA(env);
    return result;
}

} // namespace env
} // namespace utils
