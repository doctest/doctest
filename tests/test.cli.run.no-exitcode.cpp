#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_CASE("Failing test" * subprocess::only()) {
    CHECK(1 + 1 == 3);
}

TEST_CASE("Exit code can be ignored with --no-exitcode / -ne") {
    auto exe = executable::current();
    auto result = exe.run({"--no-exitcode"});

    CHECK(result.exit_code == 0);
}
