#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/filesystem.h>
#include <utils/fixture.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
using namespace utils;

#if defined(__has_feature)
#if __has_feature(thread_sanitizer)
#define THREAD_SANITIZER
#endif
#endif

namespace {

/** @brief Test fixture folder */
static const auto fixtures = filesystem::join("tests", "test.reporters.builtin");

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-time-in-output",
    "--no-skipped-summary",
};

namespace detail {
static const auto version = []() -> text::replacer { return {"{version}", DOCTEST_VERSION_STR}; };

static const auto binary = []() -> text::replacer {
    return {"{binary}", doctest::getContextOptions()->binary_name.c_str()};
};

static const auto source_directory = []() -> text::replacer { return {"{source-directory}", ROOT_DIRECTORY}; };

} // namespace detail

static inline std::vector<text::replacer> replacements() {
    return {
        detail::version(),
        detail::binary(),
        detail::source_directory(),
    };
}

} // namespace

TEST_SUITE("Queries") {

    TEST_CASE("Querying the program version") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto result = exe.run(args + reporter.args + arg_list{"--version"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(
            result.out == fixture(filesystem::join({fixtures, "query.version", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Querying the available listeners and reporters") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto result = exe.run(args + reporter.args + arg_list{"--list-reporters"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            fixture(filesystem::join({fixtures, "query.list-reporters", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Listing matching test suites") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/query.cpp"};
        auto result = exe.run(args + reporter.args + focus + arg_list{"--list-test-suites"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            fixture(filesystem::join({fixtures, "query.list-test-suites", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Listing matching test cases") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/query.cpp"};
        auto result = exe.run(args + reporter.args + focus + arg_list{"--list-test-cases"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            fixture(filesystem::join({fixtures, "query.list-test-cases", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Counting matching test cases") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/query.cpp"};
        auto result = exe.run(args + reporter.args + focus + arg_list{"--count"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == fixture(filesystem::join({fixtures, "query.count", reporter.filename()}), replacements()));
    }
}

TEST_SUITE("Assertions") {

    TEST_CASE("Decomposing assertions") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/asserts.cpp", "--test-suite=*[asserts][decomposing]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            fixture(filesystem::join({fixtures, "asserts.decomposing", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Non-decomposing assertions") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/asserts.cpp", "--test-suite=*[asserts][non-decomposing]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "asserts.non-decomposing", reporter.filename()}), replacements())
        );
    }
}

TEST_SUITE("Decorators") {

    TEST_CASE("doctest::description") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][description]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.description", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::skip") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][skip]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.skip", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::no_output") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][no_output]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.no-output", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::timeout") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][timeout]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.timeout", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::may_fail") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][may_fail]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.may-fail", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::should_fail") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][should_fail]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "decorators.should-fail", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("doctest::expected_failures") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/decorators.cpp", "--test-suite=[subprocess][expected_failures]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(
                filesystem::join({fixtures, "decorators.expected-failures", reporter.filename()}), replacements()
            )
        );
    }
}

TEST_SUITE("Subcases") {

    TEST_CASE("Flat subcases") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/subcases.cpp", "--test-case=[subprocess][flat]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "subcases.flat", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("Nested subcases") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/subcases.cpp", "--test-case=[subprocess][nested]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "subcases.nested", reporter.filename()}), replacements())
        );
    }

    TEST_CASE("BDD subcases") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/subcases.cpp", "--test-case=[subprocess][bdd]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "subcases.bdd", reporter.filename()}), replacements())
        );
    }
}

TEST_SUITE("Templates") {
    TEST_CASE("Templated test case") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/templates.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out == utils::fixture(filesystem::join({fixtures, "templates", reporter.filename()}), replacements())
        );
    }
}

TEST_SUITE("Generators") {
    TEST_CASE("Test case with generated values") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/generators.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "generators", reporter.filename()}), replacements())
        );
    }
}

TEST_SUITE("Logging") {
    TEST_CASE("Test case with logging") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/logging.cpp"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "logging", reporter.filename()}), replacements())
        );
    }
}

TEST_SUITE("Signals") {
#if defined(DOCTEST_PLATFORM_WINDOWS)
    TEST_CASE("test case triggering a Windows signal") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/signals.cpp", "--test-case=[subprocess][windows]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "signals.windows", reporter.filename()}), replacements())
        );
    }
#endif

#if (defined(DOCTEST_PLATFORM_LINUX) || defined(DOCTEST_PLATFORM_MAC)) && !defined(THREAD_SANITIZER)
    TEST_CASE("test case triggering a UNIX signal") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/signals.cpp", "--test-case=[subprocess][unix]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "signals.unix", reporter.filename()}), replacements())
        );
    }
#endif

    TEST_CASE("Test case triggering an uncaught exception") {
        auto exe = executable::current();
        auto reporter = GENERATE(REPORTERS);
        auto focus = arg_list{"--source-file=*/signals.cpp", "--test-case=[subprocess][exception]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(
            result.out ==
            utils::fixture(filesystem::join({fixtures, "signals.exceptions", reporter.filename()}), replacements())
        );
    }
}
