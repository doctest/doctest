#include <utils/timer.h>
#define DOCTEST_CONFIG_GETCURRENTTICKS ::utils::timer::current_tick
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("Test suite" * subprocess::only()) {
    TEST_CASE("Test case 1") {
        timer::advance_by(std::chrono::milliseconds(123));
    }

    TEST_CASE("Test case 2") {
        timer::advance_by(std::chrono::milliseconds(456));
    }

    TEST_CASE("Test case 3") {
        timer::advance_by(std::chrono::milliseconds(789));
    }
}

TEST_CASE("Test cases duration can be displayed via --duration / -d") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--duration"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        test.cli.run.duration.cpp:0:
        TEST SUITE: Test suite
        TEST CASE:  Test case 1

        0.123000 s: Test case 1
        ===============================================================================
        test.cli.run.duration.cpp:0:
        TEST SUITE: Test suite
        TEST CASE:  Test case 2

        0.456000 s: Test case 2
        ===============================================================================
        test.cli.run.duration.cpp:0:
        TEST SUITE: Test suite
        TEST CASE:  Test case 3

        0.789000 s: Test case 3
        ===============================================================================
        [doctest] test cases: 3 | 3 passed | 0 failed |
        [doctest] assertions: 0 | 0 passed | 0 failed |
        [doctest] Status: SUCCESS!
    )"));
}
