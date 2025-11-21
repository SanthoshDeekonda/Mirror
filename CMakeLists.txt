cmake_minimum_required(VERSION 3.10)
project(mirror C)

file(GLOB OTHER_SOURCES "src/*.c")

add_executable(${PROJECT_NAME} main.c ${OTHER_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/final_binary"
)
