#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief a substitution from {version} -> DOCTEST_VERSION_STR */
static const auto version = [] { return text::replacer{"{version}", DOCTEST_VERSION_STR}; };

/** @brief Banner text */
static const auto banner = R"([doctest] doctest version is "{version}")" * version();

} // namespace

TEST_SUITE("Library version prologue can be suppressed with --no-version") {

    TEST_CASE("Without --no-version") {
        auto exe = executable::current();
        auto result = exe.run({"--help"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == doctest::Contains(banner));
    }

    TEST_CASE("With --no-version") {
        auto exe = executable::current();
        auto result = exe.run({"--help", "--no-version"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out != doctest::Contains(banner));
    }
}
