#include <doctest/doctest.h>
#include <csignal>

namespace debugger {
bool signal_caught = false;

inline void setup() {
    signal_caught = false;

    /* sa_handler is a self-referential macro */
    DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wdisabled-macro-expansion")
    struct sigaction sa = {};
    sa.sa_handler = [](int) { signal_caught = true; };
    DOCTEST_CLANG_SUPPRESS_WARNING_POP

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGTRAP, &sa, nullptr);
}

inline void cleanup() {
    DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
#if DOCTEST_CLANG >= DOCTEST_COMPILER(5, 0, 0)
    /* SIG_DFL=0, but is the correct way to de-register a handler */
    DOCTEST_CLANG_SUPPRESS_WARNING("-Wzero-as-null-pointer-constant")
#endif

    static_cast<void>(signal(SIGTRAP, SIG_DFL));

    DOCTEST_CLANG_SUPPRESS_WARNING_POP
}

} // namespace debugger

TEST_CASE("Manually triggering the debugger") {
    // Unfortunately, we cannot test doctest::detail::isDebuggerActive with this strategy

    debugger::setup();
    CHECK(debugger::signal_caught == false);
    DOCTEST_BREAK_INTO_DEBUGGER();
    CHECK(debugger::signal_caught == true);
    debugger::cleanup();
}
