#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

namespace {
static constexpr auto t = true, f = false;
} // namespace

TEST_CASE("[bar] Passing assertion" * subprocess::only()) {
    CHECK(t);
}
TEST_CASE("[bar] Failing assertion" * subprocess::only()) {
    CHECK(f);
}
