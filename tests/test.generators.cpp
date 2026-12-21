#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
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

TEST_SUITE("Plain test cases with a single generator") {
    TEST_CASE("[subprocess] Generator with a singleton value" * subprocess::only()) {
        auto x = GENERATE(42);
        MESSAGE("x := " * x);
    }

    TEST_CASE("Test cases are run as many times as they have generator values") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.generators.cpp:0:
            TEST SUITE: Plain test cases with a single generator
            TEST CASE:  [subprocess] Generator with a singleton value

            test.generators.cpp:0: MESSAGE: x := 42

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("Plain test cases with multiple generators") {
    TEST_CASE("[subprocess] Two generators with two values each" * subprocess::only()) {
        auto x = GENERATE(1, 2);
        auto y = GENERATE(3, 4);
        MESSAGE("x := " * x * ", y := " * y);
    }

    TEST_CASE("Generators form cartesian products") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.generators.cpp:0:
            TEST SUITE: Plain test cases with a single generator
            TEST CASE:  [subprocess] Generator with a singleton value

            test.generators.cpp:0: MESSAGE: x := 42

            ===============================================================================
            test.generators.cpp:0:
            TEST SUITE: Plain test cases with multiple generators
            TEST CASE:  [subprocess] Two generators with two values each

            test.generators.cpp:0: MESSAGE: x := 1, y := 3

            test.generators.cpp:0: MESSAGE: x := 1, y := 4

            test.generators.cpp:0: MESSAGE: x := 2, y := 3

            test.generators.cpp:0: MESSAGE: x := 2, y := 4

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

}
