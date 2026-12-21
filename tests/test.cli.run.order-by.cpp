#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/text.h>
#include <algorithm>
#include <ostream>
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

/** @brief Reporter which only emits the test-case name */
class reporter final : public doctest::IReporter {
private:
    /** @private Output stream */
    std::ostream &_out;

public:
    /** @private Constructor */
    inline reporter(const doctest::ContextOptions &opts)
        : _out(*opts.cout) {}

    // /** @private Stubs */
    inline void report_query(const doctest::QueryData &) override {}
    inline void test_run_start() override {}
    inline void test_run_end(const doctest::TestRunStats &) override {}
    inline void test_case_reenter(const doctest::TestCaseData &) override {}
    inline void test_case_end(const doctest::CurrentTestCaseStats &) override {}
    inline void test_case_exception(const doctest::TestCaseException &) override {}
    inline void subcase_start(const doctest::SubcaseSignature &) override {}
    inline void subcase_end() override {}
    inline void log_assert(const doctest::AssertData &) override {}
    inline void log_message(const doctest::MessageData &) override {}
    inline void test_case_skipped(const doctest::TestCaseData &) override {}

    /** @private Emit the file/test-suite/test-case name */
    inline void test_case_start(const doctest::TestCaseData &data) override {
        // clang-format off
        _out << "{ "
             << ".m_file="       << '"' << doctest::skipPathFromFilename(data.m_file.c_str()) << '"' << ", "
             << ".m_test_suite=" << '"' << data.m_test_suite << '"' << ", "
             << ".m_name="       << '"' << data.m_name  << '"' << " "
             << "}" << std::endl;
        // clang-format on
    }
};

DOCTEST_REGISTER_REPORTER("compact", 0, reporter);

/** @return the @ref input with its lines sorted */
static inline std::string sort_lines(std::string input) {
    auto lines = text::split(input);
    std::sort(lines.begin(), lines.end());
    return text::join(lines);
}

} // namespace

namespace utils {
namespace reporters {
namespace custom {
/** @private  */
static const auto compact = utils::reporter{
    "custom.compact",
    "<no-extension>",
    {"--reporters=compact"},
};
} // namespace custom
} // namespace reporters
} // namespace utils

TEST_SUITE("Test execution order can be controlled with --order-by / -ob") {

    static const auto focus = arg_list{
        "--source-file=*/test.cli.run.order-by/*",
    };

    TEST_CASE("With --order-by=file") {
        auto exe = executable::current();
        auto reporter = reporters::custom::compact;
        auto result = exe.run(args + reporter.args + focus + arg_list{"--order-by=file"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.3" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.2" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.1" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.3" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.2" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.1" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.3" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.2" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.1" }
        )"));
    }

    TEST_CASE("With --order-by=suite") {
        auto exe = executable::current();
        auto reporter = reporters::custom::compact;
        auto result = exe.run(args + reporter.args + focus + arg_list{"--order-by=suite"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.3" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.2" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.1" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.3" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.2" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.1" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.3" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.2" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.1" }
        )"));
    }

    TEST_CASE("With --order-by=name") {
        auto exe = executable::current();
        auto reporter = reporters::custom::compact;
        auto result = exe.run(args + reporter.args + focus + arg_list{"--order-by=name"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.1" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.2" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.3" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.1" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.2" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.3" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.1" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.2" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.3" }
        )"));
    }

    TEST_CASE("With --order-by=rand and --rand-seed=1234") {
        auto exe = executable::current();
        auto reporter = reporters::custom::compact;
        auto result = exe.run(args + reporter.args + focus + arg_list{"--order-by=rand", "--rand-seed=1234"});

        // --order-by=rand is unpredictable across platforms
        result.out = sort_lines(result.out);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.1" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.2" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.3" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.1" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.2" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.3" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.1" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.2" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.3" }
        )"));
    }

    TEST_CASE("With --order-by=none") {
        auto exe = executable::current();
        auto reporter = reporters::custom::compact;
        auto result = exe.run(args + reporter.args + focus + arg_list{"--order-by=none"});

        // --order-by=none is unpredictable across platforms
        result.out = sort_lines(result.out);

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.1" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.2" }
            { .m_file="bar.cpp", .m_test_suite="#2", .m_name="#2.3" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.1" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.2" }
            { .m_file="baz.cpp", .m_test_suite="#3", .m_name="#3.3" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.1" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.2" }
            { .m_file="foo.cpp", .m_test_suite="#1", .m_name="#1.3" }
        )"));
    }
}
