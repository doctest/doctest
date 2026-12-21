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

/** @throws if @ref c is true */
inline void maybe_throw(bool c) {
    if (c) {
        throw std::exception();
    }
}

} // namespace

TEST_CASE("[subprocess] Failing CHECK_NOTHROW statement" * subprocess::only()) {
    CHECK_NOTHROW(maybe_throw(true));
}

TEST_CASE("[subprocess] Failing CHECK_THROWS statement" * subprocess::only()) {
    CHECK_THROWS(maybe_throw(false));
}

TEST_SUITE("Exception-related assertions can be skipped with --no-throw / -nt") {

    TEST_CASE("Without --no-throw") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-throw.cpp:0:
            TEST CASE:  [subprocess] Failing CHECK_NOTHROW statement

            test.cli.run.no-throw.cpp:0: ERROR: CHECK_NOTHROW( maybe_throw(true) ) THREW exception: "std::exception"

            ===============================================================================
            test.cli.run.no-throw.cpp:0:
            TEST CASE:  [subprocess] Failing CHECK_THROWS statement

            test.cli.run.no-throw.cpp:0: ERROR: CHECK_THROWS( maybe_throw(false) ) did NOT throw at all!

            ===============================================================================
            [doctest] test cases: 2 | 0 passed | 2 failed |
            [doctest] assertions: 2 | 0 passed | 2 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --no-throw") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(args + reporter.args + arg_list{"--no-throw"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.no-throw.cpp:0:
            TEST CASE:  [subprocess] Failing CHECK_NOTHROW statement

            test.cli.run.no-throw.cpp:0: ERROR: CHECK_NOTHROW( maybe_throw(true) ) THREW exception: "std::exception"

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
