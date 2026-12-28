#include <utils/subprocess.h>

#include <utils/env.h>
#include <utils/fail.h>
#include <utils/filesystem.h>
#include <utils/text.h>

#include <stdexcept>
#include <array>
#include <string>
#include <vector>
#include <cerrno>

DOCTEST_CLANG_SUPPRESS_WARNING_PUSH
DOCTEST_CLANG_SUPPRESS_WARNING("-Wgnu-anonymous-struct")
DOCTEST_CLANG_SUPPRESS_WARNING("-Wnested-anon-types")
#include "thirdparty/subprocess.h"
DOCTEST_CLANG_SUPPRESS_WARNING_POP

namespace utils {
namespace subprocess {

static_assert(static_cast<int>(option::combined_stdout_stderr) == subprocess_option_combined_stdout_stderr, "mismatch");
static_assert(static_cast<int>(option::inherit_environment) == subprocess_option_inherit_environment, "mismatch");
static_assert(static_cast<int>(option::enable_async) == subprocess_option_enable_async, "mismatch");
static_assert(static_cast<int>(option::no_window) == subprocess_option_no_window, "mismatch");
static_assert(static_cast<int>(option::search_user_path) == subprocess_option_search_user_path, "mismatch");

result run(std::string exe, std::vector<std::string> args, option options) {
    auto command_line = std::vector<const char *>{};
    command_line.push_back(exe.c_str());
    for (const auto &arg: args) {
        command_line.push_back(arg.c_str());
    }
    command_line.push_back(nullptr);

    // We want to set `IS_SUBPROCESS=1` in our child, but unfortunately
    // sheredom/subprocess.h doesn't seem to support either...
    //  - Inheriting the parent env, and grafting on additional options
    //  - Mutating the parent env, and cloning that into the child
    // So, our solution is to build up the child env ourselves
    // if we see `option::inherit_environment`
    auto parent_env = env::enumerate();
    auto child_env = std::vector<const char *>{};
    if ((options & option::inherit_environment) == option::inherit_environment) {
        options = options & ~option::inherit_environment;
        for (const auto &kv: parent_env) {
            child_env.push_back(kv.c_str());
        }
    }
    child_env.push_back("IS_SUBPROCESS=1");
    child_env.push_back(nullptr);

    auto state = subprocess_s{};
    if (subprocess_create_ex(command_line.data(), static_cast<int>(options), child_env.data(), &state) != 0) {
        fail("failed to spawn process");
    }

    auto exit_code = int{};
    if (subprocess_join(&state, &exit_code) != 0) {
        subprocess_destroy(&state);
        fail("failed to join process");
    }

    auto r = result{
        exit_code,
        text::sanitize(filesystem::read(subprocess_stdout(&state))),
        text::sanitize(filesystem::read(subprocess_stderr(&state))),
    };

    subprocess_destroy(&state);
    return r;
}

bool is_subprocess() noexcept {
    return env::get("IS_SUBPROCESS") == "1";
}

} // namespace subprocess
} // namespace utils
