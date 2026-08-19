#include <utils/debugger.h>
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

    struct sigaction sa = {};
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = sigtrap;
    sa.sa_flags = 0;
    sigaction(SIGTRAP, &sa, nullptr);

    ctx = {true, handler};
}

void detach() {
    assert(ctx.active);

    static_cast<void>(signal(SIGTRAP, SIG_DFL));
    ctx = context{false, handler_type{}};
}

} // namespace debugger
} // namespace utils
