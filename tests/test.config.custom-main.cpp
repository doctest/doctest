#define DOCTEST_CONFIG_IMPLEMENT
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

int main(int argc, char **argv) {
    doctest::Context ctx{argc, argv};

    if (subprocess::is_subprocess()) {
        std::cout << "[subprocess] Pre-test" << std::endl;
        auto result = ctx.run();
        std::cout << "[subprocess] Post-test" << std::endl;
        return result;
    } else {
        return ctx.run();
    }
}

TEST_CASE("[subprocess] Test case" * subprocess::only()) {
    CHECK(false);
}

TEST_CASE("main() is responsible for executing tests") {
    auto exe = executable::current();
    auto result = exe.run(args);

    CHECK(result.exit_code != 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        [subprocess] Pre-test
        ===============================================================================
        test.config.custom-main.cpp:0:
        TEST CASE:  [subprocess] Test case

        test.config.custom-main.cpp:0: ERROR: CHECK( false ) is NOT correct!
          values: CHECK( false )

        ===============================================================================
        [doctest] test cases: 1 | 0 passed | 1 failed |
        [doctest] assertions: 1 | 0 passed | 1 failed |
        [doctest] Status: FAILURE!
        [subprocess] Post-test
    )"));
}
