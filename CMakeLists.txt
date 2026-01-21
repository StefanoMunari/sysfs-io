cmake_minimum_required(VERSION 3.15 )
project(sysfio C)
set(sysfio "${CMAKE_PROJECT_NAME}")
#=============================
# Version
#=============================
#=============================
# Requirements
#=============================
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
unset(CMAKE_CXX_COMPILER)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
#=============================
# Tools
#=============================
#=============================
# Example targets
#=============================
include(cmake/targets/sysfio.cmake)
include(cmake/targets/example.cmake)
