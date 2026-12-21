#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief constants */
static constexpr auto x = 1;

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("[subprocess] Assertions" * subprocess::only()) {

    TEST_CASE("No failed assertions") {
        WARN(x > 0);
        CHECK(x > 0);
        REQUIRE(x > 0);
    }

    TEST_CASE("Multiple failed WARN assertions") {
        WARN(x == 2);
        WARN(x == 3);
        WARN(x == 4);
    }

    TEST_CASE("Multiple failed CHECK assertions") {
        CHECK(x == 2);
        CHECK(x == 3);
        CHECK(x == 4);
    }

    TEST_CASE("Multiple failed REQUIRE assertions") {
        REQUIRE(x == 2);
        REQUIRE(x == 3);
        REQUIRE(x == 4);
    }
}

TEST_SUITE("Test run can be aborted after a fixed number of failed checks via --abort-after / -aa") {

    TEST_CASE("Without --abort-after") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(reporter.args + args);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed WARN assertions

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 2 ) is NOT correct!
              values: WARN( 1 == 2 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 3 ) is NOT correct!
              values: WARN( 1 == 3 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 4 ) is NOT correct!
              values: WARN( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed CHECK assertions

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 2 ) is NOT correct!
              values: CHECK( 1 == 2 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 3 ) is NOT correct!
              values: CHECK( 1 == 3 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 4 ) is NOT correct!
              values: CHECK( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed REQUIRE assertions

            test.cli.run.abort-after.cpp:0: FATAL ERROR: REQUIRE( x == 2 ) is NOT correct!
              values: REQUIRE( 1 == 2 )

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 6 | 2 passed | 4 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --abort-after=1") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(reporter.args + args + arg_list{"--abort-after=1"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed WARN assertions

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 2 ) is NOT correct!
              values: WARN( 1 == 2 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 3 ) is NOT correct!
              values: WARN( 1 == 3 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 4 ) is NOT correct!
              values: WARN( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed CHECK assertions

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 2 ) is NOT correct!
              values: CHECK( 1 == 2 )

            Aborting - too many failed asserts!
            ===============================================================================
            [doctest] test cases: 3 | 2 passed | 1 failed |
            [doctest] assertions: 3 | 2 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --abort-after=3") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(reporter.args + args + arg_list{"--abort-after=3"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed WARN assertions

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 2 ) is NOT correct!
              values: WARN( 1 == 2 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 3 ) is NOT correct!
              values: WARN( 1 == 3 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 4 ) is NOT correct!
              values: WARN( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed CHECK assertions

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 2 ) is NOT correct!
              values: CHECK( 1 == 2 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 3 ) is NOT correct!
              values: CHECK( 1 == 3 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 4 ) is NOT correct!
              values: CHECK( 1 == 4 )

            Aborting - too many failed asserts!
            ===============================================================================
            [doctest] test cases: 3 | 2 passed | 1 failed |
            [doctest] assertions: 5 | 2 passed | 3 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --abort-after=999") {
        auto exe = executable::current();
        auto reporter = reporters::console::minimal;
        auto result = exe.run(reporter.args + args + arg_list{"--abort-after=999"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed WARN assertions

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 2 ) is NOT correct!
              values: WARN( 1 == 2 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 3 ) is NOT correct!
              values: WARN( 1 == 3 )

            test.cli.run.abort-after.cpp:0: WARNING: WARN( x == 4 ) is NOT correct!
              values: WARN( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed CHECK assertions

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 2 ) is NOT correct!
              values: CHECK( 1 == 2 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 3 ) is NOT correct!
              values: CHECK( 1 == 3 )

            test.cli.run.abort-after.cpp:0: ERROR: CHECK( x == 4 ) is NOT correct!
              values: CHECK( 1 == 4 )

            ===============================================================================
            test.cli.run.abort-after.cpp:0:
            TEST SUITE: [subprocess] Assertions
            TEST CASE:  Multiple failed REQUIRE assertions

            test.cli.run.abort-after.cpp:0: FATAL ERROR: REQUIRE( x == 2 ) is NOT correct!
              values: REQUIRE( 1 == 2 )

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 6 | 2 passed | 4 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
