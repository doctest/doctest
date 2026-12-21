#include <doctest/doctest.h>
#include <doctest/parts/private/context_state.h>
#include <memory>
#include <sstream>

namespace {

/** @return a @ref doctest::ContextOptions stored within a @ref doctest::Context object */
static inline const doctest::detail::ContextState &context_options(doctest::Context &ctx) {
    // doctest::Context contains a private pointer to the doctest::ContextState
    // that it parses; we can't access it due to modifiers,
    // but we can just pun and pray :)
    return **reinterpret_cast<const doctest::detail::ContextState **>(&ctx);
}

} // namespace

/** @private Forward-declarations of internal comparators */
namespace doctest {
namespace detail {
extern bool fileOrderComparator(const TestCase *, const TestCase *);
extern bool nameOrderComparator(const TestCase *, const TestCase *);
extern bool suiteOrderComparator(const TestCase *, const TestCase *);
} // namespace detail
} // namespace doctest

TEST_SUITE("Context construction") {
    TEST_CASE("Constructor with empty argc/argv does not set the binary name or arguments") {
        auto args = std::vector<const char *>{};
        doctest::Context ctx{static_cast<int>(args.size()), args.data()};
        auto &opts = context_options(ctx);

        CHECK(opts.binary_name == "");
        CHECK(opts.duration == false);
        CHECK(opts.exit == false);
    }

    TEST_CASE("Constructor with singleton argc/argv sets the binary name but no arguments") {
        auto args = std::vector<const char *>{"binary-name"};
        doctest::Context ctx{static_cast<int>(args.size()), args.data()};
        auto &opts = context_options(ctx);

        CHECK(opts.binary_name == "binary-name");
        CHECK(opts.duration == false);
        CHECK(opts.exit == false);
    }

    TEST_CASE("Constructor with multi-valued argc/argv sets the binary name and parses arguments") {
        auto args = std::vector<const char *>{"binary-name", "--duration", "--exit"};
        doctest::Context ctx{static_cast<int>(args.size()), args.data()};
        auto &opts = context_options(ctx);

        CHECK(opts.binary_name == "binary-name");
        CHECK(opts.duration == true);
        CHECK(opts.exit == true);
    }
}

TEST_SUITE("Command-line arguments can be applied post-construction") {
    TEST_CASE("Applying a collection of arguments including the binary name") {
        doctest::Context ctx{};
        auto args = std::vector<const char *>{"binary-name", "--duration", "--exit"};
        auto &opts = context_options(ctx);

        ctx.applyCommandLine(static_cast<int>(args.size()), args.data());
        CHECK(opts.binary_name == "binary-name");
        CHECK(opts.duration == true);
        CHECK(opts.exit == true);
    }

    TEST_CASE("Applying a single filter") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        CHECK(opts.filters[0] == std::vector<doctest::String>{});

        ctx.addFilter("source-file", "example.cpp");
        CHECK(opts.filters[0] == std::vector<doctest::String>{"example.cpp"});
    }

    TEST_CASE("Applying multiple filters") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        CHECK(opts.filters[0] == std::vector<doctest::String>{});

        ctx.addFilter("source-file", "foo.cpp");
        ctx.addFilter("source-file", "bar.cpp");
        ctx.addFilter("source-file", "baz.cpp");
        CHECK(opts.filters[0] == std::vector<doctest::String>{"foo.cpp", "bar.cpp", "baz.cpp"});
    }

    TEST_CASE("Clearing previously applied filters") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        ctx.addFilter("source-file", "foo.cpp");
        ctx.addFilter("source-file", "bar.cpp");
        ctx.addFilter("source-file", "baz.cpp");
        CHECK(opts.filters[0] == std::vector<doctest::String>{"foo.cpp", "bar.cpp", "baz.cpp"});

        ctx.clearFilters();
        CHECK(opts.filters[0] == std::vector<doctest::String>{});
    }

    TEST_CASE("Applying a boolean-valued flag") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        CHECK(opts.quiet == false);

        ctx.setOption("quiet", true);
        CHECK(opts.quiet == true);
    }

    TEST_CASE("Applying an integer-valued flag") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        CHECK(opts.abort_after == 0);

        ctx.setOption("abort-after", 42);
        CHECK(opts.abort_after == 42);
    }

    TEST_CASE("Applying a string-valued flag") {
        doctest::Context ctx{};
        auto &opts = context_options(ctx);
        CHECK(opts.out == "");

        ctx.setOption("out", "output.txt");
        CHECK(opts.out == "output.txt");
    }
}

TEST_CASE("Output stream can be overridden") {
    doctest::Context ctx{};
    auto &opts = context_options(ctx);
    CHECK(opts.cout == nullptr);

    auto oss = std::stringstream{};
    ctx.setCout(&oss);
    CHECK(opts.cout == &oss);
}

TEST_SUITE("Test ordering comparators") {
    using doctest::detail::fileOrderComparator;
    using doctest::detail::nameOrderComparator;
    using doctest::detail::suiteOrderComparator;
    using doctest::detail::TestCase;
    using doctest::detail::TestSuite;

    /** @private Parametrized test case */
    struct test_case {
        /** @brief Left-size of the comparison */
        std::shared_ptr<TestCase> lhs;

        /** @brief Right-size of the comparison */
        std::shared_ptr<TestCase> rhs;

        /** @brief Result of the comparison */
        bool result;
    };

    /** @return a phony test case consisting of only a name, suite, and location */
    static std::shared_ptr<TestCase> phony(
        const char *name, const char *suite, const char *file, unsigned line, int template_id
    ) {
        static const auto test_suite = TestSuite();
        auto *base = new TestCase([] {}, "", 0u, test_suite);
        base->m_name = name;
        base->m_test_suite = suite;
        base->m_file = file;
        base->m_line = line;
        base->m_template_id = template_id;
        return std::shared_ptr<TestCase>(base);
    }

    /** @return a phony test case consisting of only a name, suite, and location */
    static std::shared_ptr<TestCase> phony(const char *name, const char *suite, const char *file, unsigned line) {
        return phony(name, suite, file, line, -1);
    }

    /** @return a phony test case consisting of only a name and suite */
    static std::shared_ptr<TestCase> phony(const char *name, const char *suite) {
        return phony(name, suite, "", 0, -1);
    }

    /** @return a phony test case consisting of only a name */
    static std::shared_ptr<TestCase> phony(const char *name) {
        return phony(name, "", "", 0, -1);
    }

    TEST_CASE("Name-order comparator") {
        auto test = GENERATE(
            // If the test-case names are distinct, we sort by those
            test_case{phony("test-case #1"), phony("test-case #1"), false},
            test_case{phony("test-case #1"), phony("test-case #2"), true},

            // If the test-case names are the same, we sort by suite
            test_case{phony("test case #1", "test suite #1"), phony("test case #1", "test suite #1"), false},
            test_case{phony("test case #1", "test suite #1"), phony("test case #2", "test suite #1"), true},
            test_case{phony("test case #1", "test suite #2"), phony("test case #1", "test suite #1"), false}
        );

        auto result = nameOrderComparator(test.lhs.get(), test.rhs.get());
        CHECK(result == test.result);
    }

    TEST_CASE("Suite-order comparator") {
        auto test = GENERATE(
            // If the test-suite names are distinct, we sort by those
            test_case{phony("", "test suite #1"), phony("", "test suite #1"), false},
            test_case{phony("", "test suite #1"), phony("", "test suite #2"), true},
            test_case{phony("", "test suite #2"), phony("", "test suite #1"), false},

            // If the test-suite names are the same, we sort by file
            test_case{phony("", "test suite #1", "foo.cpp", 0), phony("", "test suite #1", "foo.cpp", 0), false},
            test_case{phony("", "test suite #1", "bar.cpp", 0), phony("", "test suite #1", "foo.cpp", 0), true},
            test_case{phony("", "test suite #2", "foo.cpp", 0), phony("", "test suite #1", "bar.cpp", 0), false}
        );

        auto result = suiteOrderComparator(test.lhs.get(), test.rhs.get());
        CHECK(result == test.result);
    }

    TEST_CASE("File-order comparator") {
        auto test = GENERATE(
            // If filenames are distinct, we sort by those
            test_case{phony("", "", "foo.cpp", 0), phony("", "", "bar.cpp", 0), false},
            test_case{phony("", "", "bar.cpp", 0), phony("", "", "foo.cpp", 0), true},

            // If the filename is the same, we then compare by line number
            test_case{phony("", "", "example.cpp", 123), phony("", "", "example.cpp", 123), false},
            test_case{phony("", "", "example.cpp", 123), phony("", "", "example.cpp", 124), true},
            test_case{phony("", "", "example.cpp", 124), phony("", "", "example.cpp", 123), false},

            // If the filename/line numbers are the same, we sort by template-id
            test_case{phony("", "", "example.cpp", 123, 1), phony("", "", "example.cpp", 123, 1), false},
            test_case{phony("", "", "example.cpp", 123, 1), phony("", "", "example.cpp", 123, 2), true},
            test_case{phony("", "", "example.cpp", 123, 2), phony("", "", "example.cpp", 123, 1), false}
        );

        auto result = fileOrderComparator(test.lhs.get(), test.rhs.get());
        CHECK(result == test.result);
    }
}
