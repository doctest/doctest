#include <utils/fixture.h>
#include <utils/env.h>

namespace utils {

/** @return @c true if @c CAPTURE is set to @c "1" */
static inline bool is_capturing() {
    return env::get("CAPTURE") == "1";
}

fixture::fixture(filesystem::path path)
    : _path(path), _replacements() {}

fixture::fixture(filesystem::path path, const reporter &reporter)
    : _path(path + reporter.extension), _replacements() {}

fixture::fixture(filesystem::path path, std::vector<text::replacer> replacements)
    : _path(path), _replacements(replacements) {}

fixture::fixture(filesystem::path path, const reporter &reporter, std::vector<text::replacer> replacements)
    : _path(path + reporter.extension), _replacements(replacements) {}

filesystem::path fixture::path() const {
    return filesystem::join(ROOT_DIRECTORY, _path);
}

bool fixture::is_present() const {
    return filesystem::exists(path());
}

std::string fixture::contents() const {
    auto blob = filesystem::read(path());
    for (const auto &replacement: _replacements) {
        blob = std::move(blob) * replacement;
    }

    return blob;
}

bool operator==(std::string text, fixture fix) {
    if (is_capturing()) {
        // Just to keep things simple, try to revert replacements
        for (const auto &replacement: fix._replacements) {
            text = text * text::replacer{replacement.value, replacement.anchor};
        }

        filesystem::mkdir(filesystem::dirname(fix.path()));
        filesystem::write(fix.path(), text);
        return true;
    } else {
        return text == fix.contents();
    }
}

bool operator==(fixture fix, std::string text) {
    return text == fix;
}

} // namespace utils
