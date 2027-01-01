add_subdirectory(common)

find_package(Threads REQUIRED)

function(doctest_add_unit_test)
    set(options              WITH_MAIN)
    set(one_value_keywords   SOURCE TEST_NAME IF EXCEPT CXX_STANDARD)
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
    add_test(NAME "${ARG_TEST_NAME}" COMMAND ${EXE_NAME})

    if(ARG_WITH_MAIN)
        target_link_libraries(${EXE_NAME} doctest_with_main)
    else()
        target_link_libraries(${EXE_NAME} doctest)
    endif()

    if(ARG_CXX_STANDARD)
        set_target_properties(${EXE_NAME} PROPERTIES CXX_STANDARD ${ARG_CXX_STANDARD} CXX_STANDARD_REQUIRED ON)
    endif()

    if(${DOCTEST_TEST_MODE} STREQUAL COLLECT)
        set_tests_properties("${ARG_TEST_NAME}" PROPERTIES ENVIRONMENT COLLECT=1)
    endif()

    macro(add_compiler_flags)
        foreach(flag ${ARGV})
            target_compile_options(${EXE_NAME} PRIVATE ${flag})
        endforeach()
    endmacro()

    add_compiler_flags(-DIS_COVERAGE=$<BOOL:${DOCTEST_INTERNAL_COVERAGE}>)
    add_compiler_flags(-DROOT_DIRECTORY="${CMAKE_SOURCE_DIR}")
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
    SOURCE test.assert_type.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.asserts.decomposing.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.asserts.non-decomposing.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.asserts.out-of-test.cpp
    WITH_MAIN
    EXCEPT [[ FNOEXCEPT ]]
)

doctest_add_unit_test(
    SOURCE test.asserts.throw.cpp
    WITH_MAIN
    EXCEPT [[ FNOEXCEPT ]]
)

doctest_add_unit_test(
    TEST_NAME test.cli.filter.source-file
    SOURCES
        test.cli.filter.source-file.cpp
        test.cli.filter.source-file/foo.cpp
        test.cli.filter.source-file/bar.cpp
        test.cli.filter.source-file/baz.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.filter.subcases.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.filter.test-cases.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.filter.test-suites.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.help.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.list.count.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.list.reporters.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.list.test-cases.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.list.test-suites.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.out.file.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.out.quiet.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.parser.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.abort-after.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.duration.cpp
    # WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.exit.cpp
)

doctest_add_unit_test(
    SOURCE test.cli.run.first-last.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.gnu-file-line.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.minimal.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-breaks.cpp
    WITH_MAIN
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Linux" ]]
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-exitcode.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-line-numbers.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-path-filenames.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-run.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-skip.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-throw.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.no-version.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCES
        test.cli.run.order-by.cpp
        test.cli.run.order-by/foo.cpp
        test.cli.run.order-by/bar.cpp
        test.cli.run.order-by/baz.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.quiet.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.run.strip-file-prefixes.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.cli.version.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.color.ansi.cpp
)

doctest_add_unit_test(
    SOURCE test.color.none.cpp
)

doctest_add_unit_test(
    SOURCE test.color.win32.cpp
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Windows" ]]
)

doctest_add_unit_test(
    SOURCE test.config.custom-main.cpp
)

doctest_add_unit_test(
    SOURCE test.config.disabled.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.config.no-exceptions.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.config.no-unprefixed-options.cpp
)

doctest_add_unit_test(
    SOURCE test.config.options-prefix.cpp
)

doctest_add_unit_test(
    SOURCE test.context.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.debugger.linux.cpp
    WITH_MAIN
    IF     [[ CMAKE_SYSTEM_NAME MATCHES "Linux" ]]
    EXCEPT [[ CMAKE_SYSTEM_NAME MATCHES "Darwin" ]]
)

doctest_add_unit_test(
    SOURCE test.debugger.win32.cpp
    WITH_MAIN
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Windows" ]]
)

doctest_add_unit_test(
    SOURCE test.decorators.description.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.expected-failures.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.focus.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.may-fail.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.no-breaks.cpp
)

doctest_add_unit_test(
    SOURCE test.decorators.no-output.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.should-fail.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.skip.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.test-suite.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.decorators.timeout.cpp
)

doctest_add_unit_test(
    SOURCE test.exception-translation.cpp
    WITH_MAIN
    EXCEPT [[
        FNOEXCEPT OR (
            CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
            CMAKE_CXX_COMPILER_VERSION MATCHES "^6\\.8"
        )
    ]]
)

doctest_add_unit_test(
    SOURCE test.exception_translator.cpp
    WITH_MAIN
    EXCEPT [[
        FNOEXCEPT OR (
            CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
            CMAKE_CXX_COMPILER_VERSION MATCHES "^6\\."
        )
    ]]
)

doctest_add_unit_test(
    SOURCE test.expression_decomposer.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.filters.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.generators.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.listeners.cpp
)

doctest_add_unit_test(
    SOURCE test.logging.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.macros.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.matchers.approx.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.matchers.contains.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.matchers.is_nan.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.message_builder.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.path.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.platform.cpp
    WITH_MAIN
    DEFINES CMAKE_SYSTEM_NAME="${CMAKE_SYSTEM_NAME}"
)

doctest_add_unit_test(
    SOURCES
        test.reporters.builtin.cpp
        test.reporters.builtin/asserts.cpp
        test.reporters.builtin/decorators.cpp
        test.reporters.builtin/generators.cpp
        test.reporters.builtin/logging.cpp
        test.reporters.builtin/query.cpp
        test.reporters.builtin/runner.cpp
        test.reporters.builtin/signals.cpp
        test.reporters.builtin/subcases.cpp
        test.reporters.builtin/templates.cpp
)

doctest_add_unit_test(
    SOURCE test.reporters.custom.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.reporters.priorities.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.signals.exceptions.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.signals.unix.cpp
    WITH_MAIN
    IF [[
        CMAKE_SYSTEM_NAME MATCHES "Linux" OR
        CMAKE_SYSTEM_NAME MATCHES "Darwin"
    ]]
    EXCEPT [[ CMAKE_CXX_FLAGS MATCHES "fsanitize" ]]
)

doctest_add_unit_test(
    SOURCE test.signals.win32.cpp
    WITH_MAIN
    IF [[ CMAKE_SYSTEM_NAME MATCHES "Windows" ]]
)

doctest_add_unit_test(
    SOURCE test.string.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.subcases.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.test-cases.class.cpp
    WITH_MAIN
    CXX_STANDARD 17
    IF [[ "cxx_std_17" IN_LIST CMAKE_CXX_COMPILE_FEATURES ]]
    EXCEPT [[
        CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND
        CMAKE_CXX_COMPILER_VERSION MATCHES "^3\\.9" OR
        CMAKE_CXX_COMPILER_VERSION MATCHES "^4\\.0"
    ]]
)

doctest_add_unit_test(
    SOURCE test.test-cases.fixtures.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.test-cases.plain.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.test-cases.templates.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.traversal.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.version.cpp
    WITH_MAIN
)

doctest_add_unit_test(
    SOURCE test.xml.cpp
    WITH_MAIN
)

################################################################################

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
