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

/** @brief Example test case fixture */
struct background {
    /** @return a constant value */
    int value() noexcept {
        return 42;
    }
};

} // namespace

TEST_SUITE("[TEST_CASE_FIXTURE] Fixtured test cases") {

    TEST_CASE_FIXTURE(background, "[subprocess] Example" * subprocess::only()) {
        using test_case = std::decay<decltype(*this)>::type;
        static_assert(
            std::is_base_of<background, test_case>::value, "test case class should be a subtype of the fixture type"
        );

        static_assert(!std::is_const<test_case>::value, "test case is instantiated as a mutable object");

        CHECK(value() == 42);
    }

    TEST_CASE("Fixtured test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[TEST_CASE_FIXTURE]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [subprocess] Example
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 1
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.fixtures.cpp:0:
                TEST SUITE: [TEST_CASE_FIXTURE] Fixtured test cases
                TEST CASE:  [subprocess] Example

                test.test-cases.fixtures.cpp:0: SUCCESS: CHECK( value() == 42 ) is correct!
                  values: CHECK( 42 == 42 )

                ===============================================================================
                [doctest] test cases: 1 | 1 passed | 0 failed |
                [doctest] assertions: 1 | 1 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[SCENARIO_METHOD] Fixtured test cases") {

    SCENARIO_METHOD(background, "[subprocess] Example" * subprocess::only()) {
        using test_case = std::decay<decltype(*this)>::type;
        static_assert(
            std::is_base_of<background, test_case>::value, "test case class should be a subtype of the fixture type"
        );

        static_assert(!std::is_const<test_case>::value, "test case is instantiated as a mutable object");

        CHECK(value() == 42);
    }

    TEST_CASE("Fixtured scenarios behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[SCENARIO_METHOD]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                  Scenario: [subprocess] Example
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 1
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.fixtures.cpp:0:
                TEST SUITE: [SCENARIO_METHOD] Fixtured test cases
                  Scenario: [subprocess] Example

                test.test-cases.fixtures.cpp:0: SUCCESS: CHECK( value() == 42 ) is correct!
                  values: CHECK( 42 == 42 )

                ===============================================================================
                [doctest] test cases: 1 | 1 passed | 0 failed |
                [doctest] assertions: 1 | 1 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}
