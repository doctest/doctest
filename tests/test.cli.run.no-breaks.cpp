#define DOCTEST_IS_DEBUGGER_ACTIVE is_subprocess
namespace {
/** @brief Alias to @ref utils::subprocess::is_subprocess */
extern bool is_subprocess();
} // namespace

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/debugger.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <csignal>
#include <iostream>
using namespace utils;

namespace {

/** @brief Alias to @ref utils::subprocess::is_subprocess */
inline bool is_subprocess() {
    return subprocess::is_subprocess();
}

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_CASE("[subprocess] Failing assertion" * subprocess::only()) {
    debugger::attach([] { std::cerr << "[debugger] Active" << std::endl; });
    CHECK(false);
    debugger::detach();
}

TEST_SUITE("Debugger signals can be disabled with --no-breaks / -nb") {

    TEST_CASE("Running without --no-breaks") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "[debugger] Active\n");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-breaks.cpp:0:
            TEST CASE:  [subprocess] Failing assertion

            test.cli.run.no-breaks.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("Running with --no-breaks") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(args + reporter.args + arg_list{"--no-breaks"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-breaks.cpp:0:
            TEST CASE:  [subprocess] Failing assertion

            test.cli.run.no-breaks.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
