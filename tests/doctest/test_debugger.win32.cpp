#include <doctest/doctest.h>
#include <doctest/parts/private/ext/windows.h>

namespace debugger {

bool signal_caught = false;

void *handle = nullptr;

extern "C" inline LONG WINAPI veh(PEXCEPTION_POINTERS info) {
    if (info->ExceptionRecord->ExceptionCode == EXCEPTION_BREAKPOINT) {
        signal_caught = true;
#if defined(_M_AMD64)
        info->ContextRecord->Rip++;
#elif defined(_M_IX86)
        info->ContextRecord->Eip++;
#elif defined(_M_ARM64)
        info->ContextRecord->Pc += 4;
#endif

        return EXCEPTION_CONTINUE_EXECUTION;
    }

    return EXCEPTION_CONTINUE_SEARCH;
}

inline void setup() {
    signal_caught = false;
    REQUIRE(handle == nullptr);
    handle = AddVectoredExceptionHandler(1, veh);
}

inline void cleanup() {
    if (handle != nullptr) {
        RemoveVectoredExceptionHandler(handle);
        handle = nullptr;
    }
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
