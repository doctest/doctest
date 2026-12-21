#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;
using doctest::Contains;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_CASE("[subprocess] Failing assertion" * subprocess::only()) {
    CHECK(false);
}

TEST_SUITE("Test suite filenames can have prefixed removed with --strip-file-prefixes / -sfp") {
    // Like with test.cli.no-path-filenames.cpp, we cannot easily know what the full
    // filename is for our file, but we know it should look something like
    // ${PREFIX}/tests/test.cli.run.strip-file-prefixes.cpp
    // So, we just need cmake to provide us the ${PREFIX}
    static const auto prefix = std::string(ROOT_DIRECTORY);

    TEST_CASE("With --strip-file-prefixes") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--strip-file-prefixes=" + prefix});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            /tests/test.cli.run.strip-file-prefixes.cpp:0:
            TEST CASE:  [subprocess] Failing assertion

            /tests/test.cli.run.strip-file-prefixes.cpp:0: ERROR: CHECK( false ) is NOT correct!
              values: CHECK( false )

            ===============================================================================
            [doctest] test cases: 1 | 0 passed | 1 failed |
            [doctest] assertions: 1 | 0 passed | 1 failed |
            [doctest] Status: FAILURE!
        )"));
    }
}
