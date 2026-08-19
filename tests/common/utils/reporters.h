/**
 * @file utils/reporters.h
 * @brief Provides an enumeration of reporter combinations used for testing
 */

#pragma once

#include <functional>
#include <string>
#include <vector>

/** @private Declaration of all functions required by @ref doctest::IReporter */
#define UTILS_REPORTER_DECLS()                                                                                         \
    void report_query(const doctest::QueryData &) override;                                                            \
    void test_run_start() override;                                                                                    \
    void test_run_end(const doctest::TestRunStats &) override;                                                         \
    void test_case_reenter(const doctest::TestCaseData &) override;                                                    \
    void test_case_end(const doctest::CurrentTestCaseStats &) override;                                                \
    void test_case_exception(const doctest::TestCaseException &) override;                                             \
    void subcase_start(const doctest::SubcaseSignature &) override;                                                    \
    void subcase_end() override;                                                                                       \
    void log_assert(const doctest::AssertData &) override;                                                             \
    void log_message(const doctest::MessageData &) override;                                                           \
    void test_case_skipped(const doctest::TestCaseData &) override;                                                    \
    void test_case_start(const doctest::TestCaseData &) override;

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
static inline const auto plain = reporter{
    "console.plain",
    ".txt",
    {"--reporters=console"},
};

/** @brief Minimal console output */
static inline const auto minimal = reporter{
    "console.minimal",
    ".txt",
    {"--reporters=console", "--minimal"},
};

/** @brief Verbose console output */
static inline const auto verbose = reporter{
    "console.verbose",
    ".txt",
    {"--reporters=console", "--success"},
};

} // namespace console

/** @brief Doctest-style XML output */
static inline const auto xml = reporter{
    "xml",
    ".xml",
    {"--reporters=xml"},
};

/** @brief JUnit-style XML output */
static inline const auto junit = reporter{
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
