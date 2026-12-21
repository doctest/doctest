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

    TEST_CASE("Test suites produce output by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_no_output == false);
    }

    TEST_CASE("Test cases produce output by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_no_output == false);
    }

    TEST_CASE("Test suites can silence output via the no_output() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::no_output());

        CHECK(ts.m_no_output == true);
    }

    TEST_CASE("Test cases can silence output via the no_output() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::no_output());

        CHECK(tc.m_no_output == true);
    }

    TEST_CASE("Test cases can inherit silenced output from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::no_output());

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_no_output == ts.m_no_output);
    }
}

TEST_SUITE("[subprocess] Decorated test suite" * doctest::no_output() * subprocess::only()) {
    TEST_CASE("[subprocess] Test case with no failures") {
        SUBCASE("#1") CHECK(true);
        SUBCASE("#2") CHECK(true);
        SUBCASE("#3") CHECK(true);
    }

    TEST_CASE("[subprocess] Test case with multiple failures") {
        SUBCASE("#1") CHECK(false);
        SUBCASE("#2") CHECK(true);
        SUBCASE("#3") CHECK(false);
    }
}

TEST_CASE("Test cases produce no output") {
    auto exe = executable::current();
    auto focus = arg_list{"--test-case=*[subprocess]*"};
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args + focus);

    CHECK(result.exit_code != 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        [doctest] test cases: 2 | 1 passed | 1 failed |
        [doctest] assertions: 6 | 4 passed | 2 failed |
        [doctest] Status: FAILURE!
    )"));
}
