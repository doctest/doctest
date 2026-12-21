#include <doctest/doctest.h>
#include <utils/arg_list.h>
#include <utils/subprocess.h>
#include <utils/executable.h>
#include <utils/text.h>
#include <utils/reporters.h>
#include <exception>
#include <stdexcept>
#include <string>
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

// clang-format off

/* Exceptions with a shared base of `std::exception` ("independent exceptions") */
class iex1 : public std::exception { public: inline iex1() = default; };
class iex2 : public std::exception { public: inline iex2() = default; };
class iex3 : public std::exception { public: inline iex3() = default; };
REGISTER_EXCEPTION_TRANSLATOR(const iex1 &) { return "iex1()"; }
REGISTER_EXCEPTION_TRANSLATOR(const iex2 &) { return "iex2()"; }
REGISTER_EXCEPTION_TRANSLATOR(const iex3 &) { return "iex3()"; }

/* Exceptions with a shared base of `base` ("common exceptions") */
class base : public std::exception { public: inline base() = default; };
class cex1 : public base           { public: inline cex1() = default; };
class cex2 : public base           { public: inline cex2() = default; };
class cex3 : public base           { public: inline cex3() = default; };
REGISTER_EXCEPTION_TRANSLATOR(const cex1 &) { return "cex1()"; }
REGISTER_EXCEPTION_TRANSLATOR(const cex2 &) { return "cex2()"; }
REGISTER_EXCEPTION_TRANSLATOR(const base &) { return "base()"; } // Intentionally ordered here
REGISTER_EXCEPTION_TRANSLATOR(const cex3 &) { return "cex3()"; }

/* Exceptions without an explicit translator ("untranslated exceptions") */
class uex1 : public std::exception { public: inline uex1() = default; };
class uex2 : public std::exception { public: inline uex2() = default; };

/* Non-exception types with translators */
REGISTER_EXCEPTION_TRANSLATOR(int  v) { return "int("  + doctest::toString(v) + ")"; }
REGISTER_EXCEPTION_TRANSLATOR(bool v) { return "bool(" + doctest::toString(v) + ")"; }

// clang-format on

} // namespace

TEST_CASE("[subprocess] Translating well-known exceptions" * subprocess::only()) {
    CHECK_NOTHROW(throw std::exception());
    CHECK_NOTHROW(throw std::runtime_error("reason"));
    CHECK_NOTHROW(throw std::logic_error("reason"));
    CHECK_NOTHROW(throw std::bad_alloc());
    CHECK_NOTHROW(throw std::bad_exception());
}

TEST_CASE("[subprocess] Translating custom exceptions with independently defined translators" * subprocess::only()) {
    CHECK_NOTHROW(throw iex1());
    CHECK_NOTHROW(throw iex2());
    CHECK_NOTHROW(throw iex3());
}

TEST_CASE(
    "[subprocess] Translating custom exceptions with a common-base with its own translator" * subprocess::only()
) {
    // This is a weird case, but worth documenting
    CHECK_NOTHROW(throw base());
    CHECK_NOTHROW(throw cex1());
    CHECK_NOTHROW(throw cex2());
    CHECK_NOTHROW(throw cex3());
}

TEST_CASE("[subprocess] Translating custom exceptions with no defined translators" * subprocess::only()) {
    CHECK_NOTHROW(throw uex1());
    CHECK_NOTHROW(throw uex2());
}

TEST_CASE("[subprocess] Translating non-exception types with doctest handling" * subprocess::only()) {
    CHECK_NOTHROW(throw "value");
    CHECK_NOTHROW(throw std::string("value"));
    CHECK_NOTHROW(throw doctest::String("value"));
}

TEST_CASE("[subprocess] Translating non-exception types with defined translators" * subprocess::only()) {
    CHECK_NOTHROW(throw true);
    CHECK_NOTHROW(throw 42);
}

TEST_CASE("[subprocess] Translating special-cased non-exception types" * subprocess::only()) {
    CHECK_NOTHROW(throw 0.0);
}

TEST_CASE("Translating exceptions and non-exception types") {
    auto exe = executable::current();
    auto reporter = reporters::console::verbose;
    auto result = exe.run(args + reporter.args);

    CHECK(result.exit_code != 0);
    CHECK(result.err == "");
    CHECK(result.out == text::dedent(R"|(
        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating well-known exceptions

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::exception() ) THREW exception: "std::exception"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::runtime_error("reason") ) THREW exception: "reason"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::logic_error("reason") ) THREW exception: "reason"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::bad_alloc() ) THREW exception: "std::bad_alloc"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::bad_exception() ) THREW exception: "std::bad_exception"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating custom exceptions with independently defined translators

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw iex1() ) THREW exception: "iex1()"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw iex2() ) THREW exception: "iex2()"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw iex3() ) THREW exception: "iex3()"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating custom exceptions with a common-base with its own translator

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw base() ) THREW exception: "base()"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw cex1() ) THREW exception: "cex1()"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw cex2() ) THREW exception: "cex2()"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw cex3() ) THREW exception: "base()"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating custom exceptions with no defined translators

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw uex1() ) THREW exception: "std::exception"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw uex2() ) THREW exception: "std::exception"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating non-exception types with doctest handling

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw "value" ) THREW exception: "value"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw std::string("value") ) THREW exception: "value"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw doctest::String("value") ) THREW exception: "unknown exception"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating non-exception types with defined translators

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw true ) THREW exception: "bool(true)"

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw 42 ) THREW exception: "int(42)"

        ===============================================================================
        test.exception-translation.cpp:0:
        TEST CASE:  [subprocess] Translating special-cased non-exception types

        test.exception-translation.cpp:0: ERROR: CHECK_NOTHROW( throw 0.0 ) THREW exception: "unknown exception"

        ===============================================================================
        [doctest] test cases:  7 | 0 passed |  7 failed |
        [doctest] assertions: 20 | 0 passed | 20 failed |
        [doctest] Status: FAILURE!
    )|"));
}
