#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <windows.h>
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

TEST_SUITE("EXCEPTION_ILLEGAL_INSTRUCTION") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        RaiseException(EXCEPTION_ILLEGAL_INSTRUCTION, 0, 0, nullptr);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=EXCEPTION_ILLEGAL_INSTRUCTION"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0)
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.win32.cpp:0:
            TEST SUITE: EXCEPTION_ILLEGAL_INSTRUCTION
            TEST CASE:  [subprocess] Test case triggering a signal

            signals.cpp:0: FATAL ERROR: test case CRASHED: SIGILL - Illegal instruction signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("EXCEPTION_STACK_OVERFLOW") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        RaiseException(EXCEPTION_STACK_OVERFLOW, 0, 0, nullptr);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=EXCEPTION_STACK_OVERFLOW"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0)
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.win32.cpp:0:
            TEST SUITE: EXCEPTION_STACK_OVERFLOW
            TEST CASE:  [subprocess] Test case triggering a signal

            signals.cpp:0: FATAL ERROR: test case CRASHED: SIGSEGV - Stack overflow

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("EXCEPTION_ACCESS_VIOLATION") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 0, nullptr);
    }
    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=EXCEPTION_ACCESS_VIOLATION"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0)
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.win32.cpp:0:
            TEST SUITE: EXCEPTION_ACCESS_VIOLATION
            TEST CASE:  [subprocess] Test case triggering a signal

            signals.cpp:0: FATAL ERROR: test case CRASHED: SIGSEGV - Segmentation violation signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("EXCEPTION_INT_DIVIDE_BY_ZERO") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        RaiseException(EXCEPTION_INT_DIVIDE_BY_ZERO, 0, 0, nullptr);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=EXCEPTION_INT_DIVIDE_BY_ZERO"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0)
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.win32.cpp:0:
            TEST SUITE: EXCEPTION_INT_DIVIDE_BY_ZERO
            TEST CASE:  [subprocess] Test case triggering a signal

            signals.cpp:0: FATAL ERROR: test case CRASHED: Divide by zero error

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
