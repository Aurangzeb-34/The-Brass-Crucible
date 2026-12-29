#pragma once

#include <cstdint>

struct SDL_Window;
struct SDL_Renderer;

/** @brief Contains configuration values for the game, such as window dimensions and background color. */
namespace GameConfig {
/** @brief Represents an RGBA color with 8-bit channels. */
struct Color {
    std::uint8_t red;   ///< Red channel.
    std::uint8_t green; ///< Green channel.
    std::uint8_t blue;  ///< Blue channel.
    std::uint8_t alpha; ///< Alpha channel.
};

/// Initial window width in pixels.
inline constexpr int WindowWidth = 1280;
/// Initial window height in pixels.
inline constexpr int WindowHeight = 720;
/// A dark cyan color used for the base game background.
inline constexpr Color BackgroundColor{25, 35, 35, 255};
}

/** @brief Process exit codes from the categories defined in ExitCodes.txt. */
namespace ExitCodes {
/// Successful process termination.
inline constexpr int Success = 0;
/// General, unspecified error.
inline constexpr int GeneralError = 1;
/// Command-line or application launch error.
inline constexpr int CliLaunchError = 2;

/// SDL initialization failed.
inline constexpr int SdlInitFailed = 10;
/// Window creation failed.
inline constexpr int WindowCreationFailed = 11;
/// Renderer creation failed.
inline constexpr int RendererCreationFailed = 12;
}

/**
 * @brief Runs the main game loop, handling events, updating game state, and rendering frames.
 * @param window The SDL window to render to.
 * @param renderer The SDL renderer to use for rendering.
 * @return An exit code indicating the result of the game loop.
 */
int RunGame(SDL_Window* window, SDL_Renderer* renderer);
