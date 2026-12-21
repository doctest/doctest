#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <exception>
using namespace utils;

namespace {
/** @brief constants */
static constexpr auto x = 1;

/** @brief User-specified exception */
class exception final : public std::exception {
    /** @return the literal @c "exception"  */
    inline const char *what() const noexcept override {
        return "exception";
    }
};

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};
} // namespace

TEST_SUITE("[INFO] Logging messages") {
    TEST_CASE("[subprocess] Logging content without an assertion" * subprocess::only()) {
        INFO(x);
    }

    TEST_CASE("[subprocess] Logging content with a successful assertion" * subprocess::only()) {
        INFO(x);
        CHECK(true);
    }

    TEST_CASE("[subprocess] Logging content without a failing assertion" * subprocess::only()) {
        INFO(x);
        CHECK(false);
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wmissing-noreturn")
    TEST_CASE("[subprocess] Logging content with a failed assertion" * subprocess::only()) {
        INFO(x);
        throw exception();
    }
    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    TEST_CASE("Logging behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=[INFO]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.logging.cpp:0:
            TEST SUITE: [INFO] Logging messages
            TEST CASE:  [subprocess] Logging content with a successful assertion

            test.logging.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )
              logged: 1

            ===============================================================================
            test.logging.cpp:0:
            TEST SUITE: [INFO] Logging messages
            TEST CASE:  [subprocess] Logging content without a failing assertion

            test.logging.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )
              logged: 1

            ===============================================================================
            test.logging.cpp:0:
            TEST SUITE: [INFO] Logging messages
            TEST CASE:  [subprocess] Logging content with a failed assertion

            test.logging.cpp:0: ERROR: test case THREW exception: exception
              logged: 1

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
