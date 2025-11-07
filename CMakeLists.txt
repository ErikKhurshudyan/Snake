cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

include_directories(headers)

file(GLOB SOURCES "sources/*.cpp")

add_executable(snake ${SOURCES})

target_link_libraries(snake sfml-graphics sfml-window sfml-system)

