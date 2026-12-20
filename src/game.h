/**
 * @file game.h
 * @brief Defines game configuration values, exit codes, and the main game loop function.
 * 
 * This header file provides shared constants for window dimensions, background color, and exit codes used throughout the game.
 * It also declares the RunGame function, which encapsulates the main game loop logic.
 * 
 * @note This project uses the C++17 language standard version.
 * @see src/game.cpp for the implementation of the RunGame function.
 
 */

#pragma once

#include <cstdint>

struct SDL_Window;
struct SDL_Renderer;

// Configuration values shared by the game loop and rendering code.
namespace GameConfig {
// Stores an RGBA color value for SDL rendering operations.
struct Color {
    std::uint8_t red;
    std::uint8_t green;
    std::uint8_t blue;
    std::uint8_t alpha;
};

// Initial window dimensions in pixels.
inline constexpr int WindowWidth = 1280;
inline constexpr int WindowHeight = 720;
// Clear color used for the game background.
inline constexpr Color BackgroundColor{25, 35, 35, 255};
}

// Process exit codes from the categories defined in ExitCodes.txt.
namespace ExitCodes {
inline constexpr int Success = 0;
inline constexpr int GeneralError = 1;
inline constexpr int CliLaunchError = 2;

inline constexpr int SdlInitFailed = 10;
inline constexpr int WindowCreationFailed = 11;
inline constexpr int RendererCreationFailed = 12;
}

// Runs game setup and the game loop using the application resources created by main.
int RunGame(SDL_Window* window, SDL_Renderer* renderer);
