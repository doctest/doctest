#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

namespace {
static constexpr auto x = 1, y = 2, z = 3;
static constexpr auto t = true, f = false;
} // namespace

TEST_SUITE("[subprocess][asserts][decomposing] Decomposing assertions" * subprocess::only()) {
    TEST_CASE("[subprocess] Passing assertions") {
        CHECK(t);
        CHECK_FALSE(f);

        CHECK(x == x);
        CHECK(x != y);
        CHECK(x < y);
        CHECK(x <= y);
        CHECK(z > y);
        CHECK(z >= y);
    }

    TEST_CASE("[subprocess] Failing assertions") {
        CHECK(f);
        CHECK_FALSE(t);

        CHECK(x == y);
        CHECK(x != x);
        CHECK(y < x);
        CHECK(z <= x);
        CHECK(x > y);
        CHECK(x >= y);
    }
}

TEST_SUITE("[subprocess][asserts][non-decomposing] Non-decomposing assertions" * subprocess::only()) {
    TEST_CASE("[subprocess] Passing assertions") {
        CHECK_EQ(x, x);
        CHECK_NE(x, y);
        CHECK_LT(x, y);
        CHECK_LE(x, y);
        CHECK_GT(z, y);
        CHECK_GE(z, y);
    }

    TEST_CASE("[subprocess] Failing assertions") {
        CHECK_EQ(x, y);
        CHECK_NE(x, x);
        CHECK_LT(y, x);
        CHECK_LE(z, x);
        CHECK_GT(x, y);
        CHECK_GE(x, y);
    }
}
