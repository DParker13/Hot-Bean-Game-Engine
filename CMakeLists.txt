cmake_minimum_required(VERSION 3.18)
project(AnalemmaEngine LANGUAGES CXX)

set(CMAKE_BUILD_PARALLEL_LEVEL 4)

# Enable testing for CTest
enable_testing()

# C++ standard and build type
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # Disconnect FetchContent updates for Debug builds to speed up the configuration process
    set(FETCHCONTENT_UPDATES_DISCONNECTED TRUE)
endif()
message(STATUS "Setting build type to '${CMAKE_BUILD_TYPE}'")

# Build settings
set(BUILD_SHARED_LIBS OFF)

# Use the same MSVC runtime for the engine and its dependencies, including yaml-cpp.
# Prevents Windows build errors
if(NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

# FetchContent settings
include(FetchContent)
set(FETCHCONTENT_QUIET TRUE)

# Fetch dependencies
FetchContent_Declare(
    GLM
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.x
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    SDL3_TTF
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-3.2.x # Waiting for official 3.4.x release
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    SDL3_MIXER
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG release-3.2.x
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    SDL3_IMAGE
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.4.x
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    YAML_CPP
    GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
    GIT_TAG master # A stable release should be used when one is released
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    BOX2D
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG v3.1.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    IMGUI
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG docking
    GIT_SHALLOW TRUE
)

# Game release build setting (removes editor and modifies the build to be suitable for a release version of the game)
option(GAME_RELEASE_BUILD "${PROJECT_NAME}: Enable game release build" OFF)
set(EXECUTABLE_NAME "${PROJECT_NAME}" CACHE STRING "Name of the executable")

message(STATUS "${PROJECT_NAME}: GAME_RELEASE_BUILD is ${GAME_RELEASE_BUILD}")
message(STATUS "${PROJECT_NAME}: EXECUTABLE_NAME is ${EXECUTABLE_NAME}")

# Dependency settings
set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build a static version of the library" FORCE)
set(YAML_BUILD_SHARED_LIBS OFF CACHE BOOL "Build yaml-cpp shared library" FORCE)
add_definitions(-DYAML_CPP_STATIC_DEFINE)
# set(SIZEOF_OFF_T 4 CACHE INTERNAL "Force off_t to be 32 bits" FORCE)

# Vendored settings
set(SDLTTF_VENDORED ON CACHE BOOL "Use vendored third-party libraries" FORCE)
set(SDLMIXER_VENDORED ON CACHE BOOL "Use vendored third-party libraries" FORCE)
set(SDL3IMAGE_VENDORED ON CACHE BOOL "Use vendored third-party libraries" FORCE)
set(SDLIMAGE_AVIF OFF CACHE BOOL "Support loading AVIF images" FORCE)

# Fetch dependencies
FetchContent_MakeAvailable(GLM SDL3 SDL3_TTF SDL3_IMAGE)

# SDL_ttf's vendored libraries may cache a failed libm lookup. FluidSynth
# consumes MATH_LIBRARY without checking for NOTFOUND (notably on MSVC).
if(MATH_LIBRARY MATCHES "-NOTFOUND$")
    unset(MATH_LIBRARY CACHE)
    unset(MATH_LIBRARY)
endif()

FetchContent_MakeAvailable(SDL3_MIXER YAML_CPP BOX2D IMGUI)

# Apply strict compile mode only to local targets (set after third-party dependencies).
if(AE_WARNINGS_AS_ERRORS)
    if(MSVC)
        add_compile_options(/WX)
    else()
        add_compile_options(-Werror)
    endif()
endif()

# Platform-specific settings
if(WIN32)
    set(HAVE_STRINGS_H 0 CACHE INTERNAL "Windows doesn't have strings.h" FORCE)
endif()

include_directories(${PROJECT_SOURCE_DIR}/AnalemmaEngine/include)

add_compile_definitions(
    GAME_RELEASE_BUILD=$<BOOL:${GAME_RELEASE_BUILD}>
)

# Add subdirectories
add_subdirectory(AnalemmaEngine/src)

# Generate the module SDK file used to compile game modules against this engine build at runtime.
# ModuleBuilder points runtime-generated project CMakeLists at this file (see AE_MODULE_SDK_FILE).
if(NOT GAME_RELEASE_BUILD)
    configure_file(
        "${CMAKE_SOURCE_DIR}/AnalemmaEngine/src/application/cmake/ae_module.cmake.in"
        "${CMAKE_BINARY_DIR}/module_sdk/ae_module.cmake"
        @ONLY
    )
endif()

# Compiler-specific settings
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    if(WIN32 AND NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_link_options(AnalemmaEngine PUBLIC -mwindows)
    endif()
    target_link_options(AnalemmaEngine PUBLIC -static-libstdc++ -static-libgcc)
endif()

# Unit tests for non-release builds
if(NOT GAME_RELEASE_BUILD)
    message(STATUS "${PROJECT_NAME}: Building tests")
    FetchContent_Declare(
        catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(catch2)
    
    add_subdirectory(AnalemmaEngine/src/unit_tests)
endif()