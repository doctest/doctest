/**
 * @file utils/executable.h
 * @brief High-level manipulation and running of executables
 */

#pragma once

#include <utils/subprocess.h>

#include <string>
#include <vector>

namespace utils {

class executable {
private:
    /** @private Path to executable file */
    std::string _exe;

    /** @brief Constructs a @ref executable */
    explicit executable(std::string exe) noexcept;

public:
    /** @return the currentely running executable */
    static executable current() noexcept;

    /**
     * Runs the executable with the given args,
     * and either produces a run_result or raises an error
     */
    subprocess::result run(std::vector<std::string> args) const;
};

} // namespace utils
