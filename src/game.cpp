#include "game.h"

#include <iostream>
#include <SDL3/SDL.h>

#include "player.h"

// Initializes SDL, creates the window and renderer, and runs until exit.
int RunGame() {

    // Initialize SDL subsystems needed by the window and game.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL Initialization Failed", SDL_GetError(), nullptr);
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return ExitCodes::SdlInitFailed;
    }

    // Create the resizable application window.
    SDL_Window* window = SDL_CreateWindow(
        "The Brass Crucible",
        GameConfig::WindowWidth,
        GameConfig::WindowHeight,
        SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Window Creation Failed", SDL_GetError(), nullptr);
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return ExitCodes::WindowCreationFailed;
    }

    // Create a renderer that draws directly to the window.
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Renderer Creation Failed", SDL_GetError(), nullptr);
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return ExitCodes::RendererCreationFailed;
    }

    // Synchronize rendering with the display refresh rate by enabling VSync.
    SDL_SetRenderVSync(renderer, 1);

    // Create the player object that owns and renders placed images.
    Player player;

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
            }
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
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

    // Release SDL rendering resources before shutting down the subsystems.
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::cout << "Game exited successfully." << std::endl;
    return ExitCodes::Success;
}
