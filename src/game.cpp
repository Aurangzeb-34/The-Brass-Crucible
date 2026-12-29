#include <iostream>

#include "game.h"

#include <SDL3/SDL.h>

#include "player.h"

// Runs the game loop and frame/update/render logic.
int RunGame(SDL_Window* window, SDL_Renderer* renderer) {
    // Create the player object, which manages its own cards and rendering.
    Player player(renderer);

    // Track elapsed time so animations can remain consistent across frame rates.
    Uint64 lastTicks = SDL_GetTicksNS();
    bool running = true;

    // Synchronize the window state with the underlying platform to ensure proper rendering.
    if (!SDL_SyncWindow(window)) {
        SDL_Log("Could not synchronize window state: %s", SDL_GetError());
    }
    SDL_PumpEvents();


    bool isFullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
    std::cout << isFullscreen << std::endl;
    // Stores events returned by SDL between frames.
    SDL_Event event;

    // Core game loop: process events, update game state, and render.
    while (running) {
        // Convert nanoseconds to seconds and cap unusually large frame delays.
        Uint64 currentTicks = SDL_GetTicksNS();
        // dt is the elapsed time since the previous frame.
        float dt = static_cast<float>(currentTicks - lastTicks) / 1'000'000'000.0f;
        lastTicks = currentTicks;
        if (dt > 0.1f) dt = 0.1f;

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

        // Transparent SDL windows require premultiplied RGB for the clear.
        // SDL_BLENDMODE_NONE is used for the clear; rendered textures blend normally.
        const unsigned int alpha = GameConfig::BackgroundColor.alpha;
        const Uint8 premultipliedRed =
            static_cast<Uint8>((GameConfig::BackgroundColor.red * alpha + 127) / 255);
        const Uint8 premultipliedGreen =
            static_cast<Uint8>((GameConfig::BackgroundColor.green * alpha + 127) / 255);
        const Uint8 premultipliedBlue =
            static_cast<Uint8>((GameConfig::BackgroundColor.blue * alpha + 127) / 255);

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(
            renderer,
            premultipliedRed,
            premultipliedGreen,
            premultipliedBlue,
            static_cast<Uint8>(alpha)
        );
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        player.Render(renderer);
        SDL_RenderPresent(renderer);
    }

    return ExitCodes::Success;
}
