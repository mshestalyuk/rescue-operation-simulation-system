cmake_minimum_required(VERSION 3.16)
project(RescueSim LANGUAGES CXX)

# --- Language standard ------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a debug build if the user did not choose one.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# --- Sources ----------------------------------------------------------------
# Gather every .cpp under src/. CONFIGURE_DEPENDS makes CMake re-glob when files
# are added, so you normally do not have to re-run cmake by hand.
# (If your CMake is older and ignores it, just re-run `cmake ..` after adding
#  a new .cpp file.)
file(GLOB_RECURSE RESCUE_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(rescue-sim ${RESCUE_SOURCES})

# Treat src/ as the include root so includes read like:
#   #include "domain/model/incident/Incident.hpp"
target_include_directories(rescue-sim PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

# --- Warnings ---------------------------------------------------------------
if(MSVC)
    target_compile_options(rescue-sim PRIVATE /W4 /permissive-)
else()
    target_compile_options(rescue-sim PRIVATE -Wall -Wextra -Wpedantic)
endif()
