#include <utils/debugger.h>
#include <doctest/parts/private/ext/windows.h>
#include <optional>

namespace utils {
namespace debugger {

/** @private Debugger context */
struct context {
    /** @brief VEH handle */
    void *handle;

    /** @brief User-provided handler */
    handler_type handler;
};

/** @private Debugger context */
static std::optional<context> ctx = std::nullopt;

/** @private Vectored exception handler */
extern "C" static inline LONG WINAPI veh(PEXCEPTION_POINTERS info) {
    if (info->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
#if defined(_M_AMD64)
        info->ContextRecord->Rip++;
#elif defined(_M_IX86)
        info->ContextRecord->Eip++;
#elif defined(_M_ARM64)
        info->ContextRecord->Pc += 4;
#endif

        ctx->handler();
        return EXCEPTION_CONTINUE_EXECUTION;
    }

    return EXCEPTION_CONTINUE_SEARCH;
}

void attach(handler_type handler) {
    detach();

    ctx = {AddVectoredExceptionHandler(1, veh), handler};
}

void detach() {
    if (ctx != std::nullopt) {
        RemoveVectoredExceptionHandler(ctx->handle);
        ctx.reset();
    }
}

} // namespace debugger
} // namespace utils
