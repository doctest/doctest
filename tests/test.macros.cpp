// This test suite aims to demonstrate the relationships between our public macros.
// This usually boils down to one of three possible tests:
//
//  - Showing that M1 is an alias to M2
//  - Showing that M1 is implemented in terms of M2
//  - Showing that M1 is trivial
//
// Since we cannot symbolically check how a macro expands, the simplest option
// is to instead assert on its stringification after all expansions are complete.
// This is also why we need DOCTEST_COUNTER=__LINE__, as otherwise
// expansions are non-reproducible.
//
// To make this type of testing easier, we add `CHECK_MACRO_EQ(m1, m2)`
// which simply stringifies `m1` and `m2`, then compares their results.

#define DOCTEST_COUNTER __LINE__
#include <doctest/doctest.h>

#define STR(...) doctest::String(DOCTEST_TOSTR(__VA_ARGS__))
#define CHECK_MACRO_EQ(m1, m2) CHECK(STR(m1) == STR(m2))

TEST_CASE("Short-form macros") {
    CHECK_MACRO_EQ(TEST_SUITE(name), DOCTEST_TEST_SUITE(name));
    CHECK_MACRO_EQ(TEST_SUITE_BEGIN(name), DOCTEST_TEST_SUITE_BEGIN(name));
    CHECK_MACRO_EQ(TEST_SUITE_END, DOCTEST_TEST_SUITE_END);

    CHECK_MACRO_EQ(TEST_CASE(name), DOCTEST_TEST_CASE(name));
    CHECK_MACRO_EQ(TEST_CASE_CLASS(name), DOCTEST_TEST_CASE_CLASS(name));
    CHECK_MACRO_EQ(TEST_CASE_FIXTURE(fixture, name), DOCTEST_TEST_CASE_FIXTURE(fixture, name));

    CHECK_MACRO_EQ(SCENARIO(name), DOCTEST_SCENARIO(name));
    CHECK_MACRO_EQ(SCENARIO_METHOD(fixture, name), DOCTEST_SCENARIO_METHOD(fixture, name));
    CHECK_MACRO_EQ(SCENARIO_CLASS(name), DOCTEST_SCENARIO_CLASS(name));

    CHECK_MACRO_EQ(TYPE_TO_STRING_AS(str, T), DOCTEST_TYPE_TO_STRING_AS(str, T));
    CHECK_MACRO_EQ(TYPE_TO_STRING(T), DOCTEST_TYPE_TO_STRING(T));

    CHECK_MACRO_EQ(REGISTER_EXCEPTION_TRANSLATOR(signature), DOCTEST_REGISTER_EXCEPTION_TRANSLATOR(signature));
    CHECK_MACRO_EQ(REGISTER_REPORTER(name, priority, reporter), DOCTEST_REGISTER_REPORTER(name, priority, reporter));
    CHECK_MACRO_EQ(REGISTER_LISTENER(name, priority, reporter), DOCTEST_REGISTER_LISTENER(name, priority, reporter));

    // clang-format off
    CHECK_MACRO_EQ((TEST_CASE_TEMPLATE(name, T, type - list)), (DOCTEST_TEST_CASE_TEMPLATE(name, T, type - list)));
    CHECK_MACRO_EQ((TEST_CASE_TEMPLATE_DEFINE(name, T, id)), (DOCTEST_TEST_CASE_TEMPLATE_DEFINE(name, T, id)));
    CHECK_MACRO_EQ((TEST_CASE_TEMPLATE_INVOKE(id, type - list)), (DOCTEST_TEST_CASE_TEMPLATE_INVOKE(id, type - list)));
    CHECK_MACRO_EQ((TEST_CASE_TEMPLATE_APPLY(id, type - list)), (DOCTEST_TEST_CASE_TEMPLATE_APPLY(id, type - list)));
    CHECK_MACRO_EQ((TEST_CASE_TEMPLATE_INSTANTIATE(id, type - list)), (DOCTEST_TEST_CASE_TEMPLATE_INSTANTIATE(id, type - list)));
    // clang-format on

    CHECK_MACRO_EQ((SCENARIO_TEMPLATE(name, T, type - list)), (DOCTEST_SCENARIO_TEMPLATE(name, T, type - list)));
    CHECK_MACRO_EQ((SCENARIO_TEMPLATE_DEFINE(name, T, id)), (DOCTEST_SCENARIO_TEMPLATE_DEFINE(name, T, id)));

    CHECK_MACRO_EQ(SUBCASE(name), DOCTEST_SUBCASE(name));
    CHECK_MACRO_EQ(GIVEN(name), DOCTEST_GIVEN(name));
    CHECK_MACRO_EQ(AND_GIVEN(name), DOCTEST_AND_GIVEN(name));
    CHECK_MACRO_EQ(WHEN(name), DOCTEST_WHEN(name));
    CHECK_MACRO_EQ(AND_WHEN(name), DOCTEST_AND_WHEN(name));
    CHECK_MACRO_EQ(THEN(name), DOCTEST_THEN(name));
    CHECK_MACRO_EQ(AND_THEN(name), DOCTEST_AND_THEN(name));

    CHECK_MACRO_EQ(MESSAGE(arg - list), DOCTEST_MESSAGE(arg - list));
    CHECK_MACRO_EQ(FAIL(arg - list), DOCTEST_FAIL(arg - list));
    CHECK_MACRO_EQ(FAIL_CHECK(arg - list), DOCTEST_FAIL_CHECK(arg - list));

    CHECK_MACRO_EQ(INFO(arg - list), DOCTEST_INFO(arg - list));
    CHECK_MACRO_EQ(CAPTURE(x), DOCTEST_CAPTURE(x));

    CHECK_MACRO_EQ((ADD_MESSAGE_AT(file, line, arg - list)), (DOCTEST_ADD_MESSAGE_AT(file, line, arg - list)));
    CHECK_MACRO_EQ((ADD_FAIL_CHECK_AT(file, line, arg - list)), (DOCTEST_ADD_FAIL_CHECK_AT(file, line, arg - list)));
    CHECK_MACRO_EQ((ADD_FAIL_AT(file, line, arg - list)), (DOCTEST_ADD_FAIL_AT(file, line, arg - list)));

    CHECK_MACRO_EQ(WARN(expr), DOCTEST_WARN(expr));
    CHECK_MACRO_EQ(CHECK(expr), DOCTEST_CHECK(expr));
    CHECK_MACRO_EQ(REQUIRE(expr), DOCTEST_REQUIRE(expr));

    CHECK_MACRO_EQ(WARN_FALSE(expr), DOCTEST_WARN_FALSE(expr));
    CHECK_MACRO_EQ(CHECK_FALSE(expr), DOCTEST_CHECK_FALSE(expr));
    CHECK_MACRO_EQ(REQUIRE_FALSE(expr), DOCTEST_REQUIRE_FALSE(expr));

    CHECK_MACRO_EQ(WARN_THROWS(expr), DOCTEST_WARN_THROWS(expr));
    CHECK_MACRO_EQ(CHECK_THROWS(expr), DOCTEST_CHECK_THROWS(expr));
    CHECK_MACRO_EQ(REQUIRE_THROWS(expr), DOCTEST_REQUIRE_THROWS(expr));

    CHECK_MACRO_EQ(WARN_THROWS_AS(expr, as), DOCTEST_WARN_THROWS_AS(expr, as));
    CHECK_MACRO_EQ(CHECK_THROWS_AS(expr, as), DOCTEST_CHECK_THROWS_AS(expr, as));
    CHECK_MACRO_EQ(REQUIRE_THROWS_AS(expr, as), DOCTEST_REQUIRE_THROWS_AS(expr, as));

    CHECK_MACRO_EQ(WARN_THROWS_WITH(expr, with), DOCTEST_WARN_THROWS_WITH(expr, with));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH(expr, with), DOCTEST_CHECK_THROWS_WITH(expr, with));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH(expr, with), DOCTEST_REQUIRE_THROWS_WITH(expr, with));

    CHECK_MACRO_EQ(WARN_THROWS_WITH_AS(expr, with, as), DOCTEST_WARN_THROWS_WITH_AS(expr, with, as));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH_AS(expr, with, as), DOCTEST_CHECK_THROWS_WITH_AS(expr, with, as));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH_AS(expr, with, as), DOCTEST_REQUIRE_THROWS_WITH_AS(expr, with, as));

    CHECK_MACRO_EQ(WARN_NOTHROW(expr), DOCTEST_WARN_NOTHROW(expr));
    CHECK_MACRO_EQ(CHECK_NOTHROW(expr), DOCTEST_CHECK_NOTHROW(expr));
    CHECK_MACRO_EQ(REQUIRE_NOTHROW(expr), DOCTEST_REQUIRE_NOTHROW(expr));

    CHECK_MACRO_EQ(WARN_MESSAGE(cond, message), DOCTEST_WARN_MESSAGE(cond, message));
    CHECK_MACRO_EQ(CHECK_MESSAGE(cond, message), DOCTEST_CHECK_MESSAGE(cond, message));
    CHECK_MACRO_EQ(REQUIRE_MESSAGE(cond, message), DOCTEST_REQUIRE_MESSAGE(cond, message));

    CHECK_MACRO_EQ(WARN_FALSE_MESSAGE(cond, message), DOCTEST_WARN_FALSE_MESSAGE(cond, message));
    CHECK_MACRO_EQ(CHECK_FALSE_MESSAGE(cond, message), DOCTEST_CHECK_FALSE_MESSAGE(cond, message));
    CHECK_MACRO_EQ(REQUIRE_FALSE_MESSAGE(cond, message), DOCTEST_REQUIRE_FALSE_MESSAGE(cond, message));

    CHECK_MACRO_EQ(WARN_THROWS_MESSAGE(expr, message), DOCTEST_WARN_THROWS_MESSAGE(expr, message));
    CHECK_MACRO_EQ(CHECK_THROWS_MESSAGE(expr, message), DOCTEST_CHECK_THROWS_MESSAGE(expr, message));
    CHECK_MACRO_EQ(REQUIRE_THROWS_MESSAGE(expr, message), DOCTEST_REQUIRE_THROWS_MESSAGE(expr, message));

    CHECK_MACRO_EQ(WARN_THROWS_AS_MESSAGE(expr, ex, message), DOCTEST_WARN_THROWS_AS_MESSAGE(expr, ex, message));
    CHECK_MACRO_EQ(CHECK_THROWS_AS_MESSAGE(expr, ex, message), DOCTEST_CHECK_THROWS_AS_MESSAGE(expr, ex, message));
    CHECK_MACRO_EQ(REQUIRE_THROWS_AS_MESSAGE(expr, ex, message), DOCTEST_REQUIRE_THROWS_AS_MESSAGE(expr, ex, message));

    // clang-format off
    CHECK_MACRO_EQ(WARN_THROWS_WITH_MESSAGE(expr, with, message), DOCTEST_WARN_THROWS_WITH_MESSAGE(expr, with, message));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH_MESSAGE(expr, with, message), DOCTEST_CHECK_THROWS_WITH_MESSAGE(expr, with, message));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH_MESSAGE(expr, with, message), DOCTEST_REQUIRE_THROWS_WITH_MESSAGE(expr, with, message));
    // clang-format on

    // clang-format off
    CHECK_MACRO_EQ(WARN_THROWS_WITH_AS_MESSAGE(expr, with, ex, message), DOCTEST_WARN_THROWS_WITH_AS_MESSAGE(expr, with, ex, message));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH_AS_MESSAGE(expr, with, ex, message), DOCTEST_CHECK_THROWS_WITH_AS_MESSAGE(expr, with, ex, message));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH_AS_MESSAGE(expr, with, ex, message), DOCTEST_REQUIRE_THROWS_WITH_AS_MESSAGE(expr, with, ex, message));
    // clang-format on

    CHECK_MACRO_EQ(WARN_NOTHROW_MESSAGE(expr, message), DOCTEST_WARN_NOTHROW_MESSAGE(expr, message));
    CHECK_MACRO_EQ(CHECK_NOTHROW_MESSAGE(expr, message), DOCTEST_CHECK_NOTHROW_MESSAGE(expr, message));
    CHECK_MACRO_EQ(REQUIRE_NOTHROW_MESSAGE(expr, message), DOCTEST_REQUIRE_NOTHROW_MESSAGE(expr, message));

    CHECK_MACRO_EQ(WARN_EQ(lhs, rhs), DOCTEST_WARN_EQ(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_EQ(lhs, rhs), DOCTEST_CHECK_EQ(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_EQ(lhs, rhs), DOCTEST_REQUIRE_EQ(lhs, rhs));

    CHECK_MACRO_EQ(WARN_NE(lhs, rhs), DOCTEST_WARN_NE(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_NE(lhs, rhs), DOCTEST_CHECK_NE(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_NE(lhs, rhs), DOCTEST_REQUIRE_NE(lhs, rhs));

    CHECK_MACRO_EQ(WARN_GT(lhs, rhs), DOCTEST_WARN_GT(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_GT(lhs, rhs), DOCTEST_CHECK_GT(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_GT(lhs, rhs), DOCTEST_REQUIRE_GT(lhs, rhs));

    CHECK_MACRO_EQ(WARN_LT(lhs, rhs), DOCTEST_WARN_LT(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_LT(lhs, rhs), DOCTEST_CHECK_LT(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_LT(lhs, rhs), DOCTEST_REQUIRE_LT(lhs, rhs));

    CHECK_MACRO_EQ(WARN_GE(lhs, rhs), DOCTEST_WARN_GE(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_GE(lhs, rhs), DOCTEST_CHECK_GE(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_GE(lhs, rhs), DOCTEST_REQUIRE_GE(lhs, rhs));

    CHECK_MACRO_EQ(WARN_LE(lhs, rhs), DOCTEST_WARN_LE(lhs, rhs));
    CHECK_MACRO_EQ(CHECK_LE(lhs, rhs), DOCTEST_CHECK_LE(lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_LE(lhs, rhs), DOCTEST_REQUIRE_LE(lhs, rhs));

    CHECK_MACRO_EQ(WARN_UNARY(value), DOCTEST_WARN_UNARY(value));
    CHECK_MACRO_EQ(CHECK_UNARY(value), DOCTEST_CHECK_UNARY(value));
    CHECK_MACRO_EQ(REQUIRE_UNARY(value), DOCTEST_REQUIRE_UNARY(value));

    CHECK_MACRO_EQ(WARN_UNARY_FALSE(value), DOCTEST_WARN_UNARY_FALSE(value));
    CHECK_MACRO_EQ(CHECK_UNARY_FALSE(value), DOCTEST_CHECK_UNARY_FALSE(value));
    CHECK_MACRO_EQ(REQUIRE_UNARY_FALSE(value), DOCTEST_REQUIRE_UNARY_FALSE(value));

    CHECK_MACRO_EQ(FAST_WARN_EQ(lhs, rhs), DOCTEST_FAST_WARN_EQ(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_EQ(lhs, rhs), DOCTEST_FAST_CHECK_EQ(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_EQ(lhs, rhs), DOCTEST_FAST_REQUIRE_EQ(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_NE(lhs, rhs), DOCTEST_FAST_WARN_NE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_NE(lhs, rhs), DOCTEST_FAST_CHECK_NE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_NE(lhs, rhs), DOCTEST_FAST_REQUIRE_NE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_GT(lhs, rhs), DOCTEST_FAST_WARN_GT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_GT(lhs, rhs), DOCTEST_FAST_CHECK_GT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_GT(lhs, rhs), DOCTEST_FAST_REQUIRE_GT(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_LT(lhs, rhs), DOCTEST_FAST_WARN_LT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_LT(lhs, rhs), DOCTEST_FAST_CHECK_LT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_LT(lhs, rhs), DOCTEST_FAST_REQUIRE_LT(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_GE(lhs, rhs), DOCTEST_FAST_WARN_GE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_GE(lhs, rhs), DOCTEST_FAST_CHECK_GE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_GE(lhs, rhs), DOCTEST_FAST_REQUIRE_GE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_LE(lhs, rhs), DOCTEST_FAST_WARN_LE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_LE(lhs, rhs), DOCTEST_FAST_CHECK_LE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_LE(lhs, rhs), DOCTEST_FAST_REQUIRE_LE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_UNARY(value), DOCTEST_FAST_WARN_UNARY(value));
    CHECK_MACRO_EQ(FAST_CHECK_UNARY(value), DOCTEST_FAST_CHECK_UNARY(value));
    CHECK_MACRO_EQ(FAST_REQUIRE_UNARY(value), DOCTEST_FAST_REQUIRE_UNARY(value));

    CHECK_MACRO_EQ(FAST_WARN_UNARY_FALSE(value), DOCTEST_FAST_WARN_UNARY_FALSE(value));
    CHECK_MACRO_EQ(FAST_CHECK_UNARY_FALSE(value), DOCTEST_FAST_CHECK_UNARY_FALSE(value));
    CHECK_MACRO_EQ(FAST_REQUIRE_UNARY_FALSE(value), DOCTEST_FAST_REQUIRE_UNARY_FALSE(value));

    CHECK_MACRO_EQ(TO_LVALUE(value), DOCTEST_TO_LVALUE(value));

    CHECK_MACRO_EQ(GENERATE(arg - list), DOCTEST_GENERATE(arg - list));
}

TEST_CASE("BDD aliases") {
    CHECK_MACRO_EQ(SCENARIO(name), TEST_CASE("  Scenario: " name));

    CHECK_MACRO_EQ(SCENARIO_CLASS(name), TEST_CASE_CLASS("  Scenario: " name));

    CHECK_MACRO_EQ(SCENARIO_METHOD(fixture, name), TEST_CASE_FIXTURE(fixture, "  Scenario: " name));

    // clang-format off
    CHECK_MACRO_EQ((SCENARIO_TEMPLATE(name, T, type - list)), (TEST_CASE_TEMPLATE("  Scenario: " name, T, type - list)));
    // clang-format on

    CHECK_MACRO_EQ((SCENARIO_TEMPLATE_DEFINE(name, T, id)), (TEST_CASE_TEMPLATE_DEFINE("  Scenario: " name, T, id)));

    CHECK_MACRO_EQ(GIVEN(name), SUBCASE("   Given: " name));
    CHECK_MACRO_EQ(AND_GIVEN(name), SUBCASE("     And: " name));
    CHECK_MACRO_EQ(WHEN(name), SUBCASE("    When: " name));
    CHECK_MACRO_EQ(AND_WHEN(name), SUBCASE("     And: " name));
    CHECK_MACRO_EQ(THEN(name), SUBCASE("    Then: " name));
    CHECK_MACRO_EQ(AND_THEN(name), SUBCASE("     And: " name));
}

TEST_CASE("Type stringification") {
    CHECK_MACRO_EQ(TYPE_TO_STRING(T), TYPE_TO_STRING_AS("T", T));
}

TEST_CASE("Logging macros") {
#define var DOCTEST_ANONYMOUS(DOCTEST_MESSAGE_)
    CHECK_MACRO_EQ(MESSAGE(arg - list), DOCTEST_ADD_AT_IMPL(is_warn, __FILE__, __LINE__, var, arg - list));
    CHECK_MACRO_EQ(FAIL_CHECK(arg - list), DOCTEST_ADD_AT_IMPL(is_check, __FILE__, __LINE__, var, arg - list));
    CHECK_MACRO_EQ(FAIL(arg - list), DOCTEST_ADD_AT_IMPL(is_require, __FILE__, __LINE__, var, arg - list));

    // clang-format off
    CHECK_MACRO_EQ(ADD_MESSAGE_AT(file, line, arg - list), DOCTEST_ADD_AT_IMPL(is_warn, file, line, var, arg - list));
    CHECK_MACRO_EQ(ADD_FAIL_CHECK_AT(file, line, arg - list), DOCTEST_ADD_AT_IMPL(is_check, file, line, var, arg - list));
    CHECK_MACRO_EQ(ADD_FAIL_AT(file, line, arg - list), DOCTEST_ADD_AT_IMPL(is_require, file, line, var, arg - list));
    // clang-format on
#undef var

    // clang-format off
    CHECK_MACRO_EQ(CAPTURE(x), INFO("x" " := ", x));
    // clang-format on
}

TEST_CASE("Assertion macros") {
    CHECK_MACRO_EQ(WARN(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_WARN, expr));
    CHECK_MACRO_EQ(CHECK(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_CHECK, expr));
    CHECK_MACRO_EQ(REQUIRE(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_REQUIRE, expr));

    CHECK_MACRO_EQ(WARN_FALSE(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_WARN_FALSE, expr));
    CHECK_MACRO_EQ(CHECK_FALSE(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_CHECK_FALSE, expr));
    CHECK_MACRO_EQ(REQUIRE_FALSE(expr), DOCTEST_ASSERT_IMPLEMENT_1(DT_REQUIRE_FALSE, expr));

    CHECK_MACRO_EQ(WARN_UNARY(expr), DOCTEST_UNARY_ASSERT(DT_WARN_UNARY, expr));
    CHECK_MACRO_EQ(CHECK_UNARY(expr), DOCTEST_UNARY_ASSERT(DT_CHECK_UNARY, expr));
    CHECK_MACRO_EQ(REQUIRE_UNARY(expr), DOCTEST_UNARY_ASSERT(DT_REQUIRE_UNARY, expr));

    CHECK_MACRO_EQ(WARN_UNARY_FALSE(expr), DOCTEST_UNARY_ASSERT(DT_WARN_UNARY_FALSE, expr));
    CHECK_MACRO_EQ(CHECK_UNARY_FALSE(expr), DOCTEST_UNARY_ASSERT(DT_CHECK_UNARY_FALSE, expr));
    CHECK_MACRO_EQ(REQUIRE_UNARY_FALSE(expr), DOCTEST_UNARY_ASSERT(DT_REQUIRE_UNARY_FALSE, expr));

    CHECK_MACRO_EQ(WARN_EQ(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_EQ, eq, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_EQ(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_EQ, eq, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_EQ(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_EQ, eq, lhs, rhs));

    CHECK_MACRO_EQ(WARN_NE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_NE, ne, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_NE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_NE, ne, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_NE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_NE, ne, lhs, rhs));

    CHECK_MACRO_EQ(WARN_LT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_LT, lt, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_LT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_LT, lt, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_LT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_LT, lt, lhs, rhs));

    CHECK_MACRO_EQ(WARN_GT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_GT, gt, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_GT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_GT, gt, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_GT(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_GT, gt, lhs, rhs));

    CHECK_MACRO_EQ(WARN_LE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_LE, le, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_LE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_LE, le, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_LE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_LE, le, lhs, rhs));

    CHECK_MACRO_EQ(WARN_GE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_WARN_GE, ge, lhs, rhs));
    CHECK_MACRO_EQ(CHECK_GE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_CHECK_GE, ge, lhs, rhs));
    CHECK_MACRO_EQ(REQUIRE_GE(lhs, rhs), DOCTEST_BINARY_ASSERT(DT_REQUIRE_GE, ge, lhs, rhs));

    CHECK_MACRO_EQ(WARN_THROWS(expr), DOCTEST_ASSERT_THROWS_WITH((expr), "expr", DT_WARN_THROWS, ""));
    CHECK_MACRO_EQ(CHECK_THROWS(expr), DOCTEST_ASSERT_THROWS_WITH((expr), "expr", DT_CHECK_THROWS, ""));
    CHECK_MACRO_EQ(REQUIRE_THROWS(expr), DOCTEST_ASSERT_THROWS_WITH((expr), "expr", DT_REQUIRE_THROWS, ""));

    CHECK_MACRO_EQ(WARN_THROWS_AS(expr, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_WARN_THROWS_AS, "", as));
    CHECK_MACRO_EQ(CHECK_THROWS_AS(expr, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_CHECK_THROWS_AS, "", as));
    CHECK_MACRO_EQ(REQUIRE_THROWS_AS(expr, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_REQUIRE_THROWS_AS, "", as));

    // clang-format off
    CHECK_MACRO_EQ(WARN_THROWS_WITH(expr, with), DOCTEST_ASSERT_THROWS_WITH(expr, "expr", DT_WARN_THROWS_WITH, with));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH(expr, with), DOCTEST_ASSERT_THROWS_WITH(expr, "expr", DT_CHECK_THROWS_WITH, with));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH(expr, with), DOCTEST_ASSERT_THROWS_WITH(expr, "expr", DT_REQUIRE_THROWS_WITH, with));
    // clang-format on

    // clang-format off
    CHECK_MACRO_EQ(WARN_THROWS_WITH_AS(expr, with, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_WARN_THROWS_WITH_AS, with, as));
    CHECK_MACRO_EQ(CHECK_THROWS_WITH_AS(expr, with, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_CHECK_THROWS_WITH_AS, with, as));
    CHECK_MACRO_EQ(REQUIRE_THROWS_WITH_AS(expr, with, as), DOCTEST_ASSERT_THROWS_AS(expr, DT_REQUIRE_THROWS_WITH_AS, with, as));
    // clang-format on

    CHECK_MACRO_EQ(WARN_NOTHROW(expr), DOCTEST_ASSERT_NOTHROW(DT_WARN_NOTHROW, expr));
    CHECK_MACRO_EQ(CHECK_NOTHROW(expr), DOCTEST_ASSERT_NOTHROW(DT_CHECK_NOTHROW, expr));
    CHECK_MACRO_EQ(REQUIRE_NOTHROW(expr), DOCTEST_ASSERT_NOTHROW(DT_REQUIRE_NOTHROW, expr));
}

TEST_CASE("[deprecated] Value conversions") {
    CHECK_MACRO_EQ(TO_LVALUE(value), value);
}

TEST_CASE("[deprecated] Fast-assertions") {
    CHECK_MACRO_EQ(FAST_WARN_EQ(lhs, rhs), WARN_EQ(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_EQ(lhs, rhs), CHECK_EQ(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_EQ(lhs, rhs), REQUIRE_EQ(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_NE(lhs, rhs), WARN_NE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_NE(lhs, rhs), CHECK_NE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_NE(lhs, rhs), REQUIRE_NE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_LT(lhs, rhs), WARN_LT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_LT(lhs, rhs), CHECK_LT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_LT(lhs, rhs), REQUIRE_LT(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_GT(lhs, rhs), WARN_GT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_GT(lhs, rhs), CHECK_GT(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_GT(lhs, rhs), REQUIRE_GT(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_LE(lhs, rhs), WARN_LE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_LE(lhs, rhs), CHECK_LE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_LE(lhs, rhs), REQUIRE_LE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_GE(lhs, rhs), WARN_GE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_CHECK_GE(lhs, rhs), CHECK_GE(lhs, rhs));
    CHECK_MACRO_EQ(FAST_REQUIRE_GE(lhs, rhs), REQUIRE_GE(lhs, rhs));

    CHECK_MACRO_EQ(FAST_WARN_UNARY(value), WARN_UNARY(value));
    CHECK_MACRO_EQ(FAST_CHECK_UNARY(value), CHECK_UNARY(value));
    CHECK_MACRO_EQ(FAST_REQUIRE_UNARY(value), REQUIRE_UNARY(value));

    CHECK_MACRO_EQ(FAST_WARN_UNARY_FALSE(value), WARN_UNARY_FALSE(value));
    CHECK_MACRO_EQ(FAST_CHECK_UNARY_FALSE(value), CHECK_UNARY_FALSE(value));
    CHECK_MACRO_EQ(FAST_REQUIRE_UNARY_FALSE(value), REQUIRE_UNARY_FALSE(value));
}
