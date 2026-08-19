#include <utils/timer.h>

namespace utils {
namespace timer {

/** @private Global tick */
static tick_type current = tick_type { 0 };

tick_type current_tick() noexcept {
    return current;
}

void set(tick_type now) noexcept {
    current = now;
}

void set(std::chrono::microseconds us) {
    return set(static_cast<tick_type>(us.count()));
}

void advance_by(tick_type delta) noexcept {
    current += delta;
}

void advance_by(std::chrono::microseconds us) {
    return advance_by(static_cast<tick_type>(us.count()));
}

} // namespace timer
} // namespace utils
