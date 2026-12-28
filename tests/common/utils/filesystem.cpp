#include <utils/filesystem.h>
#include <utils/fail.h>
#include <doctest/parts/public/platform.h>

#include <array>
#include <cstdio>
#include <fstream>

#if defined(DOCTEST_PLATFORM_WINDOWS)
#include <direct.h>
#else /* DOCTEST_PLATFORM_LINUX || DOCTEST_PLATFORM_MAC */
#include <sys/stat.h>
#include <sys/types.h>
#endif

namespace utils {
namespace filesystem {

/** @brief Path separator */
#if defined(DOCTEST_PLATFORM_WINDOWS)
static const auto sep = '\\';
#else /* DOCTEST_PLATFORM_LINUX || DOCTEST_PLATFORM_MAC */
static const auto sep = '/';
#endif

path dirname(path p) {
    auto pos = p.rfind(sep);
    if (pos != path::npos) {
        return p.substr(0, pos);
    } else {
        return ".";
    }
}

path basename(path p) {
    auto pos = p.rfind(sep);
    if (pos != path::npos) {
        return p.substr(pos + 1);
    } else {
        return p;
    }
}

path join(path lhs, path rhs) {
    return lhs + sep + rhs;
}

path join(std::initializer_list<path> paths) {
    auto it = paths.begin();
    auto result = *it++;
    for (; it != paths.end(); ++it) {
        result = join(result, *it);
    }
    return result;
}

bool exists(path p) noexcept {
    auto ifs = std::ifstream(p);
    return ifs.good();
}

void mkdir(path p) {
#if defined(DOCTEST_PLATFORM_WINDOWS)
    auto result = ::_mkdir(p.c_str());
#else /* DOCTEST_PLATFORM_LINUX || DOCTEST_PLATFORM_MAC */
    auto result = ::mkdir(p.c_str(), 0755);
#endif

    if ((result != 0) && (errno != EEXIST)) {
        auto reason = "cannot create directory '" + p + "'";
        fail(reason.c_str());
    }
}

void remove(path p) {
    if (std::remove(p.c_str()) != 0) {
        auto reason = "cannot remove file '" + p + "'";
        fail(reason.c_str());
    }
}

std::string read(FILE *fp) {
    auto result = std::string{};
    auto block = std::array<char, 256u>{};
    while (!std::feof(fp) && std::fgets(block.data(), static_cast<int>(block.size()), fp)) {
        result.append(block.data());
    }

    if (std::ferror(fp)) {
        fail("failed to read");
    }

    return result;
}

void write(FILE *fp, std::string text) {
    static_cast<void>(std::fwrite(text.c_str(), sizeof(char), text.size(), fp));
    if (std::ferror(fp)) {
        fail("failed to write");
    }
}

std::string read(path p) {
    auto fp = std::fopen(p.c_str(), "r");
    if (!fp) {
        auto reason = "cannot read '" + p + "'";
        fail(reason.c_str());
    }

    auto result = read(fp);
    if (std::fclose(fp) != 0) {
        auto reason = "cannot close '" + p + "'";
        fail(reason.c_str());
    }

    return result;
}

void write(path p, std::string text) {
    auto fp = std::fopen(p.c_str(), "w");
    if (!fp) {
        auto reason = "cannot write '" + p + "'";
        fail(reason.c_str());
    }

    write(fp, text);
    if (std::fclose(fp) != 0) {
        auto reason = "cannot close '" + p + "'";
        fail(reason.c_str());
    }
}

} // namespace filesystem
} // namespace utils
