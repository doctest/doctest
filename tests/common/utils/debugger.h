/**
 * @brief Provides the ability to pretend to be a debugger
 */

#pragma once

#include <functional>

namespace utils {

namespace debugger {

/** @brief Debug request handler */
using handler_type = std::function<void()>;

/** @brief Attaches a functor to handle debug signals */
void attach(handler_type);

/** @brief Detaches any attached functors */
void detach();

} // namespace debugger

} // namespace utils
