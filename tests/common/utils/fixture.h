/**
 * @file utils/fixture.h
 * @brief Provides an abstraction for working with filesystem fixtures
 */

#pragma once

#include <utils/filesystem.h>
#include <utils/reporters.h>
#include <utils/text.h>
#include <vector>

namespace utils {

class fixture {
private:
    /** @private Relative path to fixture */
    filesystem::path _path;

    /** @private Replacements to apply to @ref _path contents */
    std::vector<text::replacer> _replacements;

public:
    /** @brief Constructs a fixture from a filesystem path */
    explicit fixture(filesystem::path);

    /** @brief Constructs a fixture from a filesystem path, with a reporter used as a suffix */
    explicit fixture(filesystem::path, const reporter &);

    /** @brief Constructs a fixture from a filesystem path, with replacements to be applied */
    explicit fixture(filesystem::path, std::vector<text::replacer>);

    /** @brief Constructs a fixture from a filesystem path, with a reporter suffix, and replacements to be applied */
    explicit fixture(filesystem::path, const reporter &, std::vector<text::replacer>);

    /** @return the filesystem path */
    filesystem::path path() const;

    /** @return @c true if the fixture is present on the filesystem */
    bool is_present() const;

    /**
     * @return the fixture contents
     * @pre @ref is_present() must be @c true
     */
    std::string contents() const;

    /**
     * @brief Compares the string with @ref contents()
     * @note
     *   If CAPTURE=1 is set, the fixture contents will be set
     *   to the input string, and this function will return @c true
     *
     * @return @c true if the contents match
     *
     */
    friend bool operator==(std::string, fixture);

    /** @copydoc operator==(std::string, fixture) */
    friend bool operator==(fixture, std::string);
};

} // namespace utils
