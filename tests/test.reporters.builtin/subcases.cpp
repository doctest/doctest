#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_CASE("[subprocess][flat] Test case using flat subcases" * subprocess::only()) {
    SUBCASE("#1") {
        CHECK(true);
    }

    SUBCASE("#2") {
        CHECK(false);
    }
}

TEST_CASE("[subprocess][nested] Test case using nested subcases" * subprocess::only()) {
    SUBCASE("#1") {
        SUBCASE("#1.1") {
            CHECK(true);
        }

        SUBCASE("#1.2") {
            CHECK(false);
        }
    }
}

TEST_CASE("[subprocess][bdd] Test case using BDD subcases" * subprocess::only()) {
    GIVEN("A pre-condition") {
        auto x = 1;

        WHEN("An action") {
            x += 1;

            THEN("A passing post-condition") {
                CHECK(x == 2);
            }

            THEN("A failing post-condition") {
                CHECK(x == 3);
            }
        }
    }
}
