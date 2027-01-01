// This "test suite" demonstrates how assertions can be used
// outside of a traditional test case
#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>
#include <utils/executable.h>
#include <utils/subprocess.h>
#include <utils/text.h>
#include <map>
#include <string>
using namespace utils;

namespace {

/** @brief Installable handler for @ref doctest::Context::setAssertHandler */
using handler = void(const doctest::AssertData &);

/** @brief Action to exercise the installed @ref handler */
using action = void(bool);

namespace handlers {

/** @brief Ignore the failure and continue without output */
inline void no_op(const doctest::AssertData &data) {
    static_cast<void>(data);
}

/** @brief Log the failure and continue */
inline void log_and_continue(const doctest::AssertData &data) {
    std::cout << doctest::failureString(data.m_at) << ": " << data.m_decomp.c_str() << std::endl;
}

/** @brief Log the failure and exit the program */
[[noreturn]] inline void log_and_exit(const doctest::AssertData &data) {
    log_and_continue(data);
    std::exit(1); // NOLINT(concurrency-mt-unsafe)
}

/** @brief Available handlers */
// NOLINTNEXTLINE(bugprone-throwing-static-initialization)
const auto table = std::map<std::string, handler *>{
    {"nullptr", nullptr},
    {"no_op", no_op},
    {"log_and_continue", log_and_continue},
    {"log_and_exit", log_and_exit},
};

} // namespace handlers

namespace actions {

/** @brief Trigger a @ref WARN */
inline void warn(bool value) {
    WARN(value);
}

/** @brief Trigger a @ref CHECK */
inline void check(bool value) {
    CHECK(value);
}

/** @brief Trigger a @ref REQUIRE */
inline void require(bool value) {
    REQUIRE(value);
}

/** @brief Available actions */
const auto table = std::map<std::string, action *>{
    {"warn", warn},
    {"check", check},
    {"require", require},
};

} // namespace actions

} // namespace

int main(int argc, char **argv) {
    doctest::Context ctx{argc, argv};

    if (!subprocess::is_subprocess()) {
        return ctx.run();
    } else {
        auto handler = handlers::table.at(argv[1]);
        auto action = actions::table.at(argv[2]);
        auto value = (argv[3] == std::string("true"));

        ctx.setAsDefaultForAssertsOutOfTestCases();
        if (handler != nullptr) {
            ctx.setAssertHandler(handler);
        }

        try {
            std::cout << "Pre-action" << std::endl;
            action(value);
            std::cout << "Post-action" << std::endl;
            return 0;
        } catch (const doctest::detail::TestFailureException) {
            std::cout << "Uncaught exception: doctest::detail::TestFailureException" << std::endl;
            return 1;
        }
    }
}

TEST_SUITE("Handler = nullptr") {
    static const auto handler = "nullptr";

    TEST_CASE("Passing WARN/CHECK/REQUIRE") {
        auto exe = executable::current();
        auto action = GENERATE("warn", "check", "require");
        auto result = exe.run({handler, action, "true"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing WARN") {
        auto exe = executable::current();
        auto result = exe.run({handler, "warn", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
        )"));
    }

    TEST_CASE("Failing CHECK") {
        auto exe = executable::current();
        auto result = exe.run({handler, "check", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
        )"));
    }

    TEST_CASE("Failing REQUIRE") {
        auto exe = executable::current();
        auto result = exe.run({handler, "require", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
        )"));
    }
}

TEST_SUITE("Handler = no_op") {
    static const auto handler = "no_op";

    TEST_CASE("Passing WARN/CHECK/REQUIRE") {
        auto exe = executable::current();
        auto action = GENERATE("warn", "check", "require");
        auto result = exe.run({handler, action, "true"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing WARN") {
        auto exe = executable::current();
        auto result = exe.run({handler, "warn", "false"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing CHECK") {
        auto exe = executable::current();
        auto result = exe.run({handler, "check", "false"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing REQUIRE") {
        auto exe = executable::current();
        auto result = exe.run({handler, "require", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Uncaught exception: doctest::detail::TestFailureException
        )"));
    }
}

TEST_SUITE("Handler = log_and_continue") {
    static const auto handler = "log_and_continue";

    TEST_CASE("Passing WARN/CHECK/REQUIRE") {
        auto exe = executable::current();
        auto action = GENERATE("warn", "check", "require");
        auto result = exe.run({handler, action, "true"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing WARN") {
        auto exe = executable::current();
        auto result = exe.run({handler, "warn", "false"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            WARNING: false
            Post-action
        )"));
    }

    TEST_CASE("Failing CHECK") {
        auto exe = executable::current();
        auto result = exe.run({handler, "check", "false"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            ERROR: false
            Post-action
        )"));
    }

    TEST_CASE("Failing REQUIRE") {
        auto exe = executable::current();
        auto result = exe.run({handler, "require", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            FATAL ERROR: false
            Uncaught exception: doctest::detail::TestFailureException
        )"));
    }
}

TEST_SUITE("Handler = log_and_exit") {
    static const auto handler = "log_and_exit";

    TEST_CASE("Passing WARN/CHECK/REQUIRE") {
        auto exe = executable::current();
        auto action = GENERATE("warn", "check", "require");
        auto result = exe.run({handler, action, "true"});

        CHECK(result.exit_code == 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            Post-action
        )"));
    }

    TEST_CASE("Failing WARN") {
        auto exe = executable::current();
        auto result = exe.run({handler, "warn", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            WARNING: false
        )"));
    }

    TEST_CASE("Failing CHECK") {
        auto exe = executable::current();
        auto result = exe.run({handler, "check", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            ERROR: false
        )"));
    }

    TEST_CASE("Failing REQUIRE") {
        auto exe = executable::current();
        auto result = exe.run({handler, "require", "false"});

        CHECK(result.exit_code != 0);
        CHECK(result.err == "");
        CHECK(result.out == text::dedent(R"(
            Pre-action
            FATAL ERROR: false
        )"));
    }
}
