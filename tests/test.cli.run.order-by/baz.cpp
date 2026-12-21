#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_SUITE("#3" * subprocess::only()) {
    TEST_CASE("#3.3") {
        CHECK(false);
    }

    TEST_CASE("#3.2") {
        CHECK(false);
    }

    TEST_CASE("#3.1") {
        CHECK(false);
    }
}
