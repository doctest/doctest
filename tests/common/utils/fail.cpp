#include <utils/fail.h>

#if defined(__cpp_exceptions)
#include <stdexcept>
#else
#include <cstdlib>
#include <iostream>
#endif

namespace {

#if defined(__cpp_exceptions)
class error : public std::runtime_error {
public:
    using runtime_error::runtime_error;
};
#endif // defined(__cpp_exceptions)

} // namespace

namespace utils {

[[noreturn]] void fail(const char *reason) {
#if defined(__cpp_exceptions)
    throw error(reason);
#else
    std::cerr << reason << std::endl;
    std::abort();
#endif // defined(__cpp_exceptions)
}

} // namespace utils
