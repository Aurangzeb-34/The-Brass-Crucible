#include <SDL3/SDL_main.h>

#include "game.h"

// Application entry point.
int main(int argc, char* argv[]) {
    // RunGame owns the SDL lifecycle and returns the process exit code.
    return RunGame();
}
