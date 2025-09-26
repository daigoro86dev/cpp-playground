cmake_minimum_required(VERSION 3.15)
project(cpp_playground VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source and headers
include_directories(include)
file(GLOB SOURCES "src/*.cpp")

add_executable(cpp-playground ${SOURCES})
