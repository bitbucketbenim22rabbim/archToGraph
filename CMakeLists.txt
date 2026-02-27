cmake_minimum_required(VERSION 3.14)
project(archToGraph VERSION 0.1.0 LANGUAGES CXX)

# ---- C++ standard -----------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- Library ----------------------------------------------------------------
add_library(archToGraph
    src/PL_Class.cxx
    src/RT_Class.cxx
    src/GridNode.cxx
    src/RoutingGraph.cxx
    src/Converter.cxx
)

target_include_directories(archToGraph PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Treat warnings as errors in CI-like environments (optional, off by default).
option(ARCH_TO_GRAPH_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
if(ARCH_TO_GRAPH_WARNINGS_AS_ERRORS)
    if(MSVC)
        target_compile_options(archToGraph PRIVATE /W4 /WX)
    else()
        target_compile_options(archToGraph PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endif()

# ---- Demo executable --------------------------------------------------------
add_executable(demo examples/demo.cxx)
target_link_libraries(demo PRIVATE archToGraph)
