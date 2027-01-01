/**
 * @file utils/filesystem.h
 * @brief Provides basic filesystem abstractions
 */

#pragma once

#include <initializer_list>
#include <string>

namespace utils {
namespace filesystem {

/** Filesystem path */
using path = std::string;

/** @return the directory name of the path */
path dirname(path);

/** @return the basename of the path */
path basename(path);

/** @return the two paths, joined by the platform separator */
path join(path, path);

/** @return all paths, joined by the platform separator */
path join(std::initializer_list<path>);

/** @return true if the file exists */
bool exists(path) noexcept;

/** @brief Creates the given directory */
void mkdir(path);

/** @brief Removes the given file */
void remove(path) noexcept;

/** @return the contents of the file descriptor */
std::string read(FILE *);

/** @brief writes the contents to the file descriptor */
void write(FILE *, std::string);

/** @return the contents of the file */
std::string read(path);

/** @brief writes the contents to the file */
void write(path, std::string);

} // namespace filesystem
} // namespace utils
