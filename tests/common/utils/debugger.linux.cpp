#include <utils/debugger.h>
#include <doctest/parts/public/warnings.h>
#include <cassert>
#include <csignal>

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_PUSH

namespace utils {
namespace debugger {

/** @brief Debugger context */
struct context {
    /** @brief Whether the value is populated */
    bool active;

    /** @brief User-provided handler */
    handler_type handler;
};

/** @brief Debugger context */
static context ctx = {false, handler_type{}};

/** @brief Signal handler */
static inline void sigtrap(int) {
    ctx.handler();
}

void attach(handler_type handler) {
    assert(!ctx.active);

    struct sigaction sa = {};
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = sigtrap;
    sa.sa_flags = 0;
    sigaction(SIGTRAP, &sa, nullptr);

    ctx = {true, handler};
}

void detach() {
    assert(ctx.active);

    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    /* SIG_DFL=0, but is the correct way to de-register a handler */
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wzero-as-null-pointer-constant")
#endif

    static_cast<void>(signal(SIGTRAP, SIG_DFL));
    ctx = context{false, handler_type{}};

    DOCTEST_CLANG_SUPPRESS_WARNING_POP
}

} // namespace debugger
} // namespace utils

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_POP
