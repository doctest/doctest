#include <utils/executable.h>

#include <doctest/parts/private/context_state.h>

namespace utils {

executable::executable(const std::string &exe) noexcept
    : _exe(exe) {}

executable executable::current() noexcept {
    return executable{doctest::detail::g_cs->binary_name.c_str()};
}

subprocess::result executable::run(const std::vector<std::string> &args) const {
    const auto options =
        subprocess::option::inherit_environment | subprocess::option::no_window | subprocess::option::search_user_path;
    return subprocess::run(_exe, args, options);
}

} // namespace utils
