#include <utils/debugger.h>
#include <doctest/parts/public/warnings.h>
#include <cassert>
#include <csignal>

namespace utils {
namespace debugger {

/** @private Debugger context */
struct context {
    /** @brief Whether the value is populated */
    bool active;

    /** @brief User-provided handler */
    handler_type handler;
};

/** @private Debugger context */
static context ctx = {false, handler_type{}};

/** @private Signal handler */
static inline void sigtrap(int) {
    ctx.handler();
}

void attach(handler_type handler) {
    assert(!ctx.active);

    /* sa_handler is a self-referential macro */
    DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wdisabled-macro-expansion")

    struct sigaction sa = {};
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = sigtrap;
    sa.sa_flags = 0;
    sigaction(SIGTRAP, &sa, nullptr);

    ctx = {true, handler};

    DOCTEST_CLANG_SUPPRESS_WARNING_POP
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
