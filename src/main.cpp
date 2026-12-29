#include <SDL3/SDL_main.h>

#include <SDL3/SDL.h>

#include <iostream>
#include <string>

#include "game.h"

// Entry point for the application. Initializes SDL, creates the window and renderer, and runs the game loop.
int main(int argc, char* argv[]) {

    // Initialize SDL with video, audio, and gamepad support.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL Initialization Failed", SDL_GetError(), nullptr);
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return ExitCodes::SdlInitFailed;
    }


    // Create a resizable window for the game.
    SDL_Window* window = SDL_CreateWindow(
        "The Brass Crucible",
        GameConfig::WindowWidth,
        GameConfig::WindowHeight,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_TRANSPARENT
    );
    // Check if the window was created successfully and display an error message if not.
    if (!window) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Window Creation Failed", SDL_GetError(), nullptr);
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return ExitCodes::WindowCreationFailed;
    }
    //SDL_MaximizeWindow(window); // Maximize the window to fill the screen on startup.
    SDL_SetWindowFullscreen(window, false); // Start the game in fullscreen mode.

    // Create a renderer for the window to handle drawing operations.
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    // Check if the renderer was created successfully and display an error message if not.
    if (!renderer) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Renderer Creation Failed", SDL_GetError(), nullptr);
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return ExitCodes::RendererCreationFailed;
    }
    SDL_SetRenderVSync(renderer, 1); // Set VSync to synchronize rendering with the display's refresh rate.

    SDL_Log("%s", std::string(10, '\n').c_str());




    // Run the main game loop and capture the exit code.
    const int exitCode = RunGame(window, renderer);




    // Clean up resources and exit SDL before terminating the application.
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    // Display a message box with the exit code if the game did not exit successfully.
    if (exitCode == ExitCodes::Success) {
        SDL_Log("Game exited successfully.");
    } else {
        const std::string message = "Game exited with error code: " + std::to_string(exitCode);
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Game Error", message.c_str(), nullptr);
        SDL_Log("Game exited with error code: %d", exitCode);
    }

    return exitCode;
}
