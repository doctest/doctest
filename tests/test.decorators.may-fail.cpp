#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <string>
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

TEST_SUITE("Test suite/case defaults") {

    /** A phony test suite detached from the current test context */
    const doctest::detail::TestSuite phony_test_suite{};

    /** A phony test case detached from the current test context */
    const doctest::detail::TestCase phony_test_case{[]() { /* empty */ }, __FILE__, __LINE__, phony_test_suite};

    TEST_CASE("Test suites must succeed by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_may_fail == false);
    }

    TEST_CASE("Test cases must succeed by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_may_fail == false);
    }

    TEST_CASE("Test suites can allow failures via the may_fail() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::may_fail());

        CHECK(ts.m_may_fail == true);
    }

    TEST_CASE("Test cases can allow failures via the may_fail() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::may_fail());

        CHECK(tc.m_may_fail == true);
    }

    TEST_CASE("Test cases can inherit permitted failures from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::may_fail());

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_may_fail == ts.m_may_fail);
    }
}

TEST_SUITE("[subprocess] Decorated test suite" * doctest::may_fail() * subprocess::only()) {
    TEST_CASE("[subprocess] Test case with no failures") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(true);
        SUBCASE("#3") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with a singular failure") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(false);
        SUBCASE("#3") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with multiple failures") {
        SUBCASE("#1") CHECK(false);
        SUBCASE("#2") CHECK(false);
        SUBCASE("#3") CHECK(false);
    }
}

TEST_CASE("Test cases only pass if the exact number of failures occur") {
    auto exe = executable::current();
    auto focus = arg_list{"--test-case=*[subprocess]*"};
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args + focus);

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #1

        test.decorators.may-fail.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #2

        test.decorators.may-fail.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #3

        test.decorators.may-fail.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with a singular failure
          #1

        test.decorators.may-fail.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with a singular failure
          #2

        test.decorators.may-fail.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with a singular failure
          #3

        test.decorators.may-fail.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with a singular failure

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #3

        Allowed to fail so marking it as not failed
        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with multiple failures
          #1

        test.decorators.may-fail.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with multiple failures
          #2

        test.decorators.may-fail.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with multiple failures
          #3

        test.decorators.may-fail.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.may-fail.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with multiple failures

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #3

        Allowed to fail so marking it as not failed
        ===============================================================================
        [doctest] test cases: 3 | 3 passed | 0 failed |
        [doctest] assertions: 9 | 5 passed | 4 failed |
        [doctest] Status: SUCCESS!
    )"));
}
