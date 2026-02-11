cmake_minimum_required(VERSION 3.14)
project(MateAscii)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/include/core
  ${PROJECT_SOURCE_DIR}/include/entities
  ${PROJECT_SOURCE_DIR}/include/scenes
  ${PROJECT_SOURCE_DIR}/include/components
  ${PROJECT_SOURCE_DIR}/include/systems
)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

# Busca e incluye ncurses
find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} ${CURSES_LIBRARIES})


if(CMAKE_BUILD_TYPE MATCHES Debug)
  target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -g)
endif()

if(CMAKE_BUILD_TYPE MATCHES Release)
  target_compile_options(${PROJECT_NAME} PRIVATE -03)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
