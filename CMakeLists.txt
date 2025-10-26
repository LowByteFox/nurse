cmake_minimum_required(VERSION 3.22)
project(nurse VERSION 0.0.0)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB SRCS src/*.c)

add_library(${PROJECT_NAME} ${SRCS})
target_include_directories(${PROJECT_NAME} PUBLIC include)

add_executable(${PROJECT_NAME}-example example/example.c)
target_link_libraries(${PROJECT_NAME}-example nurse)
