#          Copyright Rein Halbersma 2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 4.2)
project(
    ludi-dref
    VERSION 0.3.0
    DESCRIPTION "A referee for draughts and checkers"
    # Spelled out: project() expands its arguments before it sets PROJECT_NAME, so ${PROJECT_NAME} here is empty.
    HOMEPAGE_URL "https://github.com/rhalbersma/ludi-dref"
    LANGUAGES CXX
)

include(GNUInstallDirs)

# Keep every target created by this project in the strictly conforming C++ dialect.
set(CMAKE_CXX_EXTENSIONS OFF)

# A program loads the library at run time, so that is what it is by default. Emscripten's shared libraries are side
# modules, which only a program built as a main module can use.
get_property(ludi_dref_can_share GLOBAL PROPERTY TARGET_SUPPORTS_SHARED_LIBS)
if(EMSCRIPTEN)
    set(ludi_dref_can_share OFF)
endif()
option(LUDI_DREF_SHARED "Build ludi-dref as a shared library" ${ludi_dref_can_share})
# For a release, so that it runs on a machine without the compiler's runtime. Not the default, as the sanitizers cannot do it.
option(LUDI_DREF_STATIC_RUNTIME "Link the C++ runtime into the shared library and the program" OFF)
# The program needs standard input and output, which a browser and a phone do not give it.
if(EMSCRIPTEN OR IOS)
    set(ludi_dref_can_run OFF)
else()
    set(ludi_dref_can_run ${PROJECT_IS_TOP_LEVEL})
endif()
option(LUDI_DREF_PROGRAM "Build dref, the referee as a program" ${ludi_dref_can_run})

if(LUDI_DREF_STATIC_RUNTIME)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# A shared library and the programs that use it are in one folder, where Windows looks for it.
if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin)
endif()

# Ludi-dctl has the rules. It is not in the interface, so a program that uses this library never sees it.
# A local checkout overrides the pin with -DFETCHCONTENT_SOURCE_DIR_LUDI-DCTL=<path>, as for a branch not yet merged.
find_package(ludi-dctl 0.1.0 CONFIG QUIET)
if(NOT ludi-dctl_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        ludi-dctl
        GIT_REPOSITORY https://github.com/rhalbersma/ludi-dctl.git
        GIT_TAG d747a95fb84ddef32c7eacc99aea450a66c085bf
        SYSTEM
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(ludi-dctl)
endif()

if(LUDI_DREF_SHARED)
    add_library(${PROJECT_NAME} SHARED)
else()
    add_library(${PROJECT_NAME} STATIC)
    target_compile_definitions(${PROJECT_NAME} PUBLIC LUDI_DREF_STATIC)
endif()
# Consumed as ludi::dref, whichever way a consumer finds it, as ludi::dctl is.
add_library(ludi::dref ALIAS ${PROJECT_NAME})
set_target_properties(
    ${PROJECT_NAME} PROPERTIES
    EXPORT_NAME dref
    # libludi_dref.so, libludi_dref.dylib, and ludi_dref.dll whatever the compiler.
    OUTPUT_NAME ludi_dref
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_NAME ludi_dref PREFIX "")
endif()

target_sources(
    ${PROJECT_NAME}
    PRIVATE
        src/basic_game.hpp
        src/dref.cpp
        src/game.cpp
        src/game.hpp
        src/large_boards.cpp
        src/lettered_boards.cpp
        src/numbered_boards.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES include/ludi/dref.h
)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_compile_definitions(
    ${PROJECT_NAME} PRIVATE
    LUDI_DREF_BUILD
    LUDI_DREF_VERSION="${PROJECT_VERSION}"
)
# Only to compile it: Ludi-dctl is header-only, so that not even the static library needs it afterwards. Nor does it start
# the threads Ludi-dctl can: with their link options too, a program would have to be compiled for threads on Emscripten.
target_link_libraries(${PROJECT_NAME} PRIVATE $<BUILD_LOCAL_INTERFACE:$<COMPILE_ONLY:ludi::dctl>>)
if(LUDI_DREF_SHARED AND LUDI_DREF_STATIC_RUNTIME AND NOT MSVC AND NOT APPLE)
    target_link_options(${PROJECT_NAME} PRIVATE -static-libgcc -static-libstdc++ $<$<PLATFORM_ID:Windows>:-static>)
endif()

# The referee as a program of one file: it has the library in it, and does not load it.
if(LUDI_DREF_PROGRAM)
    add_executable(ludi_dref_program src/main.cpp src/referee.hpp $<TARGET_OBJECTS:${PROJECT_NAME}>)
    set_target_properties(ludi_dref_program PROPERTIES OUTPUT_NAME dref)
    target_compile_features(ludi_dref_program PRIVATE cxx_std_23)
    target_compile_definitions(ludi_dref_program PRIVATE LUDI_DREF_STATIC)
    target_include_directories(ludi_dref_program PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    if(LUDI_DREF_STATIC_RUNTIME AND NOT MSVC AND NOT APPLE)
        target_link_options(ludi_dref_program PRIVATE -static-libgcc -static-libstdc++ $<$<PLATFORM_ID:Windows>:-static>)
    endif()
    install(TARGETS ludi_dref_program RUNTIME)
endif()

# Tests, and their Boost.Test dependency, only exist when ludi-dref itself is being developed.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    include(cmake/${PROJECT_NAME}Warnings.cmake)
    target_link_libraries(${PROJECT_NAME} PRIVATE $<BUILD_LOCAL_INTERFACE:ludi_dref_warnings>)
    if(LUDI_DREF_PROGRAM)
        target_link_libraries(ludi_dref_program PRIVATE ludi_dref_warnings)
    endif()
    if(BUILD_TESTING)
        add_subdirectory(test)
    endif()
    if(EMSCRIPTEN)
        add_subdirectory(web)
    endif()
endif()

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    FILE_SET HEADERS
)
install(
    EXPORT ${PROJECT_NAME}Targets
    NAMESPACE ludi::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# Package config and version files, so consumers can locate the installed package with find_package(ludi-dref CONFIG).
include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
