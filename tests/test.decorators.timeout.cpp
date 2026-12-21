#include <utils/timer.h>
#define DOCTEST_CONFIG_GETCURRENTTICKS utils::timer::current_tick

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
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

    TEST_CASE("Test suites have no timeout by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_timeout <= 0.0);
    }

    TEST_CASE("Test cases have no timeout by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_timeout <= 0.0);
    }

    TEST_CASE("Test suites can attain a timeout via the description() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::timeout(1.0));

        CHECK(ts.m_timeout == doctest::Approx(1.0));
    }

    TEST_CASE("Test cases can expect failures via the expected_failures() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::timeout(1.0));

        CHECK(tc.m_timeout == doctest::Approx(1.0));
    }

    TEST_CASE("Test cases can inherit expected failures from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::expected_failures(42));

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_expected_failures == ts.m_expected_failures);
    }
}

TEST_SUITE("[subprocess] Undecorated test suite" * subprocess::only()) {
    TEST_CASE("[subprocess] Test case with no timeout") {
        timer::advance_by(std::chrono::milliseconds(100));
        CHECK(true);
    }

    TEST_CASE("[subprocess] Test case that completes within its timeout" * doctest::timeout(0.1)) {
        timer::advance_by(std::chrono::milliseconds(100));
        CHECK(true);
    }

    TEST_CASE("[subprocess] Test case that does not complete within its timeout" * doctest::timeout(0.1)) {
        timer::advance_by(std::chrono::milliseconds(100) + std::chrono::microseconds(1));
        CHECK(true);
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
        test.decorators.timeout.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Test case with no timeout

        test.decorators.timeout.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.timeout.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Test case that completes within its timeout

        test.decorators.timeout.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.timeout.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Test case that does not complete within its timeout

        test.decorators.timeout.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        Test case exceeded time limit of 0.100000!
        ===============================================================================
        [doctest] test cases: 3 | 2 passed | 1 failed |
        [doctest] assertions: 3 | 3 passed | 0 failed |
        [doctest] Status: FAILURE!
    )"));
}
