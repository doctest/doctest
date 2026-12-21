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
static const auto args = arg_list{
    "--no-version",
    "--no-intro",
    "--no-path-filenames",
    "--no-line-numbers",
    "--no-skipped-summary",
};

} // namespace

TEST_SUITE("[SUBCASE] Subcases") {

    TEST_CASE("[subprocess] External siblings" * subprocess::only()) {
        SUBCASE("Subcase 1") {
            MESSAGE("#1");
        }

        SUBCASE("Subcase 2") {
            MESSAGE("#2");
        }

        SUBCASE("Subcase 3") {
            MESSAGE("#3");
        }
    }

    TEST_CASE("[subprocess] Internal siblings" * subprocess::only()) {
        SUBCASE("Subcase 1") {
            SUBCASE("Subcase 1.1") {
                MESSAGE("#1.1");
            }

            SUBCASE("Subcase 1.2") {
                MESSAGE("#1.2");
            }
        }

        SUBCASE("Subcase 2") {
            SUBCASE("Subcase 2.1") {
                MESSAGE("#2.1");
            }

            SUBCASE("Subcase 2.2") {
                MESSAGE("#2.2");
            }
        }
    }

    TEST_CASE("Subcases behave as expected") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[SUBCASE]*", "--test-case=*[subprocess]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] External siblings
              Subcase 1

            test.subcases.cpp:0: MESSAGE: #1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] External siblings
              Subcase 2

            test.subcases.cpp:0: MESSAGE: #2

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] External siblings
              Subcase 3

            test.subcases.cpp:0: MESSAGE: #3

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] Internal siblings
              Subcase 1
              Subcase 1.1

            test.subcases.cpp:0: MESSAGE: #1.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] Internal siblings
              Subcase 1
              Subcase 1.2

            test.subcases.cpp:0: MESSAGE: #1.2

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] Internal siblings
              Subcase 2
              Subcase 2.1

            test.subcases.cpp:0: MESSAGE: #2.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [SUBCASE] Subcases
            TEST CASE:  [subprocess] Internal siblings
              Subcase 2
              Subcase 2.2

            test.subcases.cpp:0: MESSAGE: #2.2

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("[GIVEN][WHEN][THEN] Subcases") {

    TEST_CASE("[subprocess] Linear" * subprocess::only()) {
        GIVEN("1") {
            WHEN("1.1") {
                THEN("1.1.1") {
                    MESSAGE("1.1.1");
                }
            }
        }
    }

    TEST_CASE("[subprocess] Internal siblings" * subprocess::only()) {
        GIVEN("1") {
            WHEN("1.1") {
                THEN("1.1.1") {
                    MESSAGE("1.1.1");
                }

                THEN("1.1.2") {
                    MESSAGE("1.1.2");
                }
            }

            WHEN("1.2") {
                THEN("1.2.1") {
                    MESSAGE("1.2.1");
                }

                THEN("1.2.2") {
                    MESSAGE("1.2.2");
                }
            }
        }
    }

    TEST_CASE("[subprocess] External siblings" * subprocess::only()) {
        GIVEN("1") {
            WHEN("1.1") {
                THEN("1.1.1") {
                    MESSAGE("1.1.1");
                }
            }
        }

        GIVEN("2") {
            WHEN("2.1") {
                THEN("2.1.1") {
                    MESSAGE("2.1.1");
                }
            }
        }
    }

    TEST_CASE("Subcases behave as expected") {
        auto exe = executable::current();
        auto reporter = reporters::console::verbose;
        auto focus = arg_list{"--test-suite=*[GIVEN][WHEN][THEN]*", "--test-case=*[subprocess]*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] Linear
                 Given: 1
                  When: 1.1
                  Then: 1.1.1

            test.subcases.cpp:0: MESSAGE: 1.1.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] Internal siblings
                 Given: 1
                  When: 1.1
                  Then: 1.1.1

            test.subcases.cpp:0: MESSAGE: 1.1.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] Internal siblings
                 Given: 1
                  When: 1.1
                  Then: 1.1.2

            test.subcases.cpp:0: MESSAGE: 1.1.2

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] Internal siblings
                 Given: 1
                  When: 1.2
                  Then: 1.2.1

            test.subcases.cpp:0: MESSAGE: 1.2.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] Internal siblings
                 Given: 1
                  When: 1.2
                  Then: 1.2.2

            test.subcases.cpp:0: MESSAGE: 1.2.2

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] External siblings
                 Given: 1
                  When: 1.1
                  Then: 1.1.1

            test.subcases.cpp:0: MESSAGE: 1.1.1

            ===============================================================================
            test.subcases.cpp:0:
            TEST SUITE: [GIVEN][WHEN][THEN] Subcases
            TEST CASE:  [subprocess] External siblings
                 Given: 2
                  When: 2.1
                  Then: 2.1.1

            test.subcases.cpp:0: MESSAGE: 2.1.1

            ===============================================================================
            [doctest] test cases: 3 | 3 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}
