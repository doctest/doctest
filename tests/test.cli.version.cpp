#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief a substitution from {version} -> DOCTEST_VERSION_STR */
static const auto version = [] { return text::replacer{"{version}", DOCTEST_VERSION_STR}; };

} // namespace

TEST_CASE("Library version can be requested via --version / -v") {
    auto exe = executable::current();
    auto result = exe.run({"--version"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        [doctest] doctest version is "{version}"
    )" * version()));
}
