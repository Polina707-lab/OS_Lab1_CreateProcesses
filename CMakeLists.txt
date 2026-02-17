cmake_minimum_required(VERSION 3.20)
project(Lab1_CreateProcesses LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Все exe в одной папке
set(OUT_DIR "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUT_DIR}")
foreach(cfg Debug Release RelWithDebInfo MinSizeRel)
  string(TOUPPER "${cfg}" cfg_u)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${cfg_u} "${OUT_DIR}")
endforeach()

# Creator
add_executable(Creator src/Creator.cpp)
target_include_directories(Creator PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Reporter
add_executable(Reporter src/Reporter.cpp)
target_include_directories(Reporter PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Main
add_executable(Main src/Main.cpp)
target_include_directories(Main PRIVATE "${CMAKE_SOURCE_DIR}/include")
