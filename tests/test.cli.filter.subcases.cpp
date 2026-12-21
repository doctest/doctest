#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/reporters.h>
#include <utils/subprocess.h>
#include <utils/text.h>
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

TEST_SUITE("[subprocess] Shallow subcases" * subprocess::only()) {

    TEST_CASE("Test case 1") {
        SUBCASE("Subcase 1.1") {
            CHECK(true);
        }

        SUBCASE("Subcase 1.2") {
            CHECK(true);
        }

        SUBCASE("Subcase 1.3") {
            CHECK(true);
        }
    }

    TEST_CASE("Test case 2") {
        SUBCASE("Subcase 2.1") {
            CHECK(true);
        }

        SUBCASE("Subcase 2.2") {
            CHECK(true);
        }

        SUBCASE("Subcase 2.3") {
            CHECK(true);
        }
    }
}

TEST_SUITE("[subprocess] Nested subcases" * subprocess::only()) {

    TEST_CASE("Test case 1") {
        SUBCASE("Subcase 1.1") {
            SUBCASE("Subcase 1.1.1") {
                SUBCASE("Subcase 1.1.1.1") {
                    CHECK(true);
                }

                SUBCASE("Subcase 1.1.1.2") {
                    CHECK(true);
                }
            }

            SUBCASE("Subcase 1.1.2") {
                SUBCASE("Subcase 1.1.2.1") {
                    CHECK(true);
                }

                SUBCASE("Subcase 1.1.2.2") {
                    CHECK(true);
                }
            }
        }

        SUBCASE("Subcase 1.2") {
            SUBCASE("Subcase 1.2.1") {
                SUBCASE("Subcase 1.2.1.1") {
                    CHECK(true);
                }

                SUBCASE("Subcase 1.2.1.2") {
                    CHECK(true);
                }
            }

            SUBCASE("Subcase 1.2.2") {
                SUBCASE("Subcase 1.2.2.1") {
                    CHECK(true);
                }

                SUBCASE("Subcase 1.2.2.2") {
                    CHECK(true);
                }
            }
        }
    }
}

TEST_SUITE("Subcases can be selected with --subcase / -sc") {
    static const auto shallow = "--test-suite=[subprocess] Shallow subcases";
    static const auto nested = "--test-suite=[subprocess] Nested subcases";

    TEST_CASE("With shallow subcases, and --subcase=Subcase *.2") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{shallow, "--subcase=Subcase *.2"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With shallow subcases, and --subcase=Subcase 1.*,Subcase *.2") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{shallow, "--subcase=Subcase 1.*,Subcase *.2"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.3

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 4 | 4 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With nested subcases, and --subcase=Subcase 1.1.1") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{nested, "--subcase=Subcase 1.1.1"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With nested subcases, and --subcase=Subcase 1.1.2.*") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{nested, "--subcase=Subcase 1.1.2.*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With nested subcases, and --subcase=Subcase 1.1,Subcase 1.1.2,Subcase 1.1.2.*") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{nested, "--subcase=Subcase 1.1,Subcase 1.1.2,Subcase 1.1.2.*"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.1
              Subcase 1.1.2
              Subcase 1.1.2.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.1
              Subcase 1.1.2
              Subcase 1.1.2.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With --subcase=unknown") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{"--subcase=unknown"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            [doctest] test cases: 3 | 3 passed | 0 failed |
            [doctest] assertions: 0 | 0 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("Subcases can be excluded with --subcase-exclude / -sce") {
    static const auto shallow = "--test-suite=[subprocess] Shallow subcases";
    static const auto nested = "--test-suite=[subprocess] Nested subcases";

    TEST_CASE("With shallow subcases, and --subcase-exclude=Subcase *.2") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{shallow, "--subcase-exclude=Subcase *.2"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 1
              Subcase 1.3

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.3

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 4 | 4 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With shallow subcases, and --subcase-exclude=Subcase 1.*,Subcase *.2") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{shallow, "--subcase-exclude=Subcase 1.*,Subcase *.2"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Shallow subcases
            TEST CASE:  Test case 2
              Subcase 2.3

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 2 | 2 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }

    TEST_CASE("With nested subcases, and --subcase-exclude=Subcase 1.1") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{nested, "--subcase-exclude=Subcase 1.1"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.2
              Subcase 1.2.1
              Subcase 1.2.1.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.2
              Subcase 1.2.1
              Subcase 1.2.1.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.2
              Subcase 1.2.2
              Subcase 1.2.2.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.2
              Subcase 1.2.2
              Subcase 1.2.2.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 4 | 4 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}

TEST_SUITE("Subcase filters can be applies to a limited depth with --subcase-filter-levels / -scfl") {
    static const auto nested = "--test-suite=[subprocess] Nested subcases";

    TEST_CASE("With nested subcases, --subcase-filter-levels=2, and --subcase=Subcase 1.1,Subcase 1.1.1") {
        auto exe = executable::current();
        auto reporter = utils::reporters::console::verbose;
        auto focus = arg_list{nested, "--subcase-filter-levels=2", "--subcase=Subcase 1.1,Subcase 1.1.1"};
        auto result = exe.run(args + reporter.args + focus);

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.1
              Subcase 1.1.1
              Subcase 1.1.1.1

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            test.cli.filter.subcases.cpp:0:
            TEST SUITE: [subprocess] Nested subcases
            TEST CASE:  Test case 1
              Subcase 1.1
              Subcase 1.1.1
              Subcase 1.1.1.2

            test.cli.filter.subcases.cpp:0: SUCCESS: CHECK( true ) is correct!
              values: CHECK( true )

            ===============================================================================
            [doctest] test cases: 1 | 1 passed | 0 failed |
            [doctest] assertions: 2 | 2 passed | 0 failed |
            [doctest] Status: SUCCESS!
        )"));
    }
}
