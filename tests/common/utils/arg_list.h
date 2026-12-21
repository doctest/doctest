#pragma once

#include <initializer_list>
#include <string>
#include <vector>

namespace utils {

/** @brief Convenience wrapper around std::vector<std::string> for command-line arguments */
class arg_list {
private:
    /** @private Stored value */
    std::vector<std::string> _raw;

public:
    /** @brief Converting-constructor from a vector */
    inline /*implicit*/ arg_list(std::vector<std::string> raw)
        : _raw(raw) {}

    /** @brief Converting-constructor from an initializer-list */
    inline /*implicit*/ arg_list(std::initializer_list<std::string> raw)
        : _raw(raw) {}

    /** @brief Converting-constructor from an initializer-list */
    inline /*implicit*/ arg_list(std::initializer_list<const char *> raw)
        : _raw(raw.begin(), raw.end()) {}

    /** @return the two arg lists appended in-order */
    inline friend arg_list operator+(const arg_list &lhs, const arg_list &rhs) {
        auto result = std::vector<std::string>{};
        result.reserve(lhs._raw.size() + rhs._raw.size());
        result.insert(result.end(), lhs._raw.begin(), lhs._raw.end());
        result.insert(result.end(), rhs._raw.begin(), rhs._raw.end());
        return arg_list{result};
    }

    /** @return the arg list as a vector */
    inline /*implicit*/ operator std::vector<std::string>() const noexcept {
        return _raw;
    }
};

} // namespace utils
