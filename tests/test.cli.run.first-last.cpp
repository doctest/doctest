// TODO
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
};

} // namespace

TEST_SUITE("[subprocess] Test suite 1" * subprocess::only()) {
    TEST_CASE("Test case 1.1") {}
    TEST_CASE("Test case 1.2") {}
    TEST_CASE("Test case 1.3") {}
}

TEST_SUITE("[subprocess] Test suite 2" * subprocess::only() * doctest::skip()) {
    TEST_CASE("Test case 2.1") {}
    TEST_CASE("Test case 2.2") {}
    TEST_CASE("Test case 2.3") {}
}

TEST_SUITE("[subprocess] Test suite 3" * subprocess::only()) {
    TEST_CASE("Test case 3.1") {}
    TEST_CASE("Test case 3.2") {}
    TEST_CASE("Test case 3.3") {}
}

TEST_SUITE("Test case ranges can be executed via --first / -f and --last / -l") {

    TEST_CASE("With --first=0 and --last=4") {
        auto exe = executable::current();
        auto first = GENERATE("--first=0", "-f=0"); // TODO
        auto last = GENERATE("--last=4", "-l=4");
        auto result = exe.run(args + arg_list{"--list-test-cases", first, last});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test case 1.1
            Test case 1.2
            Test case 1.3
            Test case 3.1
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 6
        )"));
    }

    TEST_CASE("With --no-skip, --first-0 and --last=4") {
        auto exe = executable::current();
        auto first = GENERATE("--first=0", "-f=0");
        auto last = GENERATE("--last=4", "-l=4");
        auto result = exe.run(args + arg_list{"--list-test-cases", "--no-skip", first, last});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test case 1.1
            Test case 1.2
            Test case 1.3
            Test case 2.1
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 9
        )"));
    }

    TEST_CASE("With --test-case-exclude=*.1, --first=0 and --last=4") {
        auto exe = executable::current();
        auto first = GENERATE("--first=0", "-f=0");
        auto last = GENERATE("--last=4", "-l=4");
        auto result = exe.run(args + arg_list{"--list-test-cases", "--test-case-exclude=*.1", first, last});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test case 1.2
            Test case 1.3
            Test case 3.2
            Test case 3.3
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 4
        )"));

    }

    TEST_CASE("With --first=4 and --last=3") {
        auto exe = executable::current();
        auto first = GENERATE("--first=4", "-f=4");
        auto last = GENERATE("--last=3", "-l=3");
        auto result = exe.run(args + arg_list{"--list-test-cases", first, last});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            [doctest] listing all test case names
            ===============================================================================
            Test case 3.1
            Test case 3.2
            Test case 3.3
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 6
        )"));
    }
}
