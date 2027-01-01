#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <iostream>
using namespace utils;
using doctest::Contains;

int main(int argc, char **argv) {
    doctest::Context ctx{argc, argv};
    auto exit_code = ctx.run();

    if (subprocess::is_subprocess() && !ctx.shouldExit()) {
        std::cout << "Post-test code..." << std::endl;
    }

    return exit_code;
}

TEST_CASE("Failing assertion" * subprocess::only()) {
    CHECK(1 + 1 == 3);
}

TEST_SUITE("Program can be aborted after test run via --exit / -e") {

    TEST_CASE("Without --exit") {
        auto exe = executable::current();
        auto result = exe.run({});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == Contains("Post-test code..."));
    }

    TEST_CASE("With --exit") {
        auto exe = executable::current();
        auto result = exe.run({"--exit"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out != Contains("Post-test code..."));
    }
}
