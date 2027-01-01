#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_CASE("[subprocess] Test case using generators" * subprocess::only()) {
    auto x = GENERATE(1, 2);
    auto y = GENERATE(3, 4);
    CAPTURE(x);
    CAPTURE(y);
    CHECK(x + y <= 5);
}
