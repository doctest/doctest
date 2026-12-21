#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <exception>
using namespace utils;

namespace {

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

TEST_SUITE("Throwing a user-specified exception") {
    DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wmissing-noreturn")
    TEST_CASE("[subprocess] Throwing an exception outside of a subcase" * subprocess::only()) {
        throw exception();
    }
    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    TEST_CASE("[subprocess] Throwing an exception within a subcase" * subprocess::only()) {
        SUBCASE("Subcase") {
            throw exception();
        }
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wmissing-noreturn")
    TEST_CASE("[subprocess] Throwing an exception after a subcase completes" * subprocess::only()) {
        SUBCASE("Subcase") {}
        throw exception();
    }
    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    TEST_CASE("Running test cases which throw exceptions") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-case=*[subprocess]*"};
        auto result = exe.run(args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.signals.exceptions.cpp:0:
            TEST SUITE: Throwing a user-specified exception
            TEST CASE:  [subprocess] Throwing an exception outside of a subcase

            test.signals.exceptions.cpp:0: ERROR: test case THREW exception: exception

            ===============================================================================
            test.signals.exceptions.cpp:0:
            TEST SUITE: Throwing a user-specified exception
            TEST CASE:  [subprocess] Throwing an exception within a subcase
              Subcase

            test.signals.exceptions.cpp:0: ERROR: test case THREW exception: exception thrown in subcase - will translate later when the whole test case has been exited (cannot translate while there is an active exception)

            ===============================================================================
            test.signals.exceptions.cpp:0:
            TEST SUITE: Throwing a user-specified exception
            TEST CASE:  [subprocess] Throwing an exception within a subcase

            DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
              Subcase

            test.signals.exceptions.cpp:0: ERROR: test case THREW exception: exception

            ===============================================================================
            test.signals.exceptions.cpp:0:
            TEST SUITE: Throwing a user-specified exception
            TEST CASE:  [subprocess] Throwing an exception after a subcase completes

            DEEPEST SUBCASE STACK REACHED (DIFFERENT FROM THE CURRENT ONE):
              Subcase

            test.signals.exceptions.cpp:0: ERROR: test case THREW exception: exception

            ===============================================================================
            [doctest] test cases: 3 | 0 passed | 3 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
