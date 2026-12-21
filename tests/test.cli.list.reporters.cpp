#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
};

} // namespace

TEST_CASE("Registered reporters can be enumerate with --list-reporters / -lr") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--list-reporters"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        [doctest] listing all registered reporters
        priority:     0 name: console
        priority:     0 name: junit
        priority:     0 name: xml
    )"));
}
