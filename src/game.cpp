/**
 * @file game.cpp
 * @brief Implements the main game loop and frame/update/render logic.
 * 
 * This source file contains the implementation of the RunGame function, which encapsulates the core game loop.
 * It handles event processing, player state updates, and rendering operations using SDL.
 * 
 * @note This project uses the C++17 language standard version.
 * @see src/game.h for the declaration of the RunGame function and shared game configuration values.
 */

#include "game.h"

#include <SDL3/SDL.h>

#include "player.h"

// Runs the game loop and frame/update/render logic.
int RunGame(SDL_Window* window, SDL_Renderer* renderer) {
    Player player(renderer);

    // Track elapsed time so animations can remain consistent across frame rates.
    Uint64 lastTicks = SDL_GetTicksNS();
    // Controls whether the main loop continues.
    bool running = true;
    // Tracks the application's fullscreen toggle state.
    bool isFullscreen = false;
    // Stores events returned by SDL between frames.
    SDL_Event event;

    // Core game loop: process events, update game state, and render.
    while (running) {
        // Convert nanoseconds to seconds and cap unusually large frame delays.
        Uint64 currentTicks = SDL_GetTicksNS();
        // dt is the elapsed time since the previous frame.
        float dt = static_cast<float>(currentTicks - lastTicks) / 1'000'000'000.0f;
        lastTicks = currentTicks;
        if (dt > 0.05f) dt = 0.05f;

        // Handle window, keyboard, and application events.
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
                break;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                    break;
                }
                if (event.key.key == SDLK_F11) {
                    isFullscreen = !isFullscreen;
                    SDL_SetWindowFullscreen(window, isFullscreen);
                }
            }
        }

        // Read the current window size because it may have changed or been resized.
        int curW = GameConfig::WindowWidth;
        int curH = GameConfig::WindowHeight;
        SDL_GetWindowSize(window, &curW, &curH);

        // Update player state before drawing the current frame.
        player.Update(SDL_GetKeyboardState(nullptr), dt, curW, curH);

        // Draw the background, player, and completed frame.
        SDL_SetRenderDrawColor(
            renderer,
            GameConfig::BackgroundColor.red,
            GameConfig::BackgroundColor.green,
            GameConfig::BackgroundColor.blue,
            GameConfig::BackgroundColor.alpha
        );
        SDL_RenderClear(renderer);
        player.Render(renderer);
        SDL_RenderPresent(renderer);
    }

    return ExitCodes::Success;
}
