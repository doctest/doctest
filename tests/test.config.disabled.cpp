#define DOCTEST_CONFIG_DISABLE
#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>
#include <cassert>

static auto was_test_run = false;

DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
DOCTEST_CLANG_SUPPRESS_WARNING("-Wunused-template")
#endif

TEST_CASE("Test are not registered when compiled under DOCTEST_CONFIG_DISABLE") {
    was_test_run = true;
}

TEST_CASE_TEMPLATE(
    "Test templates are not instantiated when compiled under DOCTEST_CONFIG_DISABLE", T, int, float, char
) {
    auto value = T{};
    use(value).invalid;
}
DOCTEST_CLANG_SUPPRESS_WARNING_POP

int main(int argc, char **argv) {
    doctest::Context ctx{argc, argv};
    ctx.run();
    assert(was_test_run == false);
    static_cast<void>(was_test_run);

    // Assertions are a no-op
    WARN(false);
    CHECK(false);
    REQUIRE(false);

    // Expressions are not evaluated
    {
        auto was_evaluated = false;
        CHECK(was_evaluated = true);
        assert(was_evaluated == false);
        static_cast<void>(was_evaluated);
    }

    // Exception assertions are similarly not evaluated
    { CHECK_NOTHROW(throw std::runtime_error("boom")); }

    // Public API functions are no-ops
    {
        // doctest::Context
        {
            assert(ctx.run() == 0);
            assert(ctx.shouldExit() == false);

            // These are all void-returning functions,
            // so their lack-of-behaviour is inherently untestable
            // Mostly, we're just interested that they don't assert
            ctx.applyCommandLine(1u, std::vector<const char *>{"--abort-after=123"}.data());
            ctx.addFilter("test-case", "[ignored]");
            ctx.clearFilters();
            ctx.setOption("exit", true);
            ctx.setOption("abort-after", 123);
            ctx.setOption("out", "example.txt");
            ctx.setAsDefaultForAssertsOutOfTestCases();
            ctx.setAssertHandler(nullptr);
            ctx.setCout(nullptr);
        }

        // doctest::getContextOptions
        {
            auto *opts = doctest::getContextOptions();
            assert(opts == nullptr);
            static_cast<void>(opts);
        }

        // doctest::registerExceptionTranslator<T>
        { assert(doctest::registerExceptionTranslator<int>(nullptr) == 0); }

        // doctest::registerReporter
        { assert(doctest::registerReporter("example", 0, nullptr) == 0); }

        // doctest::IReporter
        {
            assert(doctest::IReporter::get_num_active_contexts() == 0);
            assert(doctest::IReporter::get_active_contexts() == nullptr);
            assert(doctest::IReporter::get_num_stringified_contexts() == 0);
            assert(doctest::IReporter::get_stringified_contexts() == nullptr);
        }
    }

    return 0;
}
