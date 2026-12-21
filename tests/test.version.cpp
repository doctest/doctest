#include <doctest/doctest.h>
#include <string>

TEST_CASE("Version components are correct") {
    CHECK(DOCTEST_VERSION_MAJOR == 2);
    CHECK(DOCTEST_VERSION_MINOR == 5);
    CHECK(DOCTEST_VERSION_PATCH == 0);
}

TEST_CASE("Packed version is correct") {
    CHECK(DOCTEST_VERSION == 20500);
}

TEST_CASE("Version string is correct") {
    CHECK(DOCTEST_VERSION_STR == std::string("2.5.0"));
}
