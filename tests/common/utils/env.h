/**
 * @file utils/env.h
 * @brief Provides mutable access to environment variables
 */

#pragma once

#include <string>
#include <vector>

namespace utils {
namespace env {

/** @return an ordered collection of all environment variables */
std::vector<std::string> enumerate() noexcept;

/** @return true if the environment variable is present */
inline bool is_set(std::string key) noexcept;

/** @return the value of the environment variable, or a default value if missing */
std::string get(std::string key, std::string value_if_missing = "") noexcept;

} // namespace env
} // namespace utils
