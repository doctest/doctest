// The REGISTER_REPORTER macro supports a `priority` argument
// which allows for reporters with identical names to be given
// order-priority. This simply means that reporters with a
// higher priority are run _after_ other reporters of the same
// name with a lower priority. It does NOT exclude other reporters
// from being run, which some may assume to be the case.
//
// For this test suite, we will construct a myriad of reporters
// which will set various priority levels

#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/text.h>
#include <string>
#include <iostream>
using namespace utils;

namespace {

class base : public doctest::IReporter {
public:
    inline base(const doctest::ContextOptions &) {}

    inline void report_query(const doctest::QueryData &) override {}
    inline void test_run_start() override {}
    inline void test_run_end(const doctest::TestRunStats &) override {}
    inline void test_case_start(const doctest::TestCaseData &) override {}
    inline void test_case_reenter(const doctest::TestCaseData &) override {}
    inline void test_case_end(const doctest::CurrentTestCaseStats &) override {}
    inline void test_case_exception(const doctest::TestCaseException &) override {}
    inline void subcase_start(const doctest::SubcaseSignature &) override {}
    inline void subcase_end() override {}
    inline void log_assert(const doctest::AssertData &) override {}
    inline void log_message(const doctest::MessageData &) override {}
    inline void test_case_skipped(const doctest::TestCaseData &) override {}
};

template <int N>
struct example : public base {
    using base::base;
};

template <int N>
struct console : public base {
    using base::base;
};

template <int N>
struct junit : public base {
    using base::base;
};

template <int N>
struct xml : public base {
    using base::base;
};

} // namespace

/* Multiple reporters with differing priorities */
REGISTER_REPORTER("example", 0, example<0>);
REGISTER_REPORTER("example", 1, example<1>);
REGISTER_REPORTER("example", 2, example<2>);

/* Reporter over a builtin reporter, but with a lower priority than the default */
REGISTER_REPORTER("junit", -1, junit<-1>);

/* Reporter over a builtin reporter, but with a higher priority than the default */
REGISTER_REPORTER("xml", 1, xml<1>);

TEST_CASE("All reporters appear in the --list-reporters output") {
    auto exe = executable::current();
    auto result = exe.run({"--no-intro", "--no-version", "--list-reporters"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
    [doctest] listing all registered reporters
    priority:    -1 name: junit
    priority:     0 name: console
    priority:     0 name: example
    priority:     0 name: junit
    priority:     0 name: xml
    priority:     1 name: example
    priority:     1 name: xml
    priority:     2 name: example
  )"));
}
