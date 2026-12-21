#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <type_traits>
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

TEST_SUITE("[TEST_CASE] Test cases") {

    TEST_CASE("[subprocess] Foo" * subprocess::only()) {
        CHECK(true);
    }

    TEST_CASE("[subprocess] Bar" * subprocess::only()) {
        CHECK(true);
    }

    TEST_CASE("[subprocess] Baz" * subprocess::only()) {
        CHECK(true);
    }

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[TEST_CASE]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [subprocess] Foo
                [subprocess] Bar
                [subprocess] Baz
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 3
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [TEST_CASE] Test cases
                TEST CASE:  [subprocess] Foo

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [TEST_CASE] Test cases
                TEST CASE:  [subprocess] Bar

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [TEST_CASE] Test cases
                TEST CASE:  [subprocess] Baz

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 3 | 3 passed | 0 failed |
                [doctest] assertions: 3 | 3 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[SCENARIO] Test cases") {

    SCENARIO("[subprocess] Foo" * subprocess::only()) {
        CHECK(true);
    }

    SCENARIO("[subprocess] Bar" * subprocess::only()) {
        CHECK(true);
    }

    SCENARIO("[subprocess] Baz" * subprocess::only()) {
        CHECK(true);
    }

    TEST_CASE("Scenarios behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[SCENARIO]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                  Scenario: [subprocess] Foo
                  Scenario: [subprocess] Bar
                  Scenario: [subprocess] Baz
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 3
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [SCENARIO] Test cases
                  Scenario: [subprocess] Foo

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [SCENARIO] Test cases
                  Scenario: [subprocess] Bar

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.plain.cpp:0:
                TEST SUITE: [SCENARIO] Test cases
                  Scenario: [subprocess] Baz

                test.test-cases.plain.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 3 | 3 passed | 0 failed |
                [doctest] assertions: 3 | 3 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}
