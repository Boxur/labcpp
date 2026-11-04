cmake_minimum_required(VERSION 3.14)

project("lab0")

set(CMAKE_EXPORT_COMPILE_COMMANDS YES)
set(CXX_STANDARD 23)
set(CXX_STANDARD_REQUIRED YES)
set(CXX_EXTENSIONS NO)

add_executable(exec
  przyklad.cxx
)

target_include_directories(exec PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
