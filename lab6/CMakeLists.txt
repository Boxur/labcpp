cmake_minimum_required(VERSION 3.14)

project("lab6")

set(CMAKE_EXPORT_COMPILE_COMMANDS YES)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_FLAGS "-g -fsanitize=address -Wall -Wextra -DPOISON_MEMORY")

add_executable(exec
  src/main.cxx
  src/TicketSystem.cxx
)

target_include_directories(exec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
