#include <SDL3/SDL_main.h>

#include <SDL3/SDL.h>
#include <iostream>

#include "game.h"

// Application entry point.
int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL Initialization Failed", SDL_GetError(), nullptr);
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return ExitCodes::SdlInitFailed;
    }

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

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Renderer Creation Failed", SDL_GetError(), nullptr);
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return ExitCodes::RendererCreationFailed;
    }

    SDL_SetRenderVSync(renderer, 1);

    const int exitCode = RunGame(window, renderer);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    if (exitCode == ExitCodes::Success) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Game Exited Successfully", "The game exited successfully.", nullptr);
        std::cout << "Game exited successfully." << std::endl;
    } else {
        std::cerr << "Game exited with error code: " << exitCode << std::endl;
    }

    return exitCode;
}
