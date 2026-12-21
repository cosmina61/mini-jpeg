cmake_minimum_required(VERSION 3.20)
project(mini_jpeg LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to an optimized build so benchmarks are meaningful
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# CUDA is optional so CI (which has no GPU) can still build the CPU path
option(MJPEG_ENABLE_CUDA "Build the CUDA backend" OFF)
if(MJPEG_ENABLE_CUDA)
  enable_language(CUDA)
  set(CMAKE_CUDA_STANDARD 17)
endif()

add_library(mjpeg_core src/color.cpp src/plane.cpp src/dct.cpp)
target_include_directories(mjpeg_core PUBLIC src)

add_executable(mjpeg src/main.cpp)
target_link_libraries(mjpeg PRIVATE mjpeg_core)

enable_testing()
add_subdirectory(tests)