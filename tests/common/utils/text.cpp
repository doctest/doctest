#include <utils/text.h>

#include <algorithm>
#include <cctype>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace utils {
namespace text {

std::string remove_prefix(const std::string &text, const std::string &prefix) noexcept {
    if (text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0) {
        return text.substr(prefix.size());
    } else {
        return text;
    }
}

std::string sanitize(const std::string &text) noexcept {
    auto result = std::string{};
    result.reserve(text.size());
    for (auto index = 0u; index < text.size(); ++index) {
        if ((index + 1) < text.size() && (text[index] == '\r') && (text[index + 1] == '\n')) {
            continue;
        }
        result += text[index];
    }
    return result;
}

std::vector<std::string> split(const std::string &text, char delimiter, bool keep_ends) noexcept {
    auto result = std::vector<std::string>{};
    auto start = std::size_t{0};
    auto end = text.find(delimiter);

    while (end != std::string::npos) {
        auto length = keep_ends ? (end - start + 1) : (end - start);
        result.push_back(text.substr(start, length));

        start = end + 1;
        end = text.find(delimiter, start);
    }

    if (start < text.length()) {
        result.push_back(text.substr(start));
    }

    return result;
}

std::string join(std::vector<std::string> lines, std::string delimiter) noexcept {
    auto result = std::string { };
    for (const auto &line: lines) {
        result += line + delimiter;
    }

    return result;
}


std::string dedent(const std::string &text) noexcept {
    const auto count_char = [](std::string line, char c) {
        size_t count = 0;
        while ((count < line.size()) && (line[count] == c)) {
            count++;
        }
        return count;
    };

    const auto is_blank = [](std::string line) {
        return std::all_of(line.begin(), line.end(), [](char c) { return std::isspace(c); });
    };

    // To support multiline raw-strings, we need to skip the first/last blank line
    auto lines = split(sanitize(text));

    if (!lines.empty() && is_blank(lines.front())) {
        lines.erase(lines.begin());
    }

    if (!lines.empty() && is_blank(lines.back())) {
        lines.erase(lines.end() - 1);
    }

    // Past this point, we need to determine the max. common whitespace, and strip it
    auto prefix = std::numeric_limits<size_t>::max();
    for (const auto &line: lines) {
        // Likely entire whitespace, trimmed by editor
        const auto count = count_char(line, ' ');
        if (is_blank(line) && count == 0) {
            continue;
        }

        prefix = std::min(prefix, count);
    }

    auto result = std::string();
    for (const auto &line: lines) {
        const auto count = count_char(line, ' ');
        result += line.substr(std::min(prefix, count));
    }
    return result;
}

} // namespace text
} // namespace utils
