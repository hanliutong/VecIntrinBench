cmake_minimum_required(VERSION 3.10)
project(VecIntrinBench)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  message(STATUS "Build type not specified, defaulting to Release")
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

add_compile_options(
    $<$<CONFIG:Release>:-O3>
    $<$<CONFIG:Debug>:-Og>
)

add_subdirectory(3rdparty/googletest)
add_subdirectory(3rdparty/benchmark)

set(BUILD_VERSION "scalar" CACHE STRING "Build version (scalar, native, custom)")
set_property(CACHE BUILD_VERSION PROPERTY STRINGS scalar native custom)

if(NOT DEFINED TARGET_ARCH)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "riscv64")
        set(TARGET_ARCH "riscv")
    elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm")
        set(TARGET_ARCH "arm")
    else(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64")
        set(TARGET_ARCH "avx2")
    endif()
endif()

message(STATUS "Selected build version: ${TARGET_ARCH} - ${BUILD_VERSION}")

set(BUILD_CASES "" CACHE STRING "Semicolon-separated list of cases to build (e.g., 'saxpy;merge'). Leave empty to build all available cases.")
if(BUILD_CASES)
    message(STATUS "Building only specified cases: ${BUILD_CASES}")
endif()

add_subdirectory(src/)
add_subdirectory(test/)
add_subdirectory(perf/)

# Get list of source files from src
if(NOT DEFINED SRC_FILES_FOUND)
    message(FATAL_ERROR "SRC_FILES_FOUND variable not set by src/CMakeLists.txt")
endif()

# Extract just the filenames (without path and extension) from source files
set(SRC_BASENAMES "")
foreach(src_file IN LISTS SRC_FILES_FOUND)
    get_filename_component(src_basename ${src_file} NAME_WE)
    list(APPEND SRC_BASENAMES ${src_basename})
endforeach()

# Filter test sources based on existence in source files and BUILD_CASES
set(FILTERED_TEST_SOURCES "")
foreach(test_file IN LISTS TEST_SOURCES)
    get_filename_component(test_basename ${test_file} NAME_WE)
    
    # Check if source exists
    if(NOT ${test_basename} IN_LIST SRC_BASENAMES)
        message(STATUS "Excluding test: ${test_basename}")
        continue()
    endif()
    
    # Check if case is in BUILD_CASES (if specified)
    if(BUILD_CASES)
        if(NOT ${test_basename} IN_LIST BUILD_CASES)
            message(STATUS "Excluding test: ${test_basename} (not in BUILD_CASES)")
            continue()
        endif()
    endif()
    
    list(APPEND FILTERED_TEST_SOURCES ${test_file})
    message(STATUS "Including test: ${test_basename}")
endforeach()

# Filter perf sources based on existence in source files and BUILD_CASES
set(FILTERED_PERF_SOURCES "")
foreach(perf_file IN LISTS PERF_SOURCES)
    get_filename_component(perf_basename ${perf_file} NAME_WE)
    
    # Check if source exists
    if(NOT ${perf_basename} IN_LIST SRC_BASENAMES)
        message(STATUS "Excluding perf: ${perf_basename}")
        continue()
    endif()
    
    # Check if case is in BUILD_CASES (if specified)
    if(BUILD_CASES)
        if(NOT ${perf_basename} IN_LIST BUILD_CASES)
            message(STATUS "Excluding perf: ${perf_basename} (not in BUILD_CASES)")
            continue()
        endif()
    endif()
    
    list(APPEND FILTERED_PERF_SOURCES ${perf_file})
    message(STATUS "Including perf: ${perf_basename}")
endforeach()

add_executable(test_vecIntrin vecIntinTest.cpp ${FILTERED_TEST_SOURCES})
target_link_libraries(test_vecIntrin PRIVATE static_source)
target_link_libraries(test_vecIntrin PRIVATE gtest)

add_executable(perf_vecIntrin vecIntinPerf.cpp ${FILTERED_PERF_SOURCES})
target_link_libraries(perf_vecIntrin PRIVATE static_source)
target_link_libraries(perf_vecIntrin PRIVATE benchmark::benchmark)
