#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("Tests from specific files can be selected with --source-file / -sf") {

    TEST_CASE("With --source-file=*/bar.cpp") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--source-file=*/bar.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            bar.cpp:0:
            TEST CASE:  [bar] Passing assertion

            bar.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            bar.cpp:0:
            TEST CASE:  [bar] Failing assertion

            bar.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --source-file=*/foo.cpp,*/bar.cpp") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--source-file=*/foo.cpp,*/bar.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            bar.cpp:0:
            TEST CASE:  [bar] Passing assertion

            bar.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            bar.cpp:0:
            TEST CASE:  [bar] Failing assertion

            bar.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            foo.cpp:0:
            TEST CASE:  [foo] Passing assertion

            foo.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            foo.cpp:0:
            TEST CASE:  [foo] Failing assertion

            foo.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 4 | 2 passed | 2 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --source-file=unknown") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--source-file=unknown"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 0 | 0 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("Tests from specific files can be excluded with --source-file-exclude / -sfe") {

    TEST_CASE("With --source-file-exclude=*/bar.cpp") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--source-file-exclude=*/bar.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            baz.cpp:0:
            TEST CASE:  [baz] Passing assertion

            baz.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            baz.cpp:0:
            TEST CASE:  [baz] Failing assertion

            baz.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            foo.cpp:0:
            TEST CASE:  [foo] Passing assertion

            foo.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            foo.cpp:0:
            TEST CASE:  [foo] Failing assertion

            foo.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 4 | 2 passed | 2 failed |
            [doctest] assertions: 4 | 2 passed | 2 failed |
            [doctest] Status: FAILURE!
        )"));
    }

    TEST_CASE("With --source-file-exclude=*/foo.cpp,*/bar.cpp") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--source-file-exclude=*/foo.cpp,*/bar.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            baz.cpp:0:
            TEST CASE:  [baz] Passing assertion

            baz.cpp:0: SUCCESS: CHECK( t ) is correct!
              values: CHECK( true )

            ===============================================================================
            baz.cpp:0:
            TEST CASE:  [baz] Failing assertion

            baz.cpp:0: ERROR: CHECK( f ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 2 | 1 passed | 1 failed |
            [doctest] assertions: 2 | 1 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
