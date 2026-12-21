#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <stdexcept>
using namespace utils;

namespace {

/** @brief Function which does not throw */
static inline void nothrow() {}

/** @brief Function which throws */
template <typename Exception, typename... Args>
static inline void throws(Args &&...args) {
    // Required to convince clang that this isn't a [[noreturn]] function
    volatile bool maybe = true;
    if (maybe) {
        throw Exception(std::forward<Args>(args)...);
    }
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

TEST_SUITE("[CHECK_NOTHROW] Exception-oriented assertions") {

    TEST_CASE("[subprocess] Non-throwing expression" * subprocess::only()) {
        CHECK_NOTHROW(nothrow());
    }

    TEST_CASE("[subprocess] Throwing expression" * subprocess::only()) {
        CHECK_NOTHROW(throws<std::exception>());
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_NOTHROW]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_NOTHROW] Exception-oriented assertions
            TEST CASE:  [subprocess] Non-throwing expression

            test.asserts.throw.cpp:0: SUCCESS: CHECK_NOTHROW( nothrow() ) didn't throw!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_NOTHROW] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression

            test.asserts.throw.cpp:0: ERROR: CHECK_NOTHROW( throws<std::exception>() ) THREW exception: "std::exception"

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_THROWS] Exception-oriented assertions") {

    TEST_CASE("[subprocess] Non-throwing expression" * subprocess::only()) {
        CHECK_THROWS(nothrow());
    }

    TEST_CASE("[subprocess] Throwing expression" * subprocess::only()) {
        CHECK_THROWS(throws<std::exception>());
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_THROWS]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS] Exception-oriented assertions
            TEST CASE:  [subprocess] Non-throwing expression

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS( nothrow() ) did NOT throw at all!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS( throws<std::exception>() ) threw as expected!

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_THROWS_WITH] Exception-oriented assertions") {

    TEST_CASE("[subprocess] Non-throwing expression" * subprocess::only()) {
        CHECK_THROWS_WITH(nothrow(), "message");
    }

    TEST_CASE("[subprocess] Throwing expression with expected message" * subprocess::only()) {
        CHECK_THROWS_WITH(throws<std::runtime_error>("message"), "message");
    }

    TEST_CASE("[subprocess] Throwing expression with non-expected message" * subprocess::only()) {
        CHECK_THROWS_WITH(throws<std::runtime_error>("different-message"), "message");
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_THROWS_WITH]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH] Exception-oriented assertions
            TEST CASE:  [subprocess] Non-throwing expression

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_WITH( nothrow(), "message" ) did NOT throw at all!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with expected message

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS_WITH( throws<std::runtime_error>("message"), "message" ) threw as expected!"message"

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with non-expected message

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_WITH( throws<std::runtime_error>("different-message"), "message" ) threw a DIFFERENT exception: "different-message"

            ===============================================================================
            [doctest] test cases: 3 | 1 passed | 2 failed |
            [doctest] assertions: 3 | 1 passed | 2 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_THROWS_AS] Exception-oriented assertions") {

    TEST_CASE("[subprocess] Non-throwing expression" * subprocess::only()) {
        CHECK_THROWS_AS(nothrow(), std::runtime_error);
    }

    TEST_CASE("[subprocess] Throwing expression with expected type" * subprocess::only()) {
        CHECK_THROWS_AS(throws<std::runtime_error>("message"), std::runtime_error);
    }

    TEST_CASE("[subprocess] Throwing expression with expected subtype" * subprocess::only()) {
        CHECK_THROWS_AS(throws<std::runtime_error>("message"), std::exception);
    }

    TEST_CASE("[subprocess] Throwing expression with unexpected type" * subprocess::only()) {
        CHECK_THROWS_AS(throws<std::runtime_error>("message"), std::logic_error);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_THROWS_AS]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Non-throwing expression

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_AS( nothrow(), std::runtime_error ) did NOT throw at all!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with expected type

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS_AS( throws<std::runtime_error>("message"), std::runtime_error ) threw as expected!"message"

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with expected subtype

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS_AS( throws<std::runtime_error>("message"), std::exception ) threw as expected!"message"

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with unexpected type

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_AS( throws<std::runtime_error>("message"), std::logic_error ) threw a DIFFERENT exception: "message"

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 4 | 2 passed | 2 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_THROWS_WITH_AS] Exception-oriented assertions") {

    TEST_CASE("[subprocess] Non-throwing expression" * subprocess::only()) {
        CHECK_THROWS_WITH_AS(nothrow(), "message", std::runtime_error);
    }

    TEST_CASE("[subprocess] Throwing expression with expected type and message" * subprocess::only()) {
        CHECK_THROWS_WITH_AS(throws<std::runtime_error>("message"), "message", std::runtime_error);
    }

    TEST_CASE("[subprocess] Throwing expression with expected subtype and message" * subprocess::only()) {
        CHECK_THROWS_WITH_AS(throws<std::runtime_error>("message"), "message", std::exception);
    }

    TEST_CASE("[subprocess] Throwing expression with unexpected type" * subprocess::only()) {
        CHECK_THROWS_WITH_AS(throws<std::runtime_error>("message"), "message", std::logic_error);
    }

    TEST_CASE("[subprocess] Throwing expression with unexpected message" * subprocess::only()) {
        CHECK_THROWS_WITH_AS(throws<std::runtime_error>("different-message"), "message", std::runtime_error);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_THROWS_WITH_AS]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Non-throwing expression

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_WITH_AS( nothrow(), "message", std::runtime_error ) did NOT throw at all!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with expected type and message

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS_WITH_AS( throws<std::runtime_error>("message"), "message", std::runtime_error ) threw as expected!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with expected subtype and message

            test.asserts.throw.cpp:0: SUCCESS: CHECK_THROWS_WITH_AS( throws<std::runtime_error>("message"), "message", std::exception ) threw as expected!

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with unexpected type

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_WITH_AS( throws<std::runtime_error>("message"), "message", std::logic_error ) threw a DIFFERENT exception! (contents: "message")

            ===============================================================================
            test.asserts.throw.cpp:0:
            TEST SUITE: [CHECK_THROWS_WITH_AS] Exception-oriented assertions
            TEST CASE:  [subprocess] Throwing expression with unexpected message

            test.asserts.throw.cpp:0: ERROR: CHECK_THROWS_WITH_AS( throws<std::runtime_error>("different-message"), "message", std::runtime_error ) threw a DIFFERENT exception! (contents: "different-message")

            ===============================================================================
            [doctest] test cases: 5 | 2 passed | 3 failed |
            [doctest] assertions: 5 | 2 passed | 3 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
