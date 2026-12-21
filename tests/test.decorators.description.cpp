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

    TEST_CASE("Test suites have no description by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_description == nullptr);
    }

    TEST_CASE("Test cases have no description by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_description == nullptr);
    }

    TEST_CASE("Test suites can gain a description via the description() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::description("Example"));

        CHECK(ts.m_description == std::string("Example"));
    }

    TEST_CASE("Test cases can gain a description via the description() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::description("Example"));

        CHECK(tc.m_description == std::string("Example"));
    }

    TEST_CASE("Test cases can inherit a description from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::description("Example"));

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_description == ts.m_description);
    }
}

TEST_SUITE("[subprocess] Decorated test suite" * doctest::description("Example") * subprocess::only()) {
    TEST_CASE("[subprocess] Undecorated test case") {
        CHECK(true);
    }
}

TEST_SUITE("[subprocess] Undecorated test suite" * subprocess::only()) {
    TEST_CASE("[subprocess] Decorated test case" * doctest::description("Example")) {
        CHECK(true);
    }
}

TEST_CASE("Descriptions show up in reporter output") {
    auto exe = executable::current();
    auto focus = arg_list{"--test-case=*[subprocess]*"};
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args + focus);

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        test.decorators.description.cpp:0:
        DESCRIPTION: Example
        TEST SUITE: [subprocess] Decorated test suite
        TEST CASE:  [subprocess] Undecorated test case

        test.decorators.description.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        test.decorators.description.cpp:0:
        DESCRIPTION: Example
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Decorated test case

        test.decorators.description.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        ===============================================================================
        [doctest] test cases: 2 | 2 passed | 0 failed |
        [doctest] assertions: 2 | 2 passed | 0 failed |
        [doctest] Status: SUCCESS!
    )"));
}
