add_library(common STATIC)
target_include_directories(common SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(common doctest)
target_compile_options(common PRIVATE -DROOT_DIRECTORY="${CMAKE_SOURCE_DIR}")

target_sources(
    common PRIVATE
    utils/env.cpp
    utils/executable.cpp
    utils/fail.cpp
    utils/filesystem.cpp
    utils/fixture.cpp
    utils/subprocess.cpp
    utils/text.cpp
    utils/timer.cpp
)

if(WIN32)
    target_sources(
        common PRIVATE
        utils/debugger.windows.cpp
        utils/env.windows.cpp
    )
elseif(LINUX)
    target_sources(
        common PRIVATE
        utils/debugger.linux.cpp
        utils/env.linux.cpp
    )
elseif(MAC)
    target_sources(
        common PRIVATE
        # No debugger implementation
        utils/env.mac.cpp
    )
endif()
