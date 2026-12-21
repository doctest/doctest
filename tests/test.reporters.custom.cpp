// A reporter is a plugin which is registered with doctest statically,
// and enabled by passing `--reporter=<name>` on the command-line.
//
// For this test suite, we will construct a reporter which
// prints to the global stderr stream.

#define UTILS_TO_STRING_FORMATTER pretty
#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/text.h>
#include <utils/to_string.h>
using namespace utils;

namespace {

class example : public doctest::IReporter {
private:
    std::ostream &os;

public:
    inline example(const doctest::ContextOptions &opts)
        : os(*opts.cout) {}

    inline void report_query(const doctest::QueryData &query) override {
        os << "report_query(" << query << ")" << std::endl;
    }

    inline void test_run_start() override {
        os << "test_run_start()" << std::endl;
    }

    inline void test_run_end(const doctest::TestRunStats &stats) override {
        os << "test_run_end(" << stats << ")" << std::endl;
    }

    inline void test_case_start(const doctest::TestCaseData &test_case) override {
        os << "test_case_start(" << test_case << ")" << std::endl;
    }

    inline void test_case_reenter(const doctest::TestCaseData &test_case) override {
        os << "test_case_reenter(" << test_case << ")" << std::endl;
    }

    inline void test_case_end(const doctest::CurrentTestCaseStats &test_case_stats) override {
        auto test_case_stats_ = test_case_stats;
        test_case_stats_.seconds = -1;
        os << "test_case_end(" << test_case_stats_ << ")" << std::endl;
    }

    inline void test_case_exception(const doctest::TestCaseException &exception) override {
        os << "test_case_exception(" << exception << ")" << std::endl;
    }

    inline void subcase_start(const doctest::SubcaseSignature &subcase) override {
        os << "subcase_start(" << subcase << ")" << std::endl;
    }

    inline void subcase_end() override {
        os << "subcase_end()" << std::endl;
    }

    inline void log_assert(const doctest::AssertData &assert) override {
        os << "log_assert(" << assert << ")" << std::endl;
    }

    inline void log_message(const doctest::MessageData &message) override {
        os << "log_message(" << message << ")" << std::endl;
    }

    inline void test_case_skipped(const doctest::TestCaseData &test_case) override {
        os << "test_case_skipped(" << test_case << ")" << std::endl;
    }
};

} // namespace

REGISTER_REPORTER("example", 0, example);

TEST_CASE("Listeners appear in the --list-reporters output in their own section") {
    auto exe = executable::current();
    auto result = exe.run({"--no-intro", "--no-version", "--list-reporters"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
    [doctest] listing all registered reporters
    priority:     0 name: console
    priority:     0 name: example
    priority:     0 name: junit
    priority:     0 name: xml
  )"));
}
