cmake_minimum_required(VERSION 3.23)

add_compile_options(-Wall -Wpedantic)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(6502_Emulator)

add_executable(out)

target_sources(out
  PRIVATE
    src/main.cxx
)

add_library(MOS6502 INTERFACE)

target_sources(MOS6502
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS 
      include
    FILES
      include/MOS6502.hpp
)

target_link_libraries(out PRIVATE MOS6502)
