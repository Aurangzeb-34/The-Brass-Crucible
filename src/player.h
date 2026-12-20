#pragma once

#include <SDL3/SDL.h>

#include "image.h"

#include <memory>
#include <vector>

// Represents the player and the images associated with it.
class Player {
public:
    // Creates the player's cards and loads their textures.
    explicit Player(SDL_Renderer* renderer);

    // Updates player state using keyboard input and elapsed frame time.
    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    // Renders the player's accumulated cards and other player-owned visuals.
    void Render(SDL_Renderer* renderer) const;

private:
    // Cards owned by the player. Card layout and rendering remain player concerns.
    std::vector<std::unique_ptr<Image>> cards;
    int windowWidth = 1280;
    int windowHeight = 720;
};
