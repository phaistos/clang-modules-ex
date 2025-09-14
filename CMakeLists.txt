cmake_minimum_required(VERSION 3.20)
project (sample1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "-stdlib=libc++")
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(PRE_FLAGS ${CMAKE_CXX_FLAGS} 
  -std=c++${CMAKE_CXX_STANDARD} 
  -xc++-module 
  -Wno-reserved-identifier 
  -Wno-reserved-module-identifier
)  

find_file(STD_MODULE_SRC std.cppm /usr/share/libc++/v1) # this path can differ
find_file(STD_MODULE std.pcm ${CMAKE_BINARY_DIR})

if (NOT STD_MODULE)
  execute_process(
      COMMAND ${CMAKE_CXX_COMPILER} ${PRE_FLAGS} --precompile ${STD_MODULE_SRC} -o ${CMAKE_BINARY_DIR}/std.pcm
      RESULT_VARIABLE STD_PRECOMPILE_RESULT
  )
  if (NOT STD_PRECOMPILE_RESULT EQUAL 0)
      message(FATAL_ERROR "Failed to precompile std module")
  endif()
  set(STD_MODULE "${CMAKE_BINARY_DIR}/std.pcm")
endif()

add_executable(sample1 main.cpp)
target_sources(sample1 PRIVATE FILE_SET CXX_MODULES TYPE CXX_MODULES FILES add.cppm)
target_compile_options(sample1 PRIVATE -fmodules -fmodule-file=std=${STD_MODULE})
