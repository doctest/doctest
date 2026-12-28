/**
 * @file utils/subprocess.h
 * @brief C++ convenience wrapper around sheredom/subprocess.h
 */

#pragma once

#include <doctest/parts/public/test_case.h>

#include <string>
#include <vector>

namespace utils {
namespace subprocess {

/** @brief Command-line options for @ref run */
enum class option : int {
    combined_stdout_stderr = 1u << 0,
    inherit_environment = 1u << 1,
    enable_async = 1u << 2,
    no_window = 1u << 3,
    search_user_path = 1u << 4,
};

/** @brief operator~ */
inline option operator~(option value) noexcept {
    auto mask = (1u << 5) - 1;
    return static_cast<option>(~static_cast<int>(value) & mask); // NOLINT
}

/** @brief operator| */
inline option operator|(option lhs, option rhs) noexcept {
    return static_cast<option>(static_cast<int>(lhs) | static_cast<int>(rhs)); // NOLINT
}

/** @brief operator& */
inline option operator&(option lhs, option rhs) noexcept {
    return static_cast<option>(static_cast<int>(lhs) & static_cast<int>(rhs)); // NOLINT
}

struct result {
    /** @brief Subprocess exit code */
    int exit_code;

    /** @brief Captured stdout content */
    std::string out;

    /** @brief Captured stderr content */
    std::string err;
};

/**
 * Runs the given executable as a subprocess.
 * Execution will be blocked until the subprocess terminates.
 */
result run(const std::string &exe, const std::vector<std::string> &args, option options);

/** @return true if the current process was launched via @ref subprocess::run */
bool is_subprocess() noexcept;

/** @brief Fusion of @p doctest::skip and @p doctest::focus targetting subprocesses */
struct only {
    inline void fill(doctest::detail::TestCase &state) const noexcept {
        state.m_focus = is_subprocess();
        state.m_skip = !is_subprocess();
    }

    inline void fill(doctest::detail::TestSuite &state) const noexcept {
        state.m_focus = is_subprocess();
        state.m_skip = !is_subprocess();
    }
};

} // namespace subprocess
} // namespace utils
