#define DOCTEST_CONFIG_NO_UNPREFIXED_OPTIONS
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--dt-no-version",
    "--dt-no-intro",
};

} // namespace

TEST_CASE("Library help only displays prefixed options") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--dt-help"});

    CHECK(result.exit_code == 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"(
        [doctest]
        [doctest] boolean values: "1/on/yes/true" or "0/off/no/false"
        [doctest] filter  values: "str1,str2,str3" (comma separated strings)
        [doctest]
        [doctest] filters use wildcards for matching strings
        [doctest] something passes a filter if any of the strings in a filter matches
        [doctest]
        [doctest] Query flags - the program quits after them. Available:

         -dt-?,   --dt-help, -dt-h                      prints this message
         -dt-v,   --dt-version                          prints the version
         -dt-c,   --dt-count                            prints the number of matching tests
         -dt-ltc, --dt-list-test-cases                  lists all matching tests by name
         -dt-lts, --dt-list-test-suites                 lists all matching test suites
         -dt-lr,  --dt-list-reporters                   lists all registered reporters

        [doctest] The available <int>/<string> options/filters are:

         -dt-tc,  --dt-test-case=<filters>              filters     tests by their name
         -dt-tce, --dt-test-case-exclude=<filters>      filters OUT tests by their name
         -dt-sf,  --dt-source-file=<filters>            filters     tests by their file
         -dt-sfe, --dt-source-file-exclude=<filters>    filters OUT tests by their file
         -dt-ts,  --dt-test-suite=<filters>             filters     tests by their test suite
         -dt-tse, --dt-test-suite-exclude=<filters>     filters OUT tests by their test suite
         -dt-sc,  --dt-subcase=<filters>                filters     subcases by their name
         -dt-sce, --dt-subcase-exclude=<filters>        filters OUT subcases by their name
         -dt-r,   --dt-reporters=<filters>              reporters to use (console is default)
         -dt-o,   --dt-out=<string>                     output filename
         -dt-ob,  --dt-order-by=<string>                how the tests should be ordered
                                                        <string> - [file/suite/name/rand/none]
         -dt-rs,  --dt-rand-seed=<int>                  seed for random ordering
         -dt-f,   --dt-first=<int>                      the first test passing the filters to
                                                        execute - for range-based execution
         -dt-l,   --dt-last=<int>                       the last test passing the filters to
                                                        execute - for range-based execution
         -dt-aa,  --dt-abort-after=<int>                stop after <int> failed assertions
         -dt-scfl,--dt-subcase-filter-levels=<int>      apply filters for the first <int> levels

        [doctest] Bool options - can be used like flags and true is assumed. Available:

         -dt-s,   --dt-success=<bool>                   include successful assertions in output
         -dt-cs,  --dt-case-sensitive=<bool>            filters being treated as case sensitive
         -dt-e,   --dt-exit=<bool>                      exits after the tests finish
         -dt-d,   --dt-duration=<bool>                  prints the time duration of each test
         -dt-m,   --dt-minimal=<bool>                   minimal console output (only failures)
         -dt-q,   --dt-quiet=<bool>                     no console output
         -dt-nt,  --dt-no-throw=<bool>                  skips exceptions-related assert checks
         -dt-ne,  --dt-no-exitcode=<bool>               returns (or exits) always with success
         -dt-nr,  --dt-no-run=<bool>                    skips all runtime doctest operations
         -dt-ni,  --dt-no-intro=<bool>                  omit the framework intro in the output
         -dt-nv,  --dt-no-version=<bool>                omit the framework version in the output
         -dt-nc,  --dt-no-colors=<bool>                 disables colors in output
         -dt-fc,  --dt-force-colors=<bool>              use colors even when not in a tty
         -dt-nb,  --dt-no-breaks=<bool>                 disables breakpoints in debuggers
         -dt-ns,  --dt-no-skip=<bool>                   don't skip test cases marked as skip
         -dt-gfl, --dt-gnu-file-line=<bool>             :n: vs (n): for line numbers in output
         -dt-npf, --dt-no-path-filenames=<bool>         only filenames and no paths in output
         -dt-sfp, --dt-strip-file-prefixes=<p1:p2>      whenever file paths start with this prefix, remove it from the output
         -dt-nln, --dt-no-line-numbers=<bool>           0 instead of real line numbers in output

        [doctest] for more information visit the project documentation

    )"));
}
