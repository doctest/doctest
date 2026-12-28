#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <type_traits>
using namespace utils;

namespace {

/** @brief standard command line arguments */
const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("[TEST_CASE_TEMPLATE] Templated test cases") {

    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-template")
#endif

    TEST_CASE_TEMPLATE("[subprocess] No instantiations" * subprocess::only(), T, ) {
        T::this_is_never_instantiated();
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    TEST_CASE_TEMPLATE("[subprocess] Multiple discrete instantiations" * subprocess::only(), T, int, char, bool) {
        static_assert(
            std::is_same<T, int>::value || std::is_same<T, char>::value || std::is_same<T, bool>::value,
            "unexpected instantiation"
        );

        CHECK(true);
    }

    TEST_CASE_TEMPLATE("[subprocess] Multiple overlapping instantiations" * subprocess::only(), T, int, int, int) {
        static_assert(std::is_same<T, int>::value, "unexpected instantiation");
        CHECK(true);
    }

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[TEST_CASE_TEMPLATE]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [subprocess] Multiple discrete instantiations<int>
                [subprocess] Multiple discrete instantiations<char>
                [subprocess] Multiple discrete instantiations<bool>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 6
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<char>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<bool>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 6 | 6 passed | 0 failed |
                [doctest] assertions: 6 | 6 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[SCENARIO_TEMPLATE] Templated test cases") {

    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-template")
#endif

    SCENARIO_TEMPLATE("[subprocess] No instantiations" * subprocess::only(), T, ) {
        T::this_is_never_instantiated();
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    SCENARIO_TEMPLATE("[subprocess] Multiple discrete instantiations" * subprocess::only(), T, int, char, bool) {
        static_assert(
            std::is_same<T, int>::value || std::is_same<T, char>::value || std::is_same<T, bool>::value,
            "unexpected instantiation"
        );

        CHECK(true);
    }

    SCENARIO_TEMPLATE("[subprocess] Multiple overlapping instantiations" * subprocess::only(), T, int, int, int) {
        static_assert(std::is_same<T, int>::value, "unexpected instantiation");
        CHECK(true);
    }

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{"--test-suite=*[SCENARIO_TEMPLATE]*", "--test-case=*[subprocess]*"};

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                  Scenario: [subprocess] Multiple discrete instantiations<int>
                  Scenario: [subprocess] Multiple discrete instantiations<char>
                  Scenario: [subprocess] Multiple discrete instantiations<bool>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 6
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<char>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<bool>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 6 | 6 passed | 0 failed |
                [doctest] assertions: 6 | 6 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases") {

    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-member-function")
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-template")
#endif

    TEST_CASE_TEMPLATE_DEFINE("[subprocess] No instantiations" * subprocess::only(), T, tc1) {
        T::this_is_never_instantiated();
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    TEST_CASE_TEMPLATE_DEFINE("[subprocess] Multiple discrete instantiations" * subprocess::only(), T, tc2) {
        static_assert(
            std::is_same<T, int>::value || std::is_same<T, char>::value || std::is_same<T, bool>::value,
            "unexpected instantiation"
        );
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_INVOKE(tc2, int, char, bool);

    TEST_CASE_TEMPLATE_DEFINE("[subprocess] Multiple overlapping instantiations" * subprocess::only(), T, tc3) {
        static_assert(std::is_same<T, int>::value, "unexpected instantiation");
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_INVOKE(tc3, int, int, int);

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{
            "--test-suite=*[TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE]*", "--test-case=*[subprocess]*"
        };

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [subprocess] Multiple discrete instantiations<int>
                [subprocess] Multiple discrete instantiations<char>
                [subprocess] Multiple discrete instantiations<bool>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 6
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<char>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<bool>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 6 | 6 passed | 0 failed |
                [doctest] assertions: 6 | 6 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases") {

    TEST_CASE_TEMPLATE_DEFINE("[subprocess] Multiple discrete instantiations" * subprocess::only(), T, tc2) {
        static_assert(
            std::is_same<T, int>::value || std::is_same<T, char>::value || std::is_same<T, bool>::value,
            "unexpected instantiation"
        );
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_APPLY(tc2, std::tuple<int, char, bool>);

    TEST_CASE_TEMPLATE_DEFINE("[subprocess] Multiple overlapping instantiations" * subprocess::only(), T, tc3) {
        static_assert(std::is_same<T, int>::value, "unexpected instantiation");
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_APPLY(tc3, std::tuple<int, int, int>);

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{
            "--test-suite=*[TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY]*", "--test-case=*[subprocess]*"
        };

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                [subprocess] Multiple discrete instantiations<int>
                [subprocess] Multiple discrete instantiations<char>
                [subprocess] Multiple discrete instantiations<bool>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                [subprocess] Multiple overlapping instantiations<int>
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 6
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<char>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple discrete instantiations<bool>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [TEST_CASE_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_APPLY] Templated test cases
                TEST CASE:  [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 6 | 6 passed | 0 failed |
                [doctest] assertions: 6 | 6 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}

TEST_SUITE("[SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases") {

    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-member-function")
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-template")
#endif

    SCENARIO_TEMPLATE_DEFINE("[subprocess] No instantiations" * subprocess::only(), T, tc1) {
        T::this_is_never_instantiated();
    }

    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    SCENARIO_TEMPLATE_DEFINE("[subprocess] Multiple discrete instantiations" * subprocess::only(), T, tc2) {
        static_assert(
            std::is_same<T, int>::value || std::is_same<T, char>::value || std::is_same<T, bool>::value,
            "unexpected instantiation"
        );
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_INVOKE(tc2, int, char, bool);

    SCENARIO_TEMPLATE_DEFINE("[subprocess] Multiple overlapping instantiations" * subprocess::only(), T, tc3) {
        static_assert(std::is_same<T, int>::value, "unexpected instantiation");
        CHECK(true);
    }
    TEST_CASE_TEMPLATE_INVOKE(tc3, int, int, int);

    TEST_CASE("Test cases behave as expected") {
        auto exe = executable::current();
        auto focus = arg_list{
            "--test-suite=*[SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE]*", "--test-case=*[subprocess]*"
        };

        SUBCASE("Enumerating test cases") {
            auto result = exe.run(args + focus + arg_list{"--list-test-cases"});

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                [doctest] listing all test case names
                ===============================================================================
                  Scenario: [subprocess] Multiple discrete instantiations<int>
                  Scenario: [subprocess] Multiple discrete instantiations<char>
                  Scenario: [subprocess] Multiple discrete instantiations<bool>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                  Scenario: [subprocess] Multiple overlapping instantiations<int>
                ===============================================================================
                [doctest] unskipped test cases passing the current filters: 6
            )"));
        }

        SUBCASE("Executing test cases") {
            auto reporter = reporters::console::verbose;
            auto result = exe.run(args + reporter.args + focus);

            CHECK(result.exit_code == 0);
            CHECK(result.err == "");
            CHECK(result.out == text::dedent(R"(
                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<char>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple discrete instantiations<bool>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                test.test-cases.templates.cpp:0:
                TEST SUITE: [SCENARIO_TEMPLATE_DEFINE][TEST_CASE_TEMPLATE_INVOKE] Templated test cases
                  Scenario: [subprocess] Multiple overlapping instantiations<int>

                test.test-cases.templates.cpp:0: SUCCESS: CHECK( true ) is correct!
                  values: CHECK( true )

                ===============================================================================
                [doctest] test cases: 6 | 6 passed | 0 failed |
                [doctest] assertions: 6 | 6 passed | 0 failed |
                [doctest] Status: SUCCESS!
            )"));
        }
    }
}
