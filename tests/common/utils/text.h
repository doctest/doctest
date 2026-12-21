/**
 * @file utils/text.h
 * @brief Provides general-purpose text utilities
 */

#pragma once

#include <string>
#include <vector>

namespace utils {
namespace text {

/** @return the string with the prefix removed, if present */
std::string remove_prefix(const std::string &text, const std::string &prefix) noexcept;

/** @return the input string, with `\r\n` replaced by `\n` */
std::string sanitize(const std::string &text) noexcept;

/**
 * Splits the input @p{text} by the specified @p{delimiter}.
 * If @p{keep_ends} is set, then the @p{delimiter} is kept
 * in the output strings, otherwise it is removed.
 * If consecutive @p{delimiter} values are found,
 * a blank string (or just the @p{delimiter}) will be
 * present in the result.
 */
std::vector<std::string> split(const std::string &text, char delimiter = '\n', bool keep_ends = true) noexcept;

std::string join(std::vector<std::string> lines, std::string delimiter = "") noexcept;

/**
 * Dedents the input @p{text} by the most common amount of leading whitespace.
 * Leading/trailing blank lines will also be removed
 * @see Python textwrap.dedent
 */
std::string dedent(const std::string &text) noexcept;

inline std::string replace(const std::string &text, const std::vector<std::pair<std::string, std::string>> &terms) {
    auto result = text;
    for (auto &term: terms) {
        auto &anchor = term.first;
        auto &value = term.second;
        for (auto pos = result.find(anchor); pos != std::string::npos; pos = result.find(anchor)) {
            result.replace(pos, anchor.size(), value);
        }
    }

    return result;
}

inline std::string replace(const std::string &text, std::initializer_list<std::pair<std::string, std::string>> terms) {
    return replace(text, std::vector<std::pair<std::string, std::string>>(terms.begin(), terms.end()));
}

struct replacer {
    std::string anchor;
    std::string value;

    friend inline std::string operator*(std::string lhs, const replacer &rhs) {
        return replace(lhs, {{ rhs.anchor, rhs.value }});
    }

    friend inline std::string operator*(const char *lhs, const replacer &rhs) {
        return replace(lhs, {{ rhs.anchor, rhs.value }});
    }
};

} // namespace text
} // namespace utils
