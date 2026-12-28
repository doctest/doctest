#include <doctest/doctest.h>
#include <doctest/parts/private/context_state.h>

#include <array>
#include <initializer_list>
#include <iostream>
#include <string>
#include <vector>

DOCTEST_GCC_SUPPRESS_WARNING_PUSH
#if (DOCTEST_GCC >= DOCTEST_COMPILER(5, 0, 0)) && (DOCTEST_GCC < DOCTEST_COMPILER(6, 0, 0))
DOCTEST_GCC_SUPPRESS_WARNING("-Wstrict-overflow")
#endif

namespace {

template <typename T>
struct arg {
    /** @brief Input string */
    std::string in;

    /** @brief Output value */
    T out;
};

/** @brief POD version of @ref doctest::detail::ContextState */
struct options : doctest::ContextOptions {
    /** @see doctest::detail::ContextState::filters */
    std::array<std::vector<doctest::String>, 9u> filters;
};

/** @return a @ref options object containing the parsed results */
inline options parse(std::initializer_list<std::string> args) {
    // doctest::Context contains a private pointer to the doctest::ContextState
    // that it parses; we can't access it due to modifiers,
    // but we can just pun and pray :)
    auto tmp = std::vector<const char *>{};
    for (const auto &arg: args) {
        tmp.push_back(arg.c_str());
    }

    doctest::Context ctx(static_cast<int>(tmp.size()), tmp.data());
    auto &state = **reinterpret_cast<const doctest::detail::ContextState **>(&ctx); // NOLINT
    auto result = options{};

    // Bulk copy all the ContextOptions members
    static_cast<doctest::ContextOptions &>(result) = static_cast<doctest::ContextOptions>(state); // NOLINT
    // ...then the ContextState filters
    std::copy(state.filters.begin(), state.filters.end(), result.filters.begin());

    return result;
}

/** @return the concatenation of all input strings */
inline std::string concat(std::initializer_list<std::string> strings) {
    auto result = std::string{};
    for (const auto &string: strings) {
        result += string;
    }

    return result;
}

} // namespace

TEST_CASE("-h / -? / --help") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.help == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("h", "?", "help");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.help == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-v / --version") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.version == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("v", "version");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.version == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-c / --count") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.count == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("c", "count");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.count == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-ltc / --list-test-cases") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.list_test_cases == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ltc", "list-test-cases");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.list_test_cases == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-lts / --list-test-suites") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.list_test_suites == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("lts", "list-test-suites");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.list_test_suites == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-lr / --list-reporters") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.list_reporters == false);
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("lr", "list-reporters");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto opts = parse({flag});
        CHECK(opts.list_reporters == true);
        CHECK(opts.exit == true);
    }
}

TEST_CASE("-tc / --test-case=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 4u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("tc", "test-case");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"test case", {"test case"}},
            arg{"test case 1,test case 2", {"test case 1", "test case 2"}},
            arg{"test case 1\\, test case 2", {"test case 1, test case 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-tce / --test-case-exclude=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 5u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("tce", "test-case-exclude");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"test case", {"test case"}},
            arg{"test case 1,test case 2", {"test case 1", "test case 2"}},
            arg{"test case 1\\, test case 2", {"test case 1, test case 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-sf / --source-file=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 0u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("sf", "source-file");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}}, arg{"x.c", {"x.c"}}, arg{"x.c,y.c,z.c", {"x.c", "y.c", "z.c"}}, arg{"x.c\\,y.c", {"x.c,y.c"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-sfe / --source-file-exclude=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 1u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("sfe", "source-file-exclude");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}}, arg{"x.c", {"x.c"}}, arg{"x.c,y.c,z.c", {"x.c", "y.c", "z.c"}}, arg{"x.c\\,y.c", {"x.c,y.c"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-ts / --test-suite=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 2u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ts", "test-suite");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"test suite", {"test suite"}},
            arg{"test suite 1,test suite 2", {"test suite 1", "test suite 2"}},
            arg{"test suite 1\\, test suite 2", {"test suite 1, test suite 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-tse / --test-suite-exclude=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 3u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("tse", "test-suite-exclude");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"test suite", {"test suite"}},
            arg{"test suite 1,test suite 2", {"test suite 1", "test suite 2"}},
            arg{"test suite 1\\, test suite 2", {"test suite 1, test suite 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-sc / --subcase=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 6u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("sc", "subcase");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"subcase", {"subcase"}},
            arg{"subcase 1,subcase 2", {"subcase 1", "subcase 2"}},
            arg{"subcase 1\\, subcase 2", {"subcase 1, subcase 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-sce / --subcase-exclude=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 7u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("sce", "subcase-exclude");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"subcase", {"subcase"}},
            arg{"subcase 1,subcase 2", {"subcase 1", "subcase 2"}},
            arg{"subcase 1\\, subcase 2", {"subcase 1, subcase 2"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-r / --reporters=<filters>") {
    using arg = ::arg<std::vector<doctest::String>>;
    const auto index = 8u;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.filters[index] == std::vector<doctest::String>{});
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("r", "reporters");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{"", {}},
            arg{"console", {"console"}},
            arg{"console,junit,xml", {"console", "junit", "xml"}},
            arg{"x\\,y\\,z", {"x,y,z"}}
        );

        auto opts = parse({concat({flag, "=", value.in})});
        CHECK(opts.filters[index] == value.out);
    }
}

TEST_CASE("-o / --out=<string>") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.out == "");
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("o", "out");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE("", "example.txt", "/dev/null", "C:\\path\\to\\file");
        auto opts = parse({concat({flag, "=", value})});
        CHECK(opts.out == value);
    }
}

TEST_CASE("-ob / --order-by=<string>") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.order_by == "file");
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ob", "order-by");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE("file", "suite", "name", "rand", "none", "unknown");
        auto opts = parse({concat({flag, "=", value})});
        CHECK(opts.order_by == value);
    }
}

TEST_CASE("-rs / --rand-seed=<int>") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.rand_seed == 0);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("rs", "rand-seed");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(0, 42, std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        auto opts = parse({concat({flag, "=", std::to_string(value)})});
        CHECK(opts.rand_seed == value);
    }
}

TEST_CASE("-f / --first=<int>") {
    using limits = std::numeric_limits<unsigned int>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.first == 0);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("f", "first");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(0, 1, 42, limits::max());
        auto opts = parse({concat({flag, "=", std::to_string(value)})});
        CHECK(opts.first == value);
    }
}

TEST_CASE("-l / --last=<int>") {
    using limits = std::numeric_limits<unsigned int>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.last == limits::max());
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("l", "last");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        // BUG: If we parse an integer value as 0,
        //      we assume that it failed, and revert to the default,
        //      which in this case is UINT32_MAX
        auto in = GENERATE(0u, 1u, 42u, limits::max());
        auto out = (in == 0) ? limits::max() : in;
        auto opts = parse({concat({flag, "=", std::to_string(in)})});
        CHECK(opts.last == out);
    }
}

TEST_CASE("-aa / --abort-after=<int>") {
    using limits = std::numeric_limits<int>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.abort_after == 0);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("aa", "abort-after");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(0, 1, 42, limits::min(), limits::max());
        auto opts = parse({concat({flag, "=", std::to_string(value)})});
        CHECK(opts.abort_after == value);
    }
}

TEST_CASE("-scfl / --subcase-filter-levels=<int>") {
    using limits = std::numeric_limits<int>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.subcase_filter_levels == limits::max());
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("scfl", "subcase-filter-levels");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        // BUG: If we parse an integer value as 0,
        //      we assume that it failed, and revert to the default,
        //      which in this case is INT32_MAX
        auto in = GENERATE(0, 1, 42, limits::min(), limits::max());
        auto out = (in == 0) ? limits::max() : in;
        auto opts = parse({concat({flag, "=", std::to_string(in)})});
        CHECK(opts.subcase_filter_levels == out);
    }
}

TEST_CASE("-s / --success=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.success == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("s", "success");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.success == value.out);
    }
}

TEST_CASE("-cs / --case-sensitive=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.case_sensitive == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("cs", "case-sensitive");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.case_sensitive == value.out);
    }
}

TEST_CASE("-e / --exit=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.exit == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("e", "exit");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.exit == value.out);
    }
}

TEST_CASE("-d / --duration=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.duration == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("d", "duration");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.duration == value.out);
    }
}

TEST_CASE("-m / --minimal=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.minimal == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("m", "minimal");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.minimal == value.out);
    }
}

TEST_CASE("-q / --quiet=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.quiet == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("q", "quiet");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.quiet == value.out);
    }
}

TEST_CASE("-nt / --no-throw=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_throw == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nt", "no-throw");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_throw == value.out);
    }
}

TEST_CASE("-ne / --no-exitcode=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_exitcode == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ne", "no-exitcode");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_exitcode == value.out);
    }
}

TEST_CASE("-nr / --no-run=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_run == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nr", "no-run");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_run == value.out);
    }
}

TEST_CASE("-ni / --no-intro=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_intro == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ni", "no-intro");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_intro == value.out);
    }
}

TEST_CASE("-nv / --no-version=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_version == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nv", "no-version");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_version == value.out);
    }
}

TEST_CASE("-nc / --no-colors=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_colors == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nc", "no-colors");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_colors == value.out);
    }
}

TEST_CASE("-fc / --force-colors=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.force_colors == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("fc", "force-colors");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.force_colors == value.out);
    }
}

TEST_CASE("-nb / --no-breaks=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_breaks == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nb", "no-breaks");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_breaks == value.out);
    }
}

TEST_CASE("-ns / --no-skip=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_skip == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ns", "no-skip");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_skip == value.out);
    }
}

TEST_CASE("-gfl / --gnu-file-line=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.gnu_file_line == !bool(DOCTEST_MSVC));
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("gfl", "gnu-file-line");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.gnu_file_line == value.out);
    }
}

TEST_CASE("-npf / --no-path-filenames=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_path_in_filenames == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("npf", "no-path-filenames");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_path_in_filenames == value.out);
    }
}

TEST_CASE("-sfp / --strip-file-prefixes=<p1:p2>") {
    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.strip_file_prefixes == "");
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("sfp", "strip-file-prefixes");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE("", "prefix", "/path/to/dir", "foo:bar:baz");

        auto opts = parse({concat({flag, "=", value})});
        CHECK(opts.strip_file_prefixes == value);
    }
}

TEST_CASE("-nln / --no-line-numbers=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_line_numbers == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nln", "no-line-numbers");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_line_numbers == value.out);
    }
}

TEST_CASE("-ndo / --no-debug-output=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_debug_output == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ndo", "no-debug-output");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_debug_output == value.out);
    }
}

TEST_CASE("-nss / --no-skipped-summary=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_skipped_summary == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("nss", "no-skipped-summary");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_skipped_summary == value.out);
    }
}

TEST_CASE("-ntio / --no-time-in-output=<bool>") {
    using arg = ::arg<bool>;

    SUBCASE("Default value") {
        auto opts = parse({});
        CHECK(opts.no_time_in_output == false);
    }

    SUBCASE("Valid value") {
        auto prefix = GENERATE("-", "--", "-dt-", "--dt-");
        auto name = GENERATE("ntio", "no-time-in-output");
        auto flag = concat({prefix, name});
        CAPTURE(flag);

        auto value = GENERATE(
            arg{flag, true},
            arg{concat({flag, "=", "true"}), true},
            arg{concat({flag, "=", "false"}), false},
            arg{concat({flag, "=", "yes"}), true},
            arg{concat({flag, "=", "no"}), false},
            arg{concat({flag, "=", "on"}), true},
            arg{concat({flag, "=", "off"}), false},
            arg{concat({flag, "=", "1"}), true},
            arg{concat({flag, "=", "0"}), false}
        );

        auto opts = parse({value.in});
        CHECK(opts.no_time_in_output == value.out);
    }
}

DOCTEST_GCC_SUPPRESS_WARNING_POP
