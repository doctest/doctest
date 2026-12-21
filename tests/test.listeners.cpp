#include <utils/timer.h>
#define DOCTEST_CONFIG_GETCURRENTTICKS ::utils::timer::current_tick
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define UTILS_TO_STRING_FORMATTER pretty
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/text.h>
#include <utils/to_string.h>
#include <utils/subprocess.h>
#include <iostream>
#include <sstream>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
};

/** @brief Reporter which prints all of its arguments */
class example : public doctest::IReporter {
private:
    std::stringstream ignore = {};
    std::ostream &os;

public:
    inline example(const doctest::ContextOptions &)
        : os(subprocess::is_subprocess() ? std::cerr : ignore) {}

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
        os << "test_case_end(" << test_case_stats << ")" << std::endl;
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

REGISTER_LISTENER("example", 0, example);

TEST_CASE("[subprocess] Successful assertion" * subprocess::only()) {
    CHECK(1 + 1 == 2);
}

TEST_CASE("[subprocess] Failed assertion" * subprocess::only()) {
    CHECK(1 + 1 == 3);
}

TEST_CASE("Listeners appear in the --list-reporters output in their own section") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--list-reporters"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == text::dedent(R"(
        report_query(QueryData {
          .run_stats = nullptr,
          .num_data = 0,
          .data = {},
        })
    )"));
    CHECK(result.out == text::dedent(R"(
        [doctest] listing all registered listeners
        priority:     0 name: example
        [doctest] listing all registered reporters
        priority:     0 name: console
        priority:     0 name: junit
        priority:     0 name: xml
    )"));
}

TEST_CASE("Observing the listener output") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--quiet"});

    CHECK(result.exit_code != 0);
    CHECK(result.err == text::dedent(R"(
        test_run_start()
        test_case_start(TestCaseData {
          .m_file = /tests/test.listeners.cpp,
          .m_line = 86,
          .m_name = "[subprocess] Successful assertion",
          .m_test_suite = "",
          .m_description = nullptr,
          .m_skip = 0,
          .m_focus = 1,
          .m_no_breaks = 0,
          .m_no_output = 0,
          .m_may_fail = 0,
          .m_should_fail = 0,
          .m_expected_failures = 0,
          .m_timeout = 0,
        })
        log_assert(AssertData {
          .m_test_case = TestCaseData {
            .m_file = /tests/test.listeners.cpp,
            .m_line = 86,
            .m_name = "[subprocess] Successful assertion",
            .m_test_suite = "",
            .m_description = nullptr,
            .m_skip = 0,
            .m_focus = 1,
            .m_no_breaks = 0,
            .m_no_output = 0,
            .m_may_fail = 0,
            .m_should_fail = 0,
            .m_expected_failures = 0,
            .m_timeout = 0,
          },
          .m_at = 10,
          .m_file = /tests/test.listeners.cpp,
          .m_line = 87,
          .m_expr = "1 + 1 == 2",
          .m_failed = 0,
          .m_threw = 0,
          .m_exception = ,
          .m_decomp = ,
          .m_threw_as = 0,
          .m_exception_type = "",
        })
        test_case_end(CurrentTestCaseStats {
          .numAssertsCurrentTest = 1,
          .numAssertsFailedCurrentTest = 0,
          .seconds = 0,
          .failure_flags = 0,
          .testCaseSuccess = 1,
        })
        test_case_start(TestCaseData {
          .m_file = /tests/test.listeners.cpp,
          .m_line = 90,
          .m_name = "[subprocess] Failed assertion",
          .m_test_suite = "",
          .m_description = nullptr,
          .m_skip = 0,
          .m_focus = 1,
          .m_no_breaks = 0,
          .m_no_output = 0,
          .m_may_fail = 0,
          .m_should_fail = 0,
          .m_expected_failures = 0,
          .m_timeout = 0,
        })
        log_assert(AssertData {
          .m_test_case = TestCaseData {
            .m_file = /tests/test.listeners.cpp,
            .m_line = 90,
            .m_name = "[subprocess] Failed assertion",
            .m_test_suite = "",
            .m_description = nullptr,
            .m_skip = 0,
            .m_focus = 1,
            .m_no_breaks = 0,
            .m_no_output = 0,
            .m_may_fail = 0,
            .m_should_fail = 0,
            .m_expected_failures = 0,
            .m_timeout = 0,
          },
          .m_at = 10,
          .m_file = /tests/test.listeners.cpp,
          .m_line = 91,
          .m_expr = "1 + 1 == 3",
          .m_failed = 1,
          .m_threw = 0,
          .m_exception = ,
          .m_decomp = 2 == 3,
          .m_threw_as = 0,
          .m_exception_type = "",
        })
        test_case_end(CurrentTestCaseStats {
          .numAssertsCurrentTest = 1,
          .numAssertsFailedCurrentTest = 1,
          .seconds = 0,
          .failure_flags = 1,
          .testCaseSuccess = 0,
        })
        test_case_skipped(TestCaseData {
          .m_file = /tests/test.listeners.cpp,
          .m_line = 94,
          .m_name = "Listeners appear in the --list-reporters output in their own section",
          .m_test_suite = "",
          .m_description = nullptr,
          .m_skip = 0,
          .m_focus = 0,
          .m_no_breaks = 0,
          .m_no_output = 0,
          .m_may_fail = 0,
          .m_should_fail = 0,
          .m_expected_failures = 0,
          .m_timeout = 0,
        })
        test_case_skipped(TestCaseData {
          .m_file = /tests/test.listeners.cpp,
          .m_line = 116,
          .m_name = "Observing the listener output",
          .m_test_suite = "",
          .m_description = nullptr,
          .m_skip = 0,
          .m_focus = 0,
          .m_no_breaks = 0,
          .m_no_output = 0,
          .m_may_fail = 0,
          .m_should_fail = 0,
          .m_expected_failures = 0,
          .m_timeout = 0,
        })
        test_run_end(TestRunStats {
          .numTestCases = 4,
          .numTestCasesPassingFilters = 2,
          .numTestSuitesPassingFilters = 0,
          .numTestCasesFailed = 1,
          .numAsserts = 2,
          .numAssertsFailed = 1,
        })
    )"));
    CHECK(result.out == "");
}
