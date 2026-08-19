/**
 * @file utils/fail.h
 * @brief Provides error semantics in the absence of exceptions
 */

#pragma once

#if defined(__cpp_exceptions)
  #include <stdexcept>
#else
  #include <cstdlib>
  #include <iostream>
#endif

namespace utils {

/** @brief -fno-exceptions friendly throw() method */
[[noreturn]] void fail(const char *reason);

} // namespace utils
