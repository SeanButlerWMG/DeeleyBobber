cmake_minimum_required(VERSION 3.25)
project(DeeleyBobber LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------------------------------------------------------------------
# Vendored threepp (external/threepp)
# Only the library is needed: skip its examples, tests, editor and the
# extra downloads those pull in, so the build stays offline.
# ------------------------------------------------------------------------------
set(THREEPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(THREEPP_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(THREEPP_BUILD_EDITOR   OFF CACHE BOOL "" FORCE)
add_subdirectory(external/threepp EXCLUDE_FROM_ALL SYSTEM)

# ------------------------------------------------------------------------------
# Application
# ------------------------------------------------------------------------------
add_executable(DeeleyBobber
        src/main.cpp
)
target_link_libraries(DeeleyBobber PRIVATE threepp::threepp)

target_include_directories(DeeleyBobber 
        PRIVATE library/bobber/include
        PRIVATE library/bridge/include)

if (MSVC)
    target_compile_options(DeeleyBobber PRIVATE /W4 /permissive-)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT DeeleyBobber)
else ()
    target_compile_options(DeeleyBobber PRIVATE -Wall -Wextra -Wpedantic)
endif ()
