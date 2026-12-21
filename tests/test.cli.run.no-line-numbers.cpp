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
    "--no-skipped-summary",
};

} // namespace

TEST_CASE("[subprocess] Failing assertion" * subprocess::only()) {
    CHECK(false);
}

TEST_SUITE("Line numbers can be excluded with --no-line-numbers / -nln") {

    TEST_CASE("Without --no-line-numbers") {
        auto exe = executable::current();
        auto result = exe.run(args);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-line-numbers.cpp:20:
            TEST CASE:  [subprocess] Failing assertion

            test.cli.run.no-line-numbers.cpp:21: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --no-line-numbers") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--no-line-numbers"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-line-numbers.cpp:0:
            TEST CASE:  [subprocess] Failing assertion

            test.cli.run.no-line-numbers.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
