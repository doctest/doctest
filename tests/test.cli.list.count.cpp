#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

TEST_SUITE("[subprocess] Test cases 1" * subprocess::only()) {
    TEST_CASE("Test case 1.1") {
        CHECK(true);
    }

    TEST_CASE("Test case 1.2") {
        CHECK(true);
    }

    TEST_CASE("Test case 1.3") {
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

    TEST_CASE("Test case 2.3") {
        CHECK(true);
    }
}

TEST_SUITE("Test cases can be counted with --count / -c") {

    TEST_CASE("With no active filters") {
        auto exe = executable::current();
        auto result = exe.run({"--count"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 6
        )"));
    }

    TEST_CASE("With --test-case=*.1") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-case=*.1"};
        auto result = exe.run(focus + arg_list{"--count"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] unskipped test cases passing the current filters: 2
        )"));
    }
}
