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

class test_case_class {
public:
    int foo() {
        return 1;
    }

protected:
    int bar() {
        return 2;
    }

private:
    int baz() {
        return 3;
    }

private:
    TEST_CASE_CLASS("[TEST_CASE_CLASS][subprocess] Foo" * subprocess::only()) {
        auto obj = test_case_class();
        CHECK(obj.foo() == 1);
    }

    TEST_CASE_CLASS("[TEST_CASE_CLASS][subprocess] Bar" * subprocess::only()) {
        auto obj = test_case_class();
        CHECK(obj.bar() == 2);
    }

    TEST_CASE_CLASS("[TEST_CASE_CLASS][subprocess] Baz" * subprocess::only()) {
        auto obj = test_case_class();
        CHECK(obj.baz() == 3);
    }

    TEST_CASE_CLASS("[TEST_CASE_CLASS] Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-case=*[TEST_CASE_CLASS][subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [TEST_CASE_CLASS][subprocess] Foo
                [TEST_CASE_CLASS][subprocess] Bar
                [TEST_CASE_CLASS][subprocess] Baz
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
                test.test-cases.class.cpp:0:
                TEST CASE:  [TEST_CASE_CLASS][subprocess] Foo

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.foo() == 1 ) is correct!
                  values: CHECK( 1 == 1 )

                ===============================================================================
                test.test-cases.class.cpp:0:
                TEST CASE:  [TEST_CASE_CLASS][subprocess] Bar

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.bar() == 2 ) is correct!
                  values: CHECK( 2 == 2 )

                ===============================================================================
                test.test-cases.class.cpp:0:
                TEST CASE:  [TEST_CASE_CLASS][subprocess] Baz

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.baz() == 3 ) is correct!
                  values: CHECK( 3 == 3 )

                ===============================================================================
                [doctest] test cases: 3 | 3 passed | 0 failed |
                [doctest] assertions: 3 | 3 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
};

class scenario_class {
public:
    int foo() {
        return 1;
    }

protected:
    int bar() {
        return 2;
    }

private:
    int baz() {
        return 3;
    }

private:
    SCENARIO_CLASS("[SCENARIO_CLASS][subprocess] Foo" * subprocess::only()) {
        auto obj = scenario_class();
        CHECK(obj.foo() == 1);
    }

    SCENARIO_CLASS("[SCENARIO_CLASS][subprocess] Bar" * subprocess::only()) {
        auto obj = scenario_class();
        CHECK(obj.bar() == 2);
    }

    SCENARIO_CLASS("[SCENARIO_CLASS][subprocess] Baz" * subprocess::only()) {
        auto obj = scenario_class();
        CHECK(obj.baz() == 3);
    }

    SCENARIO_CLASS("[SCENARIO_CLASS] Scenarios behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-case=*[SCENARIO_CLASS][subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                  Scenario: [SCENARIO_CLASS][subprocess] Foo
                  Scenario: [SCENARIO_CLASS][subprocess] Bar
                  Scenario: [SCENARIO_CLASS][subprocess] Baz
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
                test.test-cases.class.cpp:0:
                  Scenario: [SCENARIO_CLASS][subprocess] Foo

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.foo() == 1 ) is correct!
                  values: CHECK( 1 == 1 )

                ===============================================================================
                test.test-cases.class.cpp:0:
                  Scenario: [SCENARIO_CLASS][subprocess] Bar

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.bar() == 2 ) is correct!
                  values: CHECK( 2 == 2 )

                ===============================================================================
                test.test-cases.class.cpp:0:
                  Scenario: [SCENARIO_CLASS][subprocess] Baz

                test.test-cases.class.cpp:0: SUCCESS: CHECK( obj.baz() == 3 ) is correct!
                  values: CHECK( 3 == 3 )

                ===============================================================================
                [doctest] test cases: 3 | 3 passed | 0 failed |
                [doctest] assertions: 3 | 3 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
};
