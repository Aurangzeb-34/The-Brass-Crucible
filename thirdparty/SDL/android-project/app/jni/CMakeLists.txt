cmake_minimum_required(VERSION 3.22)

project(MyGameAndroid LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

set(MYGAME_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../../../..")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../.." "${CMAKE_CURRENT_BINARY_DIR}/SDL")

add_library(main SHARED
    "${MYGAME_ROOT}/src/main.cpp"
    "${MYGAME_ROOT}/src/game.cpp"
    "${MYGAME_ROOT}/src/player.cpp"
    "${MYGAME_ROOT}/src/double_pendulum.cpp"
)

target_link_libraries(main PRIVATE SDL3::SDL3)
