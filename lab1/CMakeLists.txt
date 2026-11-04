cmake_minimum_required(VERSION 3.14)

project("lab1")

set(CMAKE_EXPORT_COMPILE_COMMANDS YES)
set(CXX_STANDARD 20)
set(CXX_STANDARD_REQUIRED YES)
set(CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "-g -fsanitize=address -Wall -Wextra")

add_executable(exec
  src/lab1.cxx
)

target_include_directories(exec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
