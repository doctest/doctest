#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief constants */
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

TEST_SUITE("[CHECK][unary] Decomposing unary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(t);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(f);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][unary]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][unary] Decomposing unary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][unary] Decomposing unary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK_FALSE][unary] Decomposing unary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK_FALSE(f);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK_FALSE(t);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK_FALSE][unary]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK_FALSE][unary] Decomposing unary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK_FALSE( f ) is correct!
              values: CHECK_FALSE( false )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK_FALSE][unary] Decomposing unary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK_FALSE( t ) is NOT correct!
              values: CHECK_FALSE( true )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator==] Decomposing binary assertions") {
    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(y == y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(y == z);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator==]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator==] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( y == y ) is correct!
              values: CHECK( 2 == 2 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator==] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( y == z ) is NOT correct!
              values: CHECK( 2 == 3 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator!=] Decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(y != z);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(y != y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator!=]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator!=] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( y != z ) is correct!
              values: CHECK( 2 != 3 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator!=] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( y != y ) is NOT correct!
              values: CHECK( 2 != 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator<] Decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(y < z);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(y < y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator<]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator<] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( y < z ) is correct!
              values: CHECK( 2 <  3 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator<] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( y < y ) is NOT correct!
              values: CHECK( 2 <  2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator>] Decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(z > y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(y > y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator>]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator>] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( z > y ) is correct!
              values: CHECK( 3 >  2 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator>] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( y > y ) is NOT correct!
              values: CHECK( 2 >  2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator<=] Decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(y <= y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(z <= y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator<=]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator<=] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( y <= y ) is correct!
              values: CHECK( 2 <= 2 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator<=] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( z <= y ) is NOT correct!
              values: CHECK( 3 <= 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}

TEST_SUITE("[CHECK][operator>=] Decomposing binary assertions") {

    TEST_CASE("[subprocess] Passing" * subprocess::only()) {
        CHECK(y >= y);
    }

    TEST_CASE("[subprocess] Failing" * subprocess::only()) {
        CHECK(x >= y);
    }

    TEST_CASE("Assert behaves as expected") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[CHECK][operator>=]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator>=] Decomposing binary assertions
            TEST CASE:  [subprocess] Passing

            test.asserts.decomposing.cpp:0: SUCCESS: CHECK( y >= y ) is correct!
              values: CHECK( 2 >= 2 )

            ===============================================================================
            test.asserts.decomposing.cpp:0:
            TEST SUITE: [CHECK][operator>=] Decomposing binary assertions
            TEST CASE:  [subprocess] Failing

            test.asserts.decomposing.cpp:0: ERROR: CHECK( x >= y ) is NOT correct!
              values: CHECK( 1 >= 2 )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
