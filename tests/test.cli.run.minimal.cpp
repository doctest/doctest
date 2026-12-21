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

TEST_SUITE("Subprocess tests" * subprocess::only()) {
    TEST_CASE("Successful assertion") {
        CHECK(1 + 1 == 2);
    }

    TEST_CASE("Failing assertion") {
        CHECK(1 + 1 == 3);
    }
}

TEST_SUITE("Only failing assertions will be displayed with --minimal / -m") {

    TEST_CASE("Running a test suite with both passing and failing assertions") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--minimal"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.minimal.cpp:0:
            TEST SUITE: Subprocess tests
            TEST CASE:  Failing assertion

            test.cli.run.minimal.cpp:0: ERROR: CHECK( 1 + 1 == 3 ) is NOT correct!
              values: CHECK( 2 == 3 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("Running a test suite with only passing assertions") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--minimal", "--test-case=Successful assertion"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == "");
    }
}
