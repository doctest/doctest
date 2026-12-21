#include <doctest/doctest.h>
#include <doctest/parts/private/signals.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <csignal>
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

TEST_SUITE("SIGINT") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGINT);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGINT"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGINT
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGINT - Terminal interrupt signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("SIGILL") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGILL);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGILL"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGILL
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGILL - Illegal instruction signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("SIGFPE") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGFPE);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGFPE"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGFPE
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGFPE - Floating point error signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("SIGSEGV") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGSEGV);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGSEGV"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGSEGV
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGSEGV - Segmentation violation signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("SIGTERM") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGTERM);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGTERM"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGTERM
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGTERM - Termination request signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("SIGABRT") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGABRT);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=SIGABRT"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: SIGABRT
            TEST CASE:  [subprocess] Test case triggering a signal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: SIGABRT - Abort (abnormal termination) signal

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("Unknown signal") {
    TEST_CASE("[subprocess] Test case triggering a signal" * subprocess::only()) {
        raise(SIGCONT);
    }

    TEST_CASE("Executing a test case which raises a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=Unknown signal"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("[coverage] Manually processing a signal") {
    // FatalConditionHandler::handleSignal will result in an abnormal termination,
    // so coverage information will not be recorded properly

    TEST_CASE("[subprocess] Test case manually executing FatalConditionHandler::handleSignal" * subprocess::only()) {
        doctest::detail::FatalConditionHandler::handleSignal(SIGCONT);
    }

    TEST_CASE("Executing a test case which manually handles a signal") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[coverage]*", "--test-case=*[subprocess]*"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.unix.cpp:0:
            TEST SUITE: [coverage] Manually processing a signal
            TEST CASE:  [subprocess] Test case manually executing FatalConditionHandler::handleSignal

            test.signals.unix.cpp:0: FATAL ERROR: test case CRASHED: <unknown signal>

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
            ===============================================================================
            [doctest] test cases: 1 | 4294967295 passed | 2 failed |
            [doctest] assertions: 0 |          0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
        // NOTE: Doubled summary output is a side effect of calling FatalConditionHandler::handleSignal() directly
    }
}
