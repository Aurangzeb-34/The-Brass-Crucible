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

file(GLOB_RECURSE EMBEDDED_ASSET_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Assets/*"
)
set(GENERATED_ASSET_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(GENERATED_ASSET_CPP "${GENERATED_ASSET_DIR}/embedded_assets.cpp")
set(GENERATED_ASSET_H "${GENERATED_ASSET_DIR}/embedded_assets.h")

add_custom_command(
    OUTPUT "${GENERATED_ASSET_CPP}" "${GENERATED_ASSET_H}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${GENERATED_ASSET_DIR}"
    COMMAND "${CMAKE_COMMAND}"
        "-DASSETS_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/Assets"
        "-DOUTPUT_CPP=${GENERATED_ASSET_CPP}"
        "-DOUTPUT_H=${GENERATED_ASSET_H}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedAssets.cmake"
    DEPENDS
        ${EMBEDDED_ASSET_FILES}
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedAssets.cmake"
    VERBATIM
    COMMENT "Embedding game assets"
)

add_executable(The-Brass-Crucible WIN32
    src/main.cpp
    src/game.cpp
    src/image.cpp
    src/player.cpp
    "${GENERATED_ASSET_CPP}"
)
target_include_directories(The-Brass-Crucible PRIVATE "${GENERATED_ASSET_DIR}")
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
