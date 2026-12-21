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

TEST_SUITE("Test suites can be enumerated via --list-test-suites / -lts") {

    TEST_CASE("Test suites marked as skippable will not be listed") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--list-test-suites"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test suites
            ===============================================================================
            Test Suite 1
            Test Suite 4
            Test suites can be enumerated via --list-test-suites / -lts
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 9
            [doctest] test suites with unskipped test cases passing the current filters: 3
        )"));
    }

    TEST_CASE("Providing --no-skip will list all tests suites") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--no-skip", "--list-test-suites"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test suites
            ===============================================================================
            Test Suite 1
            Test Suite 2
            Test Suite 3
            Test Suite 4
            Test suites can be enumerated via --list-test-suites / -lts
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 15
            [doctest] test suites with unskipped test cases passing the current filters: 5
        )"));
    }

    TEST_CASE("Filters will include or exclude relevant test suites") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--test-suite=* 1", "--list-test-suites"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test suites
            ===============================================================================
            Test Suite 1
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 3
            [doctest] test suites with unskipped test cases passing the current filters: 1
        )"));
    }

}
