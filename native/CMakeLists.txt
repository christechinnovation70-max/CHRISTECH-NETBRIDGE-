# Top-level CMake project for the CHRISTECH NETBRIDGE native layer.
#
# Two build modes are supported with the same file:
#   1. Android (NDK toolchain, driven by Gradle externalNativeBuild from
#      android/vpn-service/build.gradle.kts) -> builds libnetbridge.so.
#   2. Host desktop (CI / local) -> builds static libraries and unit tests.

cmake_minimum_required(VERSION 3.22)

project(netbridge
    VERSION 0.1.0
    DESCRIPTION "CHRISTECH NETBRIDGE native networking components"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../cmake")
include(CompilerWarnings)
include(Sanitizers)

option(NETBRIDGE_BUILD_TESTS "Build native unit tests (host builds only)" OFF)
option(NETBRIDGE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(NETBRIDGE_ENABLE_SANITIZERS "Enable ASan + UBSan for native targets" OFF)
option(NETBRIDGE_BUILD_HOST_JNI "Build the JNI library for the host JVM (for Kotlin unit tests)" OFF)

if(ANDROID)
    set(NETBRIDGE_BUILD_TESTS OFF CACHE BOOL "Native tests are not built for Android" FORCE)
endif()

# Keep version information in one place.
add_compile_definitions(NETBRIDGE_VERSION="${PROJECT_VERSION}")

add_subdirectory(common)
add_subdirectory(networking)
add_subdirectory(transport)
add_subdirectory(tunnel)

if(ANDROID OR NETBRIDGE_BUILD_HOST_JNI)
    add_subdirectory(jni)
endif()

if(NETBRIDGE_BUILD_TESTS)
    enable_testing()
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.18.0
        URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_subdirectory(tests)
endif()
