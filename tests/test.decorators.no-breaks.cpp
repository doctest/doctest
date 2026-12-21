#define DOCTEST_IS_DEBUGGER_ACTIVE is_subprocess
namespace {
/** @brief Alias to @ref utils::subprocess::is_subprocess */
extern bool is_subprocess();
} // namespace

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/debugger.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <string>
using namespace utils;

namespace {

/** @brief Alias to @ref utils::subprocess::is_subprocess */
bool is_subprocess() {
    return subprocess::is_subprocess();
}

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

    TEST_CASE("Test suites break into the debugger by default") {
        auto ts = phony_test_suite;
        CHECK(ts.m_no_breaks == false);
    }

    TEST_CASE("Test cases break into the debugger by default") {
        auto tc = phony_test_case;
        CHECK(tc.m_no_breaks == false);
    }

    TEST_CASE("Test suites can inhibit the debugger via the no_breaks() decorator") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::no_breaks());

        CHECK(ts.m_no_breaks == true);
    }

    TEST_CASE("Test cases can inhibit the debugger via the no_breaks() decorator") {
        auto tc = phony_test_case;
        static_cast<void>(tc * doctest::no_breaks());

        CHECK(tc.m_no_breaks == true);
    }

    TEST_CASE("Test cases can inherit inhibited debugging from their test suite") {
        auto ts = phony_test_suite;
        static_cast<void>(ts * doctest::no_breaks());

        doctest::detail::TestCase tc{[]() { /* empty */ }, __FILE__, __LINE__, ts};
        CHECK(tc.m_no_breaks == ts.m_no_breaks);
    }
}

TEST_SUITE("[subprocess] Undecorated test suite" * subprocess::only()) {

    TEST_CASE("[subprocess] Undecorated test case with no test failures") {
        auto triggered = false;
        debugger::attach([&] { triggered = true; });

        CHECK(true);
        MESSAGE("triggered := ", triggered);
        debugger::detach();
    }

    TEST_CASE("[subprocess] Undecorated test case with test failures") {
        auto triggered = false;
        debugger::attach([&] { triggered = true; });

        CHECK(false);
        MESSAGE("triggered := ", triggered);
        debugger::detach();
    }

    TEST_CASE("[subprocess] Decorated test case with no failures" * doctest::no_breaks()) {
        auto triggered = false;
        debugger::attach([&] { triggered = true; });

        CHECK(true);
        MESSAGE("triggered := ", triggered);
        debugger::detach();
    }

    TEST_CASE("[subprocess] Decorated test case with no failures" * doctest::no_breaks()) {
        auto triggered = false;
        debugger::attach([&] { triggered = true; });

        CHECK(false);
        MESSAGE("triggered := ", triggered);
        debugger::detach();
    }
}

TEST_CASE("Test cases do not break into the debugger") {
    auto exe = executable::current();
    auto focus = arg_list{"--test-case=*[subprocess]*"};
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args + focus);

    CHECK(result.exit_code != 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        ===============================================================================
        test.decorators.no-breaks.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Undecorated test case with no test failures

        test.decorators.no-breaks.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        test.decorators.no-breaks.cpp:0: MESSAGE: triggered := false

        ===============================================================================
        test.decorators.no-breaks.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Undecorated test case with test failures

        test.decorators.no-breaks.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        test.decorators.no-breaks.cpp:0: MESSAGE: triggered := true

        ===============================================================================
        test.decorators.no-breaks.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Decorated test case with no failures

        test.decorators.no-breaks.cpp:0: SUCCESS: CHECK( true ) is correct!
          values: CHECK( true )

        test.decorators.no-breaks.cpp:0: MESSAGE: triggered := false

        ===============================================================================
        test.decorators.no-breaks.cpp:0:
        TEST SUITE: [subprocess] Undecorated test suite
        TEST CASE:  [subprocess] Decorated test case with no failures

        test.decorators.no-breaks.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        test.decorators.no-breaks.cpp:0: MESSAGE: triggered := false

        ===============================================================================
        [doctest] test cases: 4 | 2 passed | 2 failed |
        [doctest] assertions: 4 | 2 passed | 2 failed |
        [doctest] Status: FAILURE!
    )"));
}
