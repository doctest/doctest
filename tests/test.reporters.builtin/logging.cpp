#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_CASE("[subprocess] Info" * subprocess::only()) {
    SUBCASE("Without failed assertion") {
        INFO("Content");
    }

    SUBCASE("With failed assertion") {
        INFO("Content");
        CHECK(false);
    }
}

TEST_CASE("[subprocess] Message" * subprocess::only()) {
    MESSAGE("Content");
}

TEST_CASE("[subprocess] Attached failure" * subprocess::only()) {
    ADD_FAIL_CHECK_AT("example.cpp", 42, "Something went wrong");
}
