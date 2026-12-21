#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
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

TEST_SUITE("[subprocess] Test cases" * subprocess::only()) {
    TEST_CASE("Successful assertion") {
        CHECK(true);
    }

    TEST_CASE("Failing assertion" * doctest::skip()) {
        CHECK(false);
    }
}

TEST_SUITE("Skipped tests can be forced to run with --no-skip / -ns") {

    TEST_CASE("Without --no-skip") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-skip.cpp:0:
            TEST SUITE: [subprocess] Test cases
            TEST CASE:  Successful assertion

            test.cli.run.no-skip.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 1 | 1 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --no-skip") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args + arg_list{"--no-skip"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-skip.cpp:0:
            TEST SUITE: [subprocess] Test cases
            TEST CASE:  Successful assertion

            test.cli.run.no-skip.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.run.no-skip.cpp:0:
            TEST SUITE: [subprocess] Test cases
            TEST CASE:  Failing assertion

            test.cli.run.no-skip.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
