#include <doctest/doctest.h>
#include <doctest/parts/private/ext/windows.h>
#include <utils/debugger.h>
using namespace debugger;


TEST_CASE("Manually triggering the debugger") {
    // Unfortunately, we cannot test doctest::detail::isDebuggerActive with this strategy
    auto signal_caught = false;
    debugger::attach([&] { signal_caught = true; });

    CHECK(signal_caught == false);
    DOCTEST_BREAK_INTO_DEBUGGER();
    CHECK(signal_caught == true);

    debugger::detach();
}
