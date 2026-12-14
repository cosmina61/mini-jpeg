cmake_minimum_required(VERSION 3.20)
project(mini_jpeg LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

option(MJPEG_ENABLE_CUDA "Build the CUDA backend" OFF)
if(MJPEG_ENABLE_CUDA)
    enable_language(CUDA)
    set(CMAKE_CUDA_STANDARD 17)
endif()

add_library(mjpeg_core src/color.cpp src/plane.cpp)
target_include_directories(mjpeg_core PUBLIC src)

add_executable(mjpeg src/main.cpp)
target_link_libraries(mjpeg PRIVATE mjpeg_core)

enable_testing()
add_subdirectory(tests)

# Block splitting and subsampling test
add_executable(test_blocks test_blocks.cpp)
target_link_libraries(test_blocks PRIVATE mjpeg_core)
add_test(NAME blocks COMMAND test_blocks)