#define DOCTEST_CONFIG_OPTIONS_PREFIX "ns-"
#define DOCTEST_CONFIG_NO_UNPREFIXED_OPTIONS /* Included to clarify the output */
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/executable.h>
#include <utils/text.h>
using namespace utils;

namespace {

/** @brief standard command line arguments */
static const auto args = arg_list{
    "--ns-no-version",
    "--ns-no-intro",
};

} // namespace

TEST_CASE("Library help only displays prefixed options") {
    auto exe = executable::current();
    auto result = exe.run(args + arg_list{"--ns-help"});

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

         -ns-?,   --ns-help, -ns-h                      prints this message
         -ns-v,   --ns-version                          prints the version
         -ns-c,   --ns-count                            prints the number of matching tests
         -ns-ltc, --ns-list-test-cases                  lists all matching tests by name
         -ns-lts, --ns-list-test-suites                 lists all matching test suites
         -ns-lr,  --ns-list-reporters                   lists all registered reporters

        [doctest] The available <int>/<string> options/filters are:

         -ns-tc,  --ns-test-case=<filters>              filters     tests by their name
         -ns-tce, --ns-test-case-exclude=<filters>      filters OUT tests by their name
         -ns-sf,  --ns-source-file=<filters>            filters     tests by their file
         -ns-sfe, --ns-source-file-exclude=<filters>    filters OUT tests by their file
         -ns-ts,  --ns-test-suite=<filters>             filters     tests by their test suite
         -ns-tse, --ns-test-suite-exclude=<filters>     filters OUT tests by their test suite
         -ns-sc,  --ns-subcase=<filters>                filters     subcases by their name
         -ns-sce, --ns-subcase-exclude=<filters>        filters OUT subcases by their name
         -ns-r,   --ns-reporters=<filters>              reporters to use (console is default)
         -ns-o,   --ns-out=<string>                     output filename
         -ns-ob,  --ns-order-by=<string>                how the tests should be ordered
                                                        <string> - [file/suite/name/rand/none]
         -ns-rs,  --ns-rand-seed=<int>                  seed for random ordering
         -ns-f,   --ns-first=<int>                      the first test passing the filters to
                                                        execute - for range-based execution
         -ns-l,   --ns-last=<int>                       the last test passing the filters to
                                                        execute - for range-based execution
         -ns-aa,  --ns-abort-after=<int>                stop after <int> failed assertions
         -ns-scfl,--ns-subcase-filter-levels=<int>      apply filters for the first <int> levels

        [doctest] Bool options - can be used like flags and true is assumed. Available:

         -ns-s,   --ns-success=<bool>                   include successful assertions in output
         -ns-cs,  --ns-case-sensitive=<bool>            filters being treated as case sensitive
         -ns-e,   --ns-exit=<bool>                      exits after the tests finish
         -ns-d,   --ns-duration=<bool>                  prints the time duration of each test
         -ns-m,   --ns-minimal=<bool>                   minimal console output (only failures)
         -ns-q,   --ns-quiet=<bool>                     no console output
         -ns-nt,  --ns-no-throw=<bool>                  skips exceptions-related assert checks
         -ns-ne,  --ns-no-exitcode=<bool>               returns (or exits) always with success
         -ns-nr,  --ns-no-run=<bool>                    skips all runtime doctest operations
         -ns-ni,  --ns-no-intro=<bool>                  omit the framework intro in the output
         -ns-nv,  --ns-no-version=<bool>                omit the framework version in the output
         -ns-nc,  --ns-no-colors=<bool>                 disables colors in output
         -ns-fc,  --ns-force-colors=<bool>              use colors even when not in a tty
         -ns-nb,  --ns-no-breaks=<bool>                 disables breakpoints in debuggers
         -ns-ns,  --ns-no-skip=<bool>                   don't skip test cases marked as skip
         -ns-gfl, --ns-gnu-file-line=<bool>             :n: vs (n): for line numbers in output
         -ns-npf, --ns-no-path-filenames=<bool>         only filenames and no paths in output
         -ns-sfp, --ns-strip-file-prefixes=<p1:p2>      whenever file paths start with this prefix, remove it from the output
         -ns-nln, --ns-no-line-numbers=<bool>           0 instead of real line numbers in output

        [doctest] for more information visit the project documentation

    )"));
}
