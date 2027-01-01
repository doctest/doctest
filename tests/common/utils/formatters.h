/**
 * @file utils/formatters.h
 * @brief Provides formatters for simplifying `operator<<` implementations
 */

#pragma once

#include <iomanip>
#include <ostream>
#include <stack>
#include <tuple>
#include <utility>

namespace utils {

/** @brief Utility class for formatting text */
class formatter {
public:
    /** @brief Pre-entry indent */
    const std::string indent;

    /** @brief Inter-entry delimiter */
    const std::string delimiter;

    /** @brief Newline character/delimiter */
    const std::string newline;

    /** @brief Whether the delimiter should always be included */
    const bool always_include_delimiter;

private:
    /** @brief Active @p std::ostream objects */
    std::stack<std::ostream *> contexts{};

    /** @brief Fields emitted per aggregate */
    std::stack<std::size_t> field_counts{};

public:
    /** @brief Constructor */
    inline formatter(std::string indent, std::string delimiter, std::string newline, bool always_include_delimiter)
        : indent(indent), delimiter(delimiter), newline(newline), always_include_delimiter(always_include_delimiter) {}

    /** @brief Sets the active @p std::ostream object, runs the @p fn, then clears the @p std::ostream */
    template <typename Fn>
    inline std::ostream &with(std::ostream &os, Fn &&fn) {
        contexts.push(&os);
        fn();
        contexts.pop();
        return os;
    }

    /** @brief */
    template <typename Fn>
    inline void aggregate(std::string type, Fn &&fn) {
        _emit(false, false, false, type, " {");

        field_counts.push(0);
        fn();
        auto nonempty = (field_counts.top() > 0);
        field_counts.pop();

        _emit(nonempty && always_include_delimiter, nonempty, nonempty, "}");
    }

    /** @brief */
    template <typename Fn>
    inline void aggregate(Fn &&fn) {
        _emit(false, false, false, "{");

        field_counts.push(0);
        fn();
        auto nonempty = (field_counts.top() > 0);
        field_counts.pop();

        _emit(nonempty && always_include_delimiter, nonempty, nonempty, "}");
    }

    /** @brief  */
    template <typename... Args>
    inline void field(std::string name, Args &&...args) {
        field_counts.top() += 1;
        auto empty = (field_counts.top() == 1);

        _emit(!empty, true, true, ".", name, " = ");
        value(std::forward<Args>(args)...);
    }

    inline void value(const char *string) {
        // `std::quoted` is C++14 so for now, we just do this
        if (string == nullptr) {
            _emit(false, false, false, "nullptr");
        } else {
            _emit(false, false, false, '"', string, '"');
        }
    }

    template <typename T>
    inline void value(const T *ptr) {
        if (ptr == nullptr) {
            _emit(false, false, false, "nullptr");
        } else {
            _emit(false, false, false, "new ");
            value(*ptr);
        }
    }

    template <typename T, typename std::enable_if<!std::is_pointer<T>::value, bool>::type = true>
    inline void value(const T &value) {
        _emit(false, false, false, value);
    }

    template <typename T>
    inline void value(const T *values, std::size_t length) {
        aggregate([&] {
            for (auto idx = 0u; idx < length; ++idx) {
                _emit(idx > 0, true, true);
                value(values[idx]);
            }

            if ((length > 0) && always_include_delimiter) {
                _emit(true, false, false);
            }
        });
    }

private:
    template <typename... Args>
    inline void _emit(bool include_delimiter, bool include_newline, bool include_indent, Args &&...args) {
        auto &context = *contexts.top();
        auto depth = field_counts.size();

        if (include_delimiter && !delimiter.empty()) {
            context << delimiter;
        }

        if (include_newline && !newline.empty()) {
            context << newline;
        }

        if (include_indent && !indent.empty()) {
            for (auto idx = 0u; idx < depth; ++idx) {
                context << indent;
            }
        }

        using fold = int[];
        static_cast<void>(fold{0, (static_cast<void>(context << std::forward<Args>(args)), 0)...});
    }
};

/** @brief Well-known formatters */
namespace formatters {

/** @brief Compact formatter */
static const auto compact = formatter("", ", ", "", false);

/** @brief Pretty formatter */
static const auto pretty = formatter("  ", ",", "\n", true);

} // namespace formatters

} // namespace utils
