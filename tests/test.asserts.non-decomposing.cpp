#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

namespace {

constexpr auto x = 1, y = 2, z = 3;
constexpr auto t = true, f = false;

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("[CHECK_UNARY] Non-decomposing unary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_UNARY(t);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_UNARY(f);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_UNARY]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_UNARY] Non-decomposing unary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_UNARY( t ) is correct!
              values: CHECK_UNARY( true )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_UNARY] Non-decomposing unary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_UNARY( f ) is NOT correct!
              values: CHECK_UNARY( false )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_UNARY_FALSE] Non-decomposing unary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_UNARY_FALSE(f);
    }
    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_UNARY_FALSE(t);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto result = exe.run(args + reporter.args + arg_list{"--test-suite=*[CHECK_UNARY_FALSE]*"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_UNARY_FALSE] Non-decomposing unary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_UNARY_FALSE( f ) is correct!
              values: CHECK_UNARY_FALSE( false )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_UNARY_FALSE] Non-decomposing unary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_UNARY_FALSE( t ) is NOT correct!
              values: CHECK_UNARY_FALSE( true )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_EQ] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_EQ(y, y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_EQ(y, z);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_EQ]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_EQ] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_EQ( y, y ) is correct!
              values: CHECK_EQ( 2, 2 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_EQ] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_EQ( y, z ) is NOT correct!
              values: CHECK_EQ( 2, 3 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_NE] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_NE(y, z);
    }
    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_NE(y, y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_NE]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_NE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_NE( y, z ) is correct!
              values: CHECK_NE( 2, 3 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_NE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_NE( y, y ) is NOT correct!
              values: CHECK_NE( 2, 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_LT] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_LT(y, z);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_LT(y, y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_LT]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_LT] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_LT( y, z ) is correct!
              values: CHECK_LT( 2, 3 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_LT] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_LT( y, y ) is NOT correct!
              values: CHECK_LT( 2, 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_GT] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_GT(z, y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_GT(y, y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_GT]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_GT] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_GT( z, y ) is correct!
              values: CHECK_GT( 3, 2 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_GT] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_GT( y, y ) is NOT correct!
              values: CHECK_GT( 2, 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_LE] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_LE(y, y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_LE(z, y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_LE]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_LE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_LE( y, y ) is correct!
              values: CHECK_LE( 2, 2 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_LE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_LE( z, y ) is NOT correct!
              values: CHECK_LE( 3, 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_GE] Non-decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_GE(y, y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_GE(x, y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_GE]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_GE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.non-decomposing.cpp:0: SUCCESS: CHECK_GE( y, y ) is correct!
              values: CHECK_GE( 2, 2 )

            ===============================================================================
            test.asserts.non-decomposing.cpp:0:
            TEST SUITE: [CHECK_GE] Non-decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.non-decomposing.cpp:0: ERROR: CHECK_GE( x, y ) is NOT correct!
              values: CHECK_GE( 1, 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
