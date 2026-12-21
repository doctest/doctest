#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

namespace {
static constexpr auto t = true, f = false;
} // namespace

TEST_CASE("[baz] Passing assertion" * subprocess::only()) {
    CHECK(t);
}
TEST_CASE("[baz] Failing assertion" * subprocess::only()) {
    CHECK(f);
}
