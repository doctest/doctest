#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/timer.h>
#include <chrono>
using namespace utils;

/** @private Wrapper around TEST_CASE which auto-instantiates it with a passing and failing subcase */
#define AUTO_TEST_CASE(...)                                                                                            \
    TEST_CASE(__VA_ARGS__) {                                                                                           \
        auto passes = GENERATE(true, false);                                                                           \
        CHECK(passes);                                                                                                 \
    }

using doctest::description;
TEST_SUITE("[subprocess][description]" * subprocess::only() * description("Test suite description")) {
    AUTO_TEST_CASE("Undecorated test case");
    AUTO_TEST_CASE("Decorated test case" * description("Test case description"));
}

using doctest::skip;
TEST_SUITE("[subprocess][skip]" * subprocess::only()) {
    AUTO_TEST_CASE("Skipped test case" * skip(true));
}

using doctest::no_output;
TEST_SUITE("[subprocess][no_output]" * subprocess::only()) {
    AUTO_TEST_CASE("Test case with output" * no_output(false));
    AUTO_TEST_CASE("Test case without output" * no_output(true));
}

using doctest::timeout;
TEST_SUITE("[subprocess][timeout]" * subprocess::only()) {
    using namespace std::chrono;

    TEST_CASE("Test case without a timeout") {
        timer::advance_by(hours(5));
    }

    TEST_CASE("Test case completing within its timeout" * timeout(0.5)) {
        timer::advance_by(milliseconds(500));
    }

    TEST_CASE("Test case exceeding its timeout" * timeout(0.5)) {
        timer::advance_by(milliseconds(501));
    }
}

using doctest::may_fail;
TEST_SUITE("[subprocess][may_fail]" * subprocess::only()) {
    AUTO_TEST_CASE("Test case which must succeed" * may_fail(false));
    AUTO_TEST_CASE("Test case which may fail" * may_fail(true));
}

using doctest::should_fail;
TEST_SUITE("[subprocess][should_fail]" * subprocess::only()) {
    AUTO_TEST_CASE("Test case which must succeed" * should_fail(false));
    AUTO_TEST_CASE("Test case which should fail" * should_fail(true));
}

using doctest::expected_failures;
TEST_SUITE("[subprocess][expected_failures]" * subprocess::only()) {
    AUTO_TEST_CASE("Test case which must succeed" * expected_failures(0));
    AUTO_TEST_CASE("Test case which have 1 failure" * expected_failures(1));
    AUTO_TEST_CASE("Test case which have 2 failure" * expected_failures(2));
}
