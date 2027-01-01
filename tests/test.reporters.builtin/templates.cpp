#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_CASE_TEMPLATE("[subprocess] Templated test case" * subprocess::only(), T, char, int) {
    auto value = T{};
    CHECK(value == T{0});
    CHECK(value == T{1});
}
