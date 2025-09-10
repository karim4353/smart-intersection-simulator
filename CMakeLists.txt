
cmake_minimum_required(VERSION 3.15)
project(smart-intersection-sim LANGUAGES CXX)

# Options
option(USE_CUDA "Enable CUDA support" OFF)
option(USE_MPI "Enable MPI support" OFF)
option(USE_OPENMP "Enable OpenMP support (default ON)" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)

if(USE_CUDA)
  enable_language(CUDA)
  add_compile_definitions(USE_CUDA=1)
endif()

if(USE_MPI)
  find_package(MPI REQUIRED)
  add_compile_definitions(USE_MPI=1)
endif()

if(USE_OPENMP)
  find_package(OpenMP REQUIRED)
  if(OpenMP_CXX_FOUND)
    message(STATUS "Found OpenMP, enabling")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
  endif()
endif()

# Core library
file(GLOB_RECURSE SIM_CORE_SOURCES src/*.cpp include/*.h)
add_library(sim-core STATIC ${SIM_CORE_SOURCES})

target_include_directories(sim-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/third_party)

# Link MPI if enabled
if(USE_MPI AND MPI_CXX_FOUND)
  target_link_libraries(sim-core PUBLIC MPI::MPI_CXX)
endif()

# CUDA optional target
if(USE_CUDA)
  file(GLOB CUDA_SOURCES cuda/*.cu)
  add_library(sim-cuda STATIC ${CUDA_SOURCES})
  target_include_directories(sim-cuda PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
  set_target_properties(sim-cuda PROPERTIES CUDA_SEPARABLE_COMPILATION ON)
  target_link_libraries(sim-core PUBLIC sim-cuda)
endif()

# Executable
add_executable(sim-run src/main.cpp)
target_link_libraries(sim-run PRIVATE sim-core)

# Install target
install(TARGETS sim-run DESTINATION bin)

# Compiler flags and warnings
target_compile_features(sim-core PUBLIC cxx_std_17)
if (MSVC)
  target_compile_options(sim-core PRIVATE /W4 /permissive-)
else()
  target_compile_options(sim-core PRIVATE -Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()
