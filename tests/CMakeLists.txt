add_subdirectory(common)

find_package(Threads REQUIRED)

function(doctest_add_unit_test)
    set(options              WITH_MAIN)
    set(one_value_keywords   SOURCE TEST_NAME IF EXCEPT)
    set(multi_value_keywords SOURCES DEFINES)
    cmake_parse_arguments(ARG "${options}" "${one_value_keywords}" "${multi_value_keywords}" ${ARGN})

    SET(ARG_SOURCES ${ARG_SOURCE} ${ARG_SOURCES})
    if(NOT ARG_SOURCES)
        message(FATAL_ERROR "must specify a SOURCE or multiple SOURCES")
    endif()

    if(NOT ARG_TEST_NAME)
        list(GET ARG_SOURCES 0 ARG_TEST_NAME)
    endif()
    string(MAKE_C_IDENTIFIER "${ARG_TEST_NAME}" EXE_NAME)

    if(DEFINED ARG_IF)
        separate_arguments(COND_TOKENS NATIVE_COMMAND "${ARG_IF}")
        if(NOT (${COND_TOKENS}))
            return()
        endif()
    endif()

    if(DEFINED ARG_EXCEPT)
        separate_arguments(EXCEPT_TOKENS NATIVE_COMMAND "${ARG_EXCEPT}")
        if(${EXCEPT_TOKENS})
            return()
        endif()
    endif()

    add_executable(${EXE_NAME} ${ARG_SOURCES})
    target_link_libraries(${EXE_NAME} common)
    target_link_libraries(${EXE_NAME} Threads::Threads)

    if(ARG_WITH_MAIN)
        target_link_libraries(${EXE_NAME} doctest_with_main)
    else()
        target_link_libraries(${EXE_NAME} doctest)
    endif()

    set(TEST_ARGS)
    if(NOT DOCTEST_INTERNAL_COVERAGE)
        # Stringification is mostly compiler-specific, so these are excluded for now
        set(TEST_ARGS
            "-tce=Stringification*"
            "-tse=Stringification*,Type stringification*,Value stringification*")
    endif()
    add_test(NAME "${ARG_TEST_NAME}" COMMAND ${EXE_NAME} ${TEST_ARGS})

    macro(add_compiler_flags)
        foreach(flag ${ARGV})
            target_compile_options(${EXE_NAME} PRIVATE ${flag})
        endforeach()
    endmacro()

    foreach(DEFINE ${ARG_DEFINES})
        add_compiler_flags(-D${DEFINE})
    endforeach()

    # For unit-tests, we don't want to enforce the same level of warning-correctness
    # as with our examples. So, we inhibit some extras here
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        add_compiler_flags(-Wno-address)
        add_compiler_flags(-Wno-effc++)

        if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 9)
            add_compiler_flags(-Wno-pessimizing-move)
        endif()
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compiler_flags(-Wno-double-promotion)
        add_compiler_flags(-Wno-exit-time-destructors)
        add_compiler_flags(-Wno-global-constructors)
        add_compiler_flags(-Wno-missing-variable-declarations)
        add_compiler_flags(-Wno-padded)
        add_compiler_flags(-Wno-pessimizing-move)
    endif()

    if(MSVC)
        add_compiler_flags(/wd5263)
    endif()
endfunction()

set(FNOEXCEPT OFF)
if(CMAKE_CXX_FLAGS MATCHES "DOCTEST_CONFIG_NO_EXCEPTIONS_BUT_WITH_ALL_ASSERTS")
    set(FNOEXCEPT ON)
endif()

doctest_add_unit_test(
    SOURCE doctest/assert/test_expression.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/assert/test_message.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/assert/test_type.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/decorators/test_focus.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/matchers/test_approx.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/matchers/test_contains.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/matchers/test_is_nan.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/test_color.ansi.cpp
)

doctest_add_unit_test(
    SOURCE doctest/test_color.none.cpp
)

doctest_add_unit_test(
    SOURCE doctest/test_color.win32.cpp
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Windows" ]]
)

doctest_add_unit_test(
    SOURCE doctest/test_debugger.linux.cpp
    WITH_MAIN
    IF     [[ CMAKE_SYSTEM_NAME MATCHES "Linux" ]]
    EXCEPT [[ CMAKE_SYSTEM_NAME MATCHES "Darwin" ]]
)

doctest_add_unit_test(
    SOURCE doctest/test_debugger.win32.cpp
    WITH_MAIN
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Windows" ]]
)

doctest_add_unit_test(
    SOURCE doctest/test_exception_translator.cpp
    WITH_MAIN
    EXCEPT [[
        FNOEXCEPT OR (
            CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
            CMAKE_CXX_COMPILER_VERSION MATCHES "^6\\."
        )
    ]]
)

doctest_add_unit_test(
    SOURCE doctest/test_filters.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/test_path.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/test_platform.cpp
    WITH_MAIN
    DEFINES CMAKE_SYSTEM_NAME="${CMAKE_SYSTEM_NAME}"
)

doctest_add_unit_test(
    SOURCE doctest/test_string.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/test_traversal.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE doctest/test_xml.cpp
    WITH_MAIN
)

# Regression tests
doctest_add_unit_test(
    TEST_NAME "regression/test.443" WITH_MAIN SOURCES
    regression/test.443/namespace1.cpp
    regression/test.443/namespace2.cpp
    regression/test.443/namespace3.cpp
    regression/test.443/namespace4.cpp
    regression/test.443/namespace5.cpp
    regression/test.443/namespace6.cpp
    regression/test.443/namespace7.cpp
    regression/test.443/namespace8.cpp
    regression/test.443/namespace9.cpp
)

doctest_add_unit_test(
    SOURCE regression/test.630.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.651.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.782.cpp
)

doctest_add_unit_test(
    SOURCE regression/test.786.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.873.cpp
)

doctest_add_unit_test(
    SOURCE regression/test.915.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.1045.cpp EXCEPT ${FNOEXCEPT}
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.1165.cpp EXCEPT ${FNOEXCEPT}
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE regression/test.1171.cpp
    WITH_MAIN
)

set_tests_properties(
    regression/test.782.cpp
    PROPERTIES
        PASS_REGULAR_EXPRESSION
            ".*ERROR: test case THREW exception: #782 repro exception.*|Exceptions disabled, cannot run this test"
)
