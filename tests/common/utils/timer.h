#pragma once

#include <cstdint>
#include <chrono>

namespace utils {
namespace timer {

/** @brief Ticks in microseconds */
using tick_type = std::uint64_t;

/** @return the current tick */
tick_type current_tick() noexcept;

/** @brief Sets the absolute tick */
void set(tick_type) noexcept;
void set(std::chrono::microseconds us);

/** @brief Increments the current tick by the given value */
void advance_by(tick_type) noexcept;
void advance_by(std::chrono::microseconds us);

} // namespace timer
} // namespace utils
