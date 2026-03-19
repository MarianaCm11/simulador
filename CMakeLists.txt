cmake_minimum_required(VERSION 3.17)
project(DSA_IA_Solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Compiler warnings ────────────────────────────────────────────────────────
if (MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# ─── Collect sources ──────────────────────────────────────────────────────────
file(GLOB_RECURSE SOURCES "src/*.cpp")

# ─── Executable ───────────────────────────────────────────────────────────────
add_executable(dsa_solver ${SOURCES})
target_include_directories(dsa_solver PRIVATE include)

# ─── Output info ──────────────────────────────────────────────────────────────
message(STATUS "CXX standard : C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build type   : ${CMAKE_BUILD_TYPE}")
