cmake_minimum_required(VERSION 3.20)
project(OpenPowerCreativeWorkstation VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_SIMULATION "Compile Verilator C++ simulation wrapper" ON)
option(BUILD_DSP_EXAMPLES "Compile ppc64le Audio Chip RAM test examples" ON)

if(BUILD_SIMULATION)
    find_package(verilator HINTS $ENV{VERILATOR_ROOT})
    if(verilator_FOUND)
        add_subdirectory(sim/verilator)
    else()
        message(STATUS "Verilator CMake package not found on host; skipping C++ RTL wrapper.")
    endif()
endif()

if(BUILD_DSP_EXAMPLES)
    add_subdirectory(sw/dsp_examples)
endif()
