#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

TEST_SUITE("Subprocess tests" * subprocess::only()) {
    TEST_CASE("Successful assertion") {
        CHECK(true);
    }

    TEST_CASE("Failing assertion") {
        CHECK(false);
    }
}

TEST_CASE("All tests can be skipped unconditionally with --no-run / -nr") {
    auto exe = executable::current();
    auto result = exe.run({"--no-run"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == "");
}
