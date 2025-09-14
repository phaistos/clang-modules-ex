cmake_minimum_required(VERSION 3.20)
project (sample1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "-stdlib=libc++")

find_file(STD_MODULE std.pcm ${CMAKE_BINARY_DIR})

if (NOT STD_MODULE)
  set(PRE_FLAGS ${CMAKE_CXX_FLAGS} -std=c++${CMAKE_CXX_STANDARD} -xc++-module -Wno-reserved-identifier -Wno-reserved-module-identifier)  
  execute_process(
      COMMAND ${CMAKE_CXX_COMPILER} ${PRE_FLAGS} --precompile /usr/lib/llvm-20/share/libc++/v1/std.cppm -o ${CMAKE_BINARY_DIR}/std.pcm
      RESULT_VARIABLE STD_PRECOMPILE_RESULT
  )
  if (NOT STD_PRECOMPILE_RESULT EQUAL 0)
      message(FATAL_ERROR "Failed to precompile std module")
  endif()
  set(STD_MODULE "${CMAKE_BINARY_DIR}/std.pcm")
endif()

add_executable(sample1 main.cpp)
target_compile_options(sample1 PRIVATE -fmodule-file=std=${STD_MODULE})
