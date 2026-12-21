/**
 * @file utils/reporters.h
 * @brief Provides an enumeration of reporter combinations used for testing
 */

#pragma once

#include <string>
#include <vector>

namespace utils {

/** @brief Metadata associated with a well-known reporter */
struct reporter {
    /** @brief Friendly name of the reporter */
    std::string name;

    /** @brief Associated file extension */
    std::string extension;

    /** @brief Command-line arguments required to select the reporter */
    std::vector<std::string> args;

    /** @return filename for use in fixtures */
    inline std::string filename() noexcept {
        return name + extension;
    }
};

/** @brief All well-known reporters */
namespace reporters {

namespace console {

/** @brief Standard console output */
static const auto plain = reporter{
    "console.plain",
    ".txt",
    {"--reporters=console"},
};

/** @brief Minimal console output */
static const auto minimal = reporter{
    "console.minimal",
    ".txt",
    {"--reporters=console", "--minimal"},
};

/** @brief Verbose console output */
static const auto verbose = reporter{
    "console.verbose",
    ".txt",
    {"--reporters=console", "--success"},
};

} // namespace console

/** @brief Doctest-style XML output */
static const auto xml = reporter{
    "xml",
    ".xml",
    {"--reporters=xml"},
};

/** @brief JUnit-style XML output */
static const auto junit = reporter{
    "junit",
    ".xml",
    {"--reporters=junit"},
};

// clang-format off
/** @brief Argument list of all reporters */
#define REPORTERS                                                                                                      \
    ::utils::reporters::console::plain,                                                                                \
    ::utils::reporters::console::minimal,                                                                              \
    ::utils::reporters::console::verbose,                                                                              \
    ::utils::reporters::xml,                                                                                           \
    ::utils::reporters::junit
// clang-format on

} // namespace reporters
} // namespace utils
