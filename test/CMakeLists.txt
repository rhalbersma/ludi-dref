#          Copyright Rein Halbersma 2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

add_library(ludi_dref_test_options INTERFACE)
target_compile_features(ludi_dref_test_options INTERFACE cxx_std_23)

set(cxx_compile_definitions
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE  # https://github.com/boostorg/config/issues/207
    BOOST_ALL_NO_LIB
    BOOST_TEST_MAIN
    $<$<CXX_COMPILER_ID:MSVC>:
        _SCL_SECURE_NO_WARNINGS
    >
)

target_compile_definitions(
    ludi_dref_test_options INTERFACE
    ${cxx_compile_definitions}
)
target_link_libraries(
    ludi_dref_test_options INTERFACE
    ludi_dref_warnings
)

# A fixed level, so that every machine runs the same code: native would change the inputs of every test from one CI runner
# to the next. A cross build, a 32-bit MSVC one, and a caller whose flags name a level keep their own.
if(
    CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$"
    AND NOT CMAKE_CROSSCOMPILING
    AND NOT CMAKE_CXX_FLAGS MATCHES "[-/](march=|arch:)"
    AND (NOT MSVC OR CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
)
    set(ludi_dref_test_arch_default x86-64-v3)
else()
    set(ludi_dref_test_arch_default "")
endif()
set(LUDI_DREF_TEST_ARCH "${ludi_dref_test_arch_default}" CACHE STRING "The tests' -march: x86-64-v3, which has AVX2 and BMI2 and is /arch:AVX2 to MSVC, on x86-64; x86-64 on a processor without them; empty for the compiler's own default")
target_compile_options(
    ludi_dref_test_options INTERFACE
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<BOOL:${LUDI_DREF_TEST_ARCH}>>:-march=${LUDI_DREF_TEST_ARCH}>
    $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<STREQUAL:${LUDI_DREF_TEST_ARCH},x86-64-v3>>:/arch:AVX2>
)

# What the tests share is not part of the installed interface.
target_include_directories(
    ludi_dref_test_options INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
)

if(NOT DEFINED Boost_USE_STATIC_LIBS)
    set(Boost_USE_STATIC_LIBS ON)
endif()

find_package(
    Boost CONFIG REQUIRED COMPONENTS
    unit_test_framework
)

# Each C++ example in the README is compiled as its own translation unit, so the documentation cannot drift from the
# code: readme.example<n> is the README's n-th ```cpp block, with an empty main appended.
set(readme ${PROJECT_SOURCE_DIR}/README.md)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${readme})
file(READ ${readme} readme_text)
# A Windows checkout may carry CRLF line endings, which the fences below are matched without.
string(REPLACE "\r\n" "\n" readme_text "${readme_text}")
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/readme)
set(readme_example 0)
while(TRUE)
    string(FIND "${readme_text}" "\n```cpp\n" fence)
    if(fence EQUAL -1)
        break()
    endif()
    math(EXPR fence "${fence} + 8")
    string(SUBSTRING "${readme_text}" ${fence} -1 readme_text)
    string(FIND "${readme_text}" "\n```\n" fence)
    if(fence EQUAL -1)
        message(FATAL_ERROR "README.md: a ```cpp block is never closed")
    endif()
    math(EXPR fence "${fence} + 1")
    string(SUBSTRING "${readme_text}" 0 ${fence} example_code)
    string(SUBSTRING "${readme_text}" ${fence} -1 readme_text)
    math(EXPR readme_example "${readme_example} + 1")

    set(example_source ${CMAKE_CURRENT_BINARY_DIR}/readme/example${readme_example}.cpp)
    file(WRITE ${example_source} "${example_code}\nauto main() -> int {}\n")
    add_executable(readme.example${readme_example} ${example_source})
    target_link_libraries(
        readme.example${readme_example} PRIVATE
        ludi::dref
        ludi_dref_test_options
    )
    add_test(NAME readme.example${readme_example} COMMAND readme.example${readme_example})
endwhile()
if(readme_example EQUAL 0)
    message(FATAL_ERROR "README.md has no ```cpp block, so no example of it is compiled")
endif()

set(current_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(
    GLOB_RECURSE targets
    CONFIGURE_DEPENDS
    RELATIVE ${current_source_dir}
    ${current_source_dir}/*.cpp
)

foreach(t ${targets})
    cmake_path(GET t PARENT_PATH target_path)
    cmake_path(GET t STEM target_name_we)
    string(REPLACE "/" "." target_id ${target_path}/${target_name_we})
    string(REGEX REPLACE "^[.]" "" target_id ${target_id})

    add_executable(${target_id} src/${t})

    target_link_libraries(
        ${target_id} PRIVATE
        ludi::dref
        Boost::unit_test_framework
        ludi_dref_test_options
    )

    # Not --log_level=all: games makes 220,000 checks, and a line for each that passed (40 MB) takes a runner with
    # Visual Studio 2026 more than its 25 minutes to write.
    add_test(NAME ${target_id} COMMAND ${target_id} --log_level=test_suite)
endforeach()

# The program itself, on standard input and output.
if(TARGET ludi_dref_program)
    add_test(
        NAME program
        COMMAND
            ${CMAKE_COMMAND}
            "-DPROGRAM=$<JOIN:$<TARGET_PROPERTY:ludi_dref_program,CROSSCOMPILING_EMULATOR>;$<TARGET_FILE:ludi_dref_program>,|>"
            -P ${CMAKE_CURRENT_SOURCE_DIR}/program/run.cmake
    )
endif()
