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

TEST_SUITE("[subprocess] Test cases 1" * subprocess::only()) {
    TEST_CASE("Test case 1.1") {
        CHECK(true);
    }

    TEST_CASE("Test case 1.2") {
        CHECK(true);
    }
}

TEST_SUITE("[subprocess] Test cases 2" * subprocess::only()) {
    TEST_CASE("Test case 2.1") {
        CHECK(true);
    }

    TEST_CASE("Test case 2.2") {
        CHECK(true);
    }
}

TEST_SUITE("[subprocess] Test cases 3" * subprocess::only()) {
    TEST_CASE("Test case 3.1") {
        CHECK(true);
    }

    TEST_CASE("Test case 3.2") {
        CHECK(true);
    }
}

TEST_SUITE("Test suites can be selected with --test-suite / -ts") {

    TEST_CASE("With --test-suite=[subprocess] Test cases 1") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=[subprocess] Test cases 1"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 1
            TEST CASE:  Test case 1.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 1
            TEST CASE:  Test case 1.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --test-suite=[subprocess] Test cases 2,[subprocess] Test cases 3") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=[subprocess] Test cases 2,[subprocess] Test cases 3"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 2
            TEST CASE:  Test case 2.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 2
            TEST CASE:  Test case 2.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 3
            TEST CASE:  Test case 3.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 3
            TEST CASE:  Test case 3.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 4 | 4 passed | 0 failed |
            [doctest] assertions: 4 | 4 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --test-suite=unknown") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=unknown"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 0 | 0 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("Test suites can be excluded with --test-suite-exclude / -tse") {

    TEST_CASE("With --test-suite-exclude=[subprocess] Test cases 1") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite-exclude=[subprocess] Test cases 1"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 2
            TEST CASE:  Test case 2.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 2
            TEST CASE:  Test case 2.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 3
            TEST CASE:  Test case 3.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 3
            TEST CASE:  Test case 3.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 4 | 4 passed | 0 failed |
            [doctest] assertions: 4 | 4 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --test-suite-exclude=[subprocess] Test cases 2,[subprocess] Test cases 3") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite-exclude=[subprocess] Test cases 2,[subprocess] Test cases 3"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 1
            TEST CASE:  Test case 1.1

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.test-suites.cpp:0:
            TEST SUITE: [subprocess] Test cases 1
            TEST CASE:  Test case 1.2

            test.cli.filter.test-suites.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}
