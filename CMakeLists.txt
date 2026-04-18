cmake_minimum_required(VERSION 3.26)

# -------------------------------------------------------------
# Project definition
# -------------------------------------------------------------
project(NexusEngine VERSION 0.1.0 LANGUAGES CXX)

# -------------------------------------------------------------
# vcpkg toolchain integration
# - If CMAKE_TOOLCHAIN_FILE isn't set by the user, try VCPKG_ROOT.
# -------------------------------------------------------------
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "Path to vcpkg toolchain file")
endif()

# -------------------------------------------------------------
# Global language and build options
# -------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_PROFILING "Enable Tracy instrumentation" OFF)
option(EDITOR_BUILD "Build editor/tool target" ON)

# -------------------------------------------------------------
# Compiler warning/optimization/debug flags per toolchain
# -------------------------------------------------------------
if(MSVC)
    add_compile_options(/W4 /permissive- /Zc:__cplusplus)
    add_compile_options($<$<CONFIG:Debug>:/Zi> $<$<CONFIG:Debug>:/Od>)
    add_compile_options($<$<CONFIG:RelWithDebInfo>:/Zi> $<$<CONFIG:RelWithDebInfo>:/O2>)
    add_compile_options($<$<CONFIG:Release>:/O2>)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
    add_compile_options($<$<CONFIG:Debug>:-O0> $<$<CONFIG:Debug>:-g3>)
    add_compile_options($<$<CONFIG:RelWithDebInfo>:-O2> $<$<CONFIG:RelWithDebInfo>:-g>)
    add_compile_options($<$<CONFIG:Release>:-O3>)

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compile_options(-Wdocumentation)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        add_compile_options(-Wduplicated-cond -Wlogical-op)
    endif()
endif()

# -------------------------------------------------------------
# Optional profiling define
# -------------------------------------------------------------
if(ENABLE_PROFILING)
    add_compile_definitions(ENABLE_PROFILING=1)
else()
    add_compile_definitions(ENABLE_PROFILING=0)
endif()

# -------------------------------------------------------------
# Subdirectories
# -------------------------------------------------------------
add_subdirectory(Engine/Source)
if(EDITOR_BUILD)
    add_subdirectory(Editor/Source)
endif()
add_subdirectory(Runtime/Source)
add_subdirectory(ThirdParty)
add_subdirectory(Tests)
