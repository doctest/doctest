#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
};

} // namespace

TEST_SUITE("Test Suite 1") {
    TEST_CASE("Test Case 1.1") {}
    TEST_CASE("Test Case 1.2") {}
    TEST_CASE("Test Case 1.3") {}
}

TEST_SUITE("Test Suite 2" * doctest::skip()) {
    TEST_CASE("Test Case 2.1") {}
    TEST_CASE("Test Case 2.2") {}
    TEST_CASE("Test Case 2.3") {}
}

TEST_SUITE("Test Suite 3") {
    TEST_CASE("Test Case 3.1" * doctest::skip()) {}
    TEST_CASE("Test Case 3.2" * doctest::skip()) {}
    TEST_CASE("Test Case 3.3" * doctest::skip()) {}
}

TEST_SUITE("Test Suite 4") {
    TEST_CASE("Test Case 4.1") {}
    TEST_CASE("Test Case 4.2") {}
    TEST_CASE("Test Case 4.3") {}
}

TEST_SUITE("Test cases can be enumerated via --list-test-cases / -ltc") {

    TEST_CASE("Test-cases marked as skippable will not be listed") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--list-test-cases"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test Case 1.1
            Test Case 1.2
            Test Case 1.3
            Test Case 4.1
            Test Case 4.2
            Test Case 4.3
            Test-cases marked as skippable will not be listed
            Providing --no-skip will list all tests
            Filters will include or exclude relevant tests
            Test case ranges will include or exclude tests from the output
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 10
        )"));
    }

    TEST_CASE("Providing --no-skip will list all tests") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--no-skip", "--list-test-cases"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test Case 1.1
            Test Case 1.2
            Test Case 1.3
            Test Case 2.1
            Test Case 2.2
            Test Case 2.3
            Test Case 3.1
            Test Case 3.2
            Test Case 3.3
            Test Case 4.1
            Test Case 4.2
            Test Case 4.3
            Test-cases marked as skippable will not be listed
            Providing --no-skip will list all tests
            Filters will include or exclude relevant tests
            Test case ranges will include or exclude tests from the output
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 16
        )"));
    }

    TEST_CASE("Filters will include or exclude relevant tests") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--test-case=*.1", "--list-test-cases"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test Case 1.1
            Test Case 4.1
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 2
        )"));
    }

    TEST_CASE("Test case ranges will include or exclude tests from the output") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--first=0", "--last=4", "--list-test-cases"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test Case 1.1
            Test Case 1.2
            Test Case 1.3
            Test Case 4.1
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 10
        )"));
    }
}
