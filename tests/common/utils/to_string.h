/**
 * @file utils/to_string.h
 * @brief Provides `operator<<` implementations for most core types
 */

#pragma once

#include <doctest/doctest.h>
#include <utils/formatters.h>
#include <utils/text.h>


namespace doctest {

/** @private */
#if defined(UTILS_TO_STRING_FORMATTER)
thread_local inline auto formatter = utils::formatters::UTILS_TO_STRING_FORMATTER;
#else
thread_local inline auto formatter = utils::formatters::compact;
#endif

/** @private */
inline std::ostream &operator<<(std::ostream &os, const ContextOptions &options) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("ContextOptions", [&] -> void {
            formatter.field("out", options.out);
            formatter.field("order_by", options.order_by);
            formatter.field("rand_seed", options.rand_seed);
            formatter.field("first", options.first);
            formatter.field("last", options.last);
            formatter.field("abort_after", options.abort_after);
            formatter.field("subcase_filter_levels", options.subcase_filter_levels);
            formatter.field("success", options.success);
            formatter.field("case_sensitive", options.case_sensitive);
            formatter.field("exit", options.exit);
            formatter.field("duration", options.duration);
            formatter.field("minimal", options.minimal);
            formatter.field("quiet", options.quiet);
            formatter.field("no_throw", options.no_throw);
            formatter.field("no_exitcode", options.no_exitcode);
            formatter.field("no_run", options.no_run);
            formatter.field("no_intro", options.no_intro);
            formatter.field("no_version", options.no_version);
            formatter.field("no_colors", options.no_colors);
            formatter.field("force_colors", options.force_colors);
            formatter.field("no_breaks", options.no_breaks);
            formatter.field("no_skip", options.no_skip);
            formatter.field("gnu_file_line", options.gnu_file_line);
            formatter.field("no_path_in_filenames", options.no_path_in_filenames);
            formatter.field("strip_file_prefixes", options.strip_file_prefixes);
            formatter.field("no_line_numbers", options.no_line_numbers);
            formatter.field("no_debug_output", options.no_debug_output);
            formatter.field("no_skipped_summary", options.no_skipped_summary);
            formatter.field("no_time_in_output", options.no_time_in_output);
            formatter.field("help", options.help);
            formatter.field("version", options.version);
            formatter.field("count", options.count);
            formatter.field("list_test_cases", options.list_test_cases);
            formatter.field("list_test_suites", options.list_test_suites);
            formatter.field("list_reporters", options.list_reporters);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, assertType::Enum type) {
    return os << assertString(type);
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const AssertData &data) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("AssertData", [&] -> void {
            formatter.field("m_test_case", *data.m_test_case);
            formatter.field("m_at", data.m_at);
            formatter.field("m_file", utils::text::remove_prefix(data.m_file, ROOT_DIRECTORY));
            formatter.field("m_line", data.m_line);
            formatter.field("m_expr", data.m_expr);
            formatter.field("m_failed", data.m_failed);
            formatter.field("m_threw", data.m_threw);
            formatter.field("m_exception", data.m_exception);
            formatter.field("m_decomp", data.m_decomp);
            formatter.field("m_threw_as", data.m_threw_as);
            formatter.field("m_exception_type", data.m_exception_type);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const detail::Result &result) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("detail::Result", [&] -> void {
            formatter.field("m_passed", result.m_passed);
            formatter.field("m_decomp", result.m_decomp);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const SubcaseSignature &subcase) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("SubcaseSignature", [&] -> void {
            formatter.field("m_name", subcase.m_name);
            formatter.field("m_file", utils::text::remove_prefix(subcase.m_file, ROOT_DIRECTORY));
            formatter.field("m_line", subcase.m_line);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const detail::Subcase &subcase) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("detail::Subcase", [&] -> void {
            formatter.field("m_signature", subcase.m_signature);
            formatter.field("m_entered", subcase.m_entered);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const detail::TestSuite &test_suite) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("detail::TestSuite", [&] -> void {
            formatter.field("m_test_suite", test_suite.m_test_suite);
            formatter.field("m_description", test_suite.m_description);
            formatter.field("m_skip", test_suite.m_skip);
            formatter.field("m_focus", test_suite.m_focus);
            formatter.field("m_no_breaks", test_suite.m_no_breaks);
            formatter.field("m_no_output", test_suite.m_no_output);
            formatter.field("m_may_fail", test_suite.m_may_fail);
            formatter.field("m_should_fail", test_suite.m_should_fail);
            formatter.field("m_expected_failures", test_suite.m_expected_failures);
            formatter.field("m_timeout", test_suite.m_timeout);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const TestCaseData &test_case) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("TestCaseData", [&] -> void {
            formatter.field("m_file", utils::text::remove_prefix(test_case.m_file.c_str(), ROOT_DIRECTORY));
            formatter.field("m_line", test_case.m_line);
            formatter.field("m_name", test_case.m_name);
            formatter.field("m_test_suite", test_case.m_test_suite);
            formatter.field("m_description", test_case.m_description);
            formatter.field("m_skip", test_case.m_skip);
            formatter.field("m_focus", test_case.m_focus);
            formatter.field("m_no_breaks", test_case.m_no_breaks);
            formatter.field("m_no_output", test_case.m_no_output);
            formatter.field("m_may_fail", test_case.m_may_fail);
            formatter.field("m_should_fail", test_case.m_should_fail);
            formatter.field("m_expected_failures", test_case.m_expected_failures);
            formatter.field("m_timeout", test_case.m_timeout);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const detail::TestCase &test_case) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("detail::TestCase", [&] -> void {
            formatter.field("m_type", test_case.m_type);
            formatter.field("m_template_id", test_case.m_template_id);
            formatter.field("m_full_name", test_case.m_full_name);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const test_suite &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("test_suite", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const description &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("description", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const skip &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("skip", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const focus &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("focus", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const no_breaks &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("no_breaks", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const no_output &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("no_output", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const timeout &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("timeout", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const may_fail &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("may_fail", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const should_fail &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("should_fail", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const expected_failures &decorator) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("expected_failures", [&] -> void { formatter.field("data", decorator.data); });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const MessageData &message) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("MessageData", [&] -> void {
            formatter.field("m_string", message.m_string);
            formatter.field("m_file", utils::text::remove_prefix(message.m_file, ROOT_DIRECTORY));
            formatter.field("m_line", message.m_line);
            formatter.field("m_severity", message.m_severity);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, TestCaseFailureReason::Enum reason) {
    switch (reason) {
        case TestCaseFailureReason::None:                     return os << "None";
        case TestCaseFailureReason::AssertFailure:            return os << "AssertFailure";
        case TestCaseFailureReason::Exception:                return os << "Exception";
        case TestCaseFailureReason::Crash:                    return os << "Crash";
        case TestCaseFailureReason::TooManyFailedAsserts:     return os << "TooManyFailedAsserts";
        case TestCaseFailureReason::Timeout:                  return os << "Timeout";
        case TestCaseFailureReason::ShouldHaveFailedButDidnt: return os << "ShouldHaveFailedButDidnt";
        case TestCaseFailureReason::ShouldHaveFailedAndDid:   return os << "ShouldHaveFailedAndDid";
        case TestCaseFailureReason::DidntFailExactlyNumTimes: return os << "DidntFailExactlyNumTimes";
        case TestCaseFailureReason::FailedExactlyNumTimes:    return os << "FailedExactlyNumTimes";
        case TestCaseFailureReason::CouldHaveFailedAndDid:    return os << "CouldHaveFailedAndDid";
    }
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const CurrentTestCaseStats &stats) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("CurrentTestCaseStats", [&] -> void {
            formatter.field("numAssertsCurrentTest", stats.numAssertsCurrentTest);
            formatter.field("numAssertsFailedCurrentTest", stats.numAssertsFailedCurrentTest);
            formatter.field("seconds", stats.seconds);
            formatter.field("failure_flags", stats.failure_flags);
            formatter.field("testCaseSuccess", stats.testCaseSuccess);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const TestCaseException &exception) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("TestCaseException", [&] -> void {
            formatter.field("error_string", exception.error_string);
            formatter.field("is_crash", exception.is_crash);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const TestRunStats &stats) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("TestRunStats", [&] -> void {
            formatter.field("numTestCases", stats.numTestCases);
            formatter.field("numTestCasesPassingFilters", stats.numTestCasesPassingFilters);
            formatter.field("numTestSuitesPassingFilters", stats.numTestSuitesPassingFilters);
            formatter.field("numTestCasesFailed", stats.numTestCasesFailed);
            formatter.field("numAsserts", stats.numAsserts);
            formatter.field("numAssertsFailed", stats.numAssertsFailed);
        });
    });
}

/** @private */
inline std::ostream &operator<<(std::ostream &os, const QueryData &query) {
    return formatter.with(os, [&] -> void {
        formatter.aggregate("QueryData", [&] -> void {
            formatter.field("run_stats", query.run_stats);
            formatter.field("num_data", query.num_data);
            formatter.field("data", query.data, query.num_data);
        });
    });
}

} // namespace doctest
