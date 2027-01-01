#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

TEST_SUITE("Subprocess tests" * subprocess::only()) {
    TEST_CASE("Successful assertion") {
        CHECK(1 + 1 == 2);
    }

    TEST_CASE("Failing assertion") {
        CHECK(1 + 1 == 3);
    }
}

TEST_SUITE("No output will be displayed --quiet/ -w") {

    TEST_CASE("Running a test suite with both passing and failing assertions") {
        auto exe = executable::current();
        auto result = exe.run({"--quiet"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == "");
    }

    TEST_CASE("Running a test suite with only passing assertions") {
        auto exe = executable::current();
        auto result = exe.run({"--test-case=Successful*", "--quiet"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == "");
    }
}
