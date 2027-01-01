#include <doctest/doctest.h>
#include <utils/subprocess.h>
#include <exception>
using namespace utils;

#if defined(DOCTEST_PLATFORM_WINDOWS)
#include <windows.h>
#elif defined(DOCTEST_PLATFORM_MAC) || defined(DOCTEST_PLATFORM_LINUX)
#include <csignal>
#endif

namespace {

/** @brief User-specified exception */
class exception final : public std::exception {
    /** @return the literal @c "exception"  */
    inline const char *what() const noexcept override {
        return "exception";
    }
};

} // namespace

#if defined(DOCTEST_PLATFORM_WINDOWS)
TEST_CASE("[subprocess][windows] EXCEPTION_INT_DIVIDE_BY_ZERO" * subprocess::only()) {
    RaiseException(EXCEPTION_INT_DIVIDE_BY_ZERO, 0, 0, nullptr);
}
#endif

#if defined(DOCTEST_PLATFORM_MAC) || defined(DOCTEST_PLATFORM_IPHONE) || defined(DOCTEST_PLATFORM_LINUX)
TEST_CASE("[subprocess][unix] SIGINT" * subprocess::only()) {
    raise(SIGINT);
}
#endif

DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wmissing-noreturn")
TEST_CASE("[subprocess][exception] Exception" * subprocess::only()) {
    throw exception();
}
DOCTEST_CLANG_SUPPRESS_WARNING_POP
