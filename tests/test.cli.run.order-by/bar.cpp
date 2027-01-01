#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_SUITE("#2" * subprocess::only()) {
    TEST_CASE("#2.3") {
        CHECK(false);
    }

    TEST_CASE("#2.2") {
        CHECK(false);
    }

    TEST_CASE("#2.1") {
        CHECK(false);
    }
}
