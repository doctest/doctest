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

TEST_SUITE("Test suite filenames can be reduced to their basename with --no-path-filenames / -npf") {
    // Since the full filename is unpredictable, we need to be a bit creative
    // in how we do this test. The easiest option is to assert that the relative
    // component (e.g. "tests/test.cli.no-path-filenames.cpp") is present by-default,
    // but after specifying --no-path-filenames, we no longer get the prefix
    static const auto filename = "tests/test.cli.run.no-path-filenames.cpp";
    static const auto basename = "test.cli.run.no-path-filenames.cpp";

    TEST_CASE("Without --no-path-filenames") {
        auto exe = executable::current();
        auto result = exe.run(args);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == Contains(filename));
    }

    TEST_CASE("With --no-path-filenames") {
        auto exe = executable::current();
        auto result = exe.run(args + arg_list{"--no-path-filenames"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out != Contains(filename));
        CHECK(result.out == Contains(basename));
    }
}
