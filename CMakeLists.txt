cmake_minimum_required(VERSION 3.10)
project(GameArena VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

file(COPY res/ DESTINATION ${CMAKE_BINARY_DIR}/res)

add_subdirectory(src)
add_subdirectory(demo)
add_subdirectory(test)

# We'll add this later when we're done with all the games
# enable_testing()