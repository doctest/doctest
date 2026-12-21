#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/filesystem.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <fstream>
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

TEST_CASE("[subprocess] Test case" * subprocess::only()) {
    CHECK(1 + 1 == 2);
}

TEST_SUITE("Output can be redirected with --out / -o") {

    TEST_CASE("Without --out") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.out.file.cpp:0:
            TEST CASE:  [subprocess] Test case

            test.cli.out.file.cpp:0: SUCCESS: CHECK( 1 + 1 == 2 ) is correct!
              values: CHECK( 2 == 2 )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 1 | 1 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --out=output.txt") {
        filesystem::remove("output.txt");

        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args + arg_list{"--out=output.txt"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == "");

        CHECK(filesystem::read("output.txt") == text::dedent(R"(
            ===============================================================================
            test.cli.out.file.cpp:0:
            TEST CASE:  [subprocess] Test case

            test.cli.out.file.cpp:0: SUCCESS: CHECK( 1 + 1 == 2 ) is correct!
              values: CHECK( 2 == 2 )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 1 | 1 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --output=path/to/output.txt without the directory existing") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto result = exe.run(args + reporter.args + arg_list{"--out=path/to/output.txt"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == text::dedent(R"(
            [doctest] Could not open path/to/output.txt for writing!
            [doctest] Defaulting to std::cout instead
        )"));
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.out.file.cpp:0:
            TEST CASE:  [subprocess] Test case

            test.cli.out.file.cpp:0: SUCCESS: CHECK( 1 + 1 == 2 ) is correct!
              values: CHECK( 2 == 2 )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 1 | 1 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));

        CHECK(!filesystem::exists("path/to/output.txt"));
    }
}
