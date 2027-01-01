#define DOCTEST_CONFIG_NO_EXCEPTIONS
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

TEST_CASE("Exception-related assertions expand to a failed static assertion") {
    // Since we can't effectively test a failed static assertion,
    // the easiest option is to just stringify the result
    // and compare it to a fixed string. Unfortunately, the
    // static assertions spans several lines, so we check it
    // via multiple Contains() matchers

    auto expression = GENERATE(
        DOCTEST_TOSTR(CHECK_NOTHROW(expr)),
        DOCTEST_TOSTR(CHECK_THROWS(expr)),
        DOCTEST_TOSTR(CHECK_THROWS_WITH(expr, with)),
        DOCTEST_TOSTR(CHECK_THROWS_AS(expr, as)),
        DOCTEST_TOSTR(CHECK_THROWS_WITH_AS(expr, with, as))
    );

    CHECK(expression == doctest::Contains("static_assert"));
    CHECK(expression == doctest::Contains("Exceptions are disabled!"));
    CHECK(expression == doctest::Contains("Use DOCTEST_CONFIG_NO_EXCEPTIONS_BUT_WITH_ALL_ASSERTS if you want"));
    CHECK(expression == doctest::Contains("to compile with exceptions disabled."));
}
