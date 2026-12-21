#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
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

TEST_SUITE("Subprocess tests" * subprocess::only()) {
    TEST_CASE("Successful assertion") {
        CHECK(1 + 1 == 2);
    }

    TEST_CASE("Failing assertion") {
        CHECK(1 + 1 == 3);
    }
}

TEST_SUITE("No console output is produced with --quiet / -q") {

    TEST_CASE("Running a test suite with both passing and failing assertions") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--quiet"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == "");
    }
}
