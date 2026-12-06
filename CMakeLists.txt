cmake_minimum_required(VERSION 3.16.0)
project(FastLogAnalyzer VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

add_executable(FastLogAnalyzer src/main.cpp
            src/LogAnalyzer.cpp)

target_include_directories(FastLogAnalyzer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
