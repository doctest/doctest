#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_SUITE("#1" * subprocess::only()) {
    TEST_CASE("#1.3") {
        CHECK(false);
    }

    TEST_CASE("#1.2") {
        CHECK(false);
    }

    TEST_CASE("#1.1") {
        CHECK(false);
    }
}
