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

    TEST_CASE("Test suites expect no failures by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_expected_failures == 0);
    }

    TEST_CASE("Test cases expect no failures by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_expected_failures == 0);
    }

    TEST_CASE("Test suites can expect failures via the description() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::expected_failures(42));

        CHECK(ts.m_expected_failures == 42);
    }

    TEST_CASE("Test cases can expect failures via the expected_failures() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::expected_failures(42));

        CHECK(tc.m_expected_failures == 42);
    }

    TEST_CASE("Test cases can inherit expected failures from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::expected_failures(42));

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_expected_failures == ts.m_expected_failures);
    }
}

TEST_SUITE("[subprocess] Decorated test suite" * doctest::expected_failures(3) * subprocess::only()) {
    TEST_CASE("[subprocess] Test case with no failures") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(true);
        SUBCASE("#3") CHECK(true);
        SUBCASE("#4") CHECK(true);
        SUBCASE("#5") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with less than three failures") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(true);
        SUBCASE("#3") CHECK(false);
        SUBCASE("#4") CHECK(true);
        SUBCASE("#5") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with exactly three failures") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(false);
        SUBCASE("#3") CHECK(false);
        SUBCASE("#4") CHECK(false);
        SUBCASE("#5") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with more than three failures") {
        SUBCASE("#1") CHECK(false);
        SUBCASE("#2") CHECK(false);
        SUBCASE("#3") CHECK(false);
        SUBCASE("#4") CHECK(false);
        SUBCASE("#5") CHECK(true);
    }
}

TEST_CASE("Test cases only pass if the exact number of failures occur") {
    auto exe = executable::current();
    auto focus = arg_list{"--test-case=*[subprocess]*"};
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args + focus);

    CHECK(result.exit_code != 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #1

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #2

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #3

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #4

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures
          #5

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with no failures

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #5

        Didn't fail exactly 3 times so marking it as failed!
        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures
          #1

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures
          #2

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures
          #3

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures
          #4

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures
          #5

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with less than three failures

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #5

        Didn't fail exactly 3 times so marking it as failed!
        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures
          #1

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures
          #2

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures
          #3

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures
          #4

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures
          #5

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with exactly three failures

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #5

        Failed exactly 3 times as expected so marking it as not failed!
        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures
          #1

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures
          #2

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures
          #3

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures
          #4

        test.decorators.expected-failures.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures
          #5

        test.decorators.expected-failures.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.expected-failures.cpp:0:
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Test case with more than three failures

        DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
          #5

        Didn't fail exactly 3 times so marking it as failed!
        ===============================================================================
        [doctest] test cases:  4 |  1 passed | 3 failed |
        [doctest] assertions: 20 | 12 passed | 8 failed |
        [doctest] Status: FAILURE!
    )"));
}
