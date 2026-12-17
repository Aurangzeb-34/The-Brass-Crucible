cmake_minimum_required(VERSION 3.24)
project(The-Brass-Crucible LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_X11_XTEST OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)

add_subdirectory(thirdparty/SDL)
add_subdirectory(thirdparty/SDL_image)

file(COPY Assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

add_executable(The-Brass-Crucible WIN32
    src/main.cpp
    src/game.cpp
    src/image.cpp
    src/player.cpp
)
target_link_libraries(
    The-Brass-Crucible
    PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
)

if(MINGW)
    target_link_options(The-Brass-Crucible PRIVATE -static -static-libgcc -static-libstdc++)
elseif(UNIX AND NOT APPLE)
    target_link_options(The-Brass-Crucible PRIVATE -static-libgcc -static-libstdc++)
endif()
