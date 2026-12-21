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

TEST_SUITE("Subprocess tests" * subprocess::only()) {
    TEST_CASE("Failing assertion") {
        CHECK(false);
    }
}

TEST_SUITE("GNU-style file/lines can be selected with --gnu-file-line / -gfl") {

    TEST_CASE("With --gnu-file=line=true (GNU-style)") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--gnu-file-line"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.gnu-file-line.cpp:21:
            TEST SUITE: Subprocess tests
            TEST CASE:  Failing assertion

            test.cli.run.gnu-file-line.cpp:22: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --gnu-file-line=false (MSVC-style)") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--gnu-file-line=false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.gnu-file-line.cpp(21):
            TEST SUITE: Subprocess tests
            TEST CASE:  Failing assertion

            test.cli.run.gnu-file-line.cpp(22): ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
