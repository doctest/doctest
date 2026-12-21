#include <doctest/doctest.h>
#include <utils/subprocess.h>
using namespace utils;

TEST_SUITE("[query] Test suite #1" * subprocess::only()) {
    TEST_CASE("[query] Test case #1.1" * subprocess::only()) { }
    TEST_CASE("[query] Test case #1.2" * subprocess::only()) { }
    TEST_CASE("[query] Test case #1.3" * subprocess::only()) { }
}

TEST_SUITE("[query] Test suite #2" * subprocess::only()) {
    TEST_CASE("[query] Test case #2.1" * subprocess::only()) { }
    TEST_CASE("[query] Test case #2.2" * subprocess::only()) { }
    TEST_CASE("[query] Test case #2.3" * subprocess::only()) { }
}
